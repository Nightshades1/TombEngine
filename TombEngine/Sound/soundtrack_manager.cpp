#include "framework.h"
#include "Sound/soundtrack_manager.h"
#include "Specific/trutils.h"
#include <filesystem>
#include <algorithm>

namespace TEN::Sound
{
	// Global instance
	SoundTrackManager* g_SoundTrackManager = nullptr;

	// Constants
	constexpr float BGM_DAMP_COEFFICIENT = 0.25f;
	constexpr int DEFAULT_CROSSFADE_TIME = 2000;
	constexpr int DEFAULT_FADEOUT_TIME = 500;
	const std::string TRACK_EXTENSIONS[] = { ".wav", ".ogg", ".mp3" };

	SoundTrackManager::SoundTrackManager(int channelCount, int maxChannels)
		: m_GlobalVolume(100), m_MaxChannels(maxChannels)
	{
		m_Channels.reserve(maxChannels);
		m_Channels.resize(channelCount);
		for (auto& channel : m_Channels)
			channel.Reset();
	}

	SoundTrackManager::~SoundTrackManager()
	{
		StopAll(0);
	}

	bool SoundTrackManager::EnsureChannelExists(int channelID)
	{
		// Negative channels are invalid
		if (channelID < 0)
		{
			TENLog("Invalid channel ID (negative): " + std::to_string(channelID), LogLevel::Error);
			return false;
		}

		// Check against maximum allowed channels
		if (channelID >= m_MaxChannels)
		{
			TENLog("Channel ID " + std::to_string(channelID) + " exceeds maximum of " +
				std::to_string(m_MaxChannels), LogLevel::Error);
			return false;
		}

		// Auto-expand if needed
		if (channelID >= m_Channels.size())
		{
			int oldSize = static_cast<int>(m_Channels.size());
			m_Channels.resize(channelID + 1);

			// Initialize new channels
			for (int i = oldSize; i < m_Channels.size(); i++)
				m_Channels[i].Reset();

			TENLog("Auto-created channels " + std::to_string(oldSize) + " to " +
				std::to_string(channelID), LogLevel::Info);
		}

		return true;
	}

	bool SoundTrackManager::LoadTrackFile(const std::string& track, std::string& outFullPath)
	{
		auto fullPath = std::filesystem::path(m_AudioDirectory + track);

		// If no extension or file doesn't exist, try common extensions
		if (!fullPath.has_extension() || !std::filesystem::is_regular_file(fullPath))
		{
			for (const auto& ext : TRACK_EXTENSIONS)
			{
				fullPath.replace_extension(ext);
				if (std::filesystem::is_regular_file(fullPath))
					break;
			}
		}

		if (!std::filesystem::is_regular_file(fullPath))
		{
			TENLog("No soundtrack file found: " + track, LogLevel::Warning);
			return false;
		}

		outFullPath = fullPath.string();
		return true;
	}

	void SoundTrackManager::ApplyVolume(int channelID, float volume, int slideTime)
	{
		if (!EnsureChannelExists(channelID))
			return;

		auto& channel = m_Channels[channelID];
		if (!channel.Active || channel.Channel == NULL)
			return;

		float masterVolume = (m_GlobalVolume / 100.0f) * volume;

		if (slideTime > 0)
			BASS_ChannelSlideAttribute(channel.Channel, BASS_ATTRIB_VOL, masterVolume, slideTime);
		else
			BASS_ChannelSetAttribute(channel.Channel, BASS_ATTRIB_VOL, masterVolume);
	}

	void SoundTrackManager::HandleCrossfade(int channelID, const TrackChannel& newChannel)
	{
		auto& channel = m_Channels[channelID];

		if (channel.Active && BASS_ChannelIsActive(channel.Channel))
		{
			int fadeTime = newChannel.CrossfadeTime > 0 ? newChannel.CrossfadeTime : DEFAULT_CROSSFADE_TIME;
			BASS_ChannelSlideAttribute(channel.Channel, BASS_ATTRIB_VOL, -1.0f, fadeTime);
		}
	}

	void SoundTrackManager::HandleBGMDamping(bool damp, int fadeTime)
	{
		auto& bgmChannel = m_Channels[DEFAULT_BGM_CHANNEL];

		if (!bgmChannel.Active || !BASS_ChannelIsActive(bgmChannel.Channel))
			return;

		float targetVolume = damp ?
			(m_GlobalVolume / 100.0f) * BGM_DAMP_COEFFICIENT :
			(m_GlobalVolume / 100.0f);

		BASS_ChannelSlideAttribute(bgmChannel.Channel, BASS_ATTRIB_VOL, targetVolume, fadeTime);
	}

	void CALLBACK SoundTrackManager::OnTrackFinished(HSYNC handle, DWORD channel, DWORD data, void* userData)
	{
		// userData contains the channel ID
		int channelID = reinterpret_cast<int>(userData);

		if (g_SoundTrackManager && channelID >= 0 && channelID < g_SoundTrackManager->GetChannelCount())
		{
			auto& trackChannel = g_SoundTrackManager->m_Channels[channelID];

			// Restore BGM if this channel had the RestoreBGM flag
			if (trackChannel.Flags & TrackFlags::RestoreBGM)
			{
				g_SoundTrackManager->HandleBGMDamping(false, DEFAULT_CROSSFADE_TIME);
			}
		}
	}

	bool SoundTrackManager::Play(int channelID, const std::string& track, const TrackPreset& preset, std::optional<QWORD> startPos)
	{
		return Play(channelID, track, preset.Flags, preset.FadeInTime, preset.FadeOutTime, preset.CrossfadeTime, startPos);
	}

	bool SoundTrackManager::Play(int channelID, const std::string& track, TrackFlags flags,
		int fadeInTime, int fadeOutTime, int crossfadeTime, std::optional<QWORD> startPos)
	{
		if (track.empty())
			return false;

		if (!EnsureChannelExists(channelID))
			return false;

		auto& channel = m_Channels[channelID];

		// Check if same track is already playing
		if (channel.Active && BASS_ChannelIsActive(channel.Channel) && channel.Track == track)
		{
			// Just update position if requested
			if (startPos.has_value())
			{
				QWORD length = BASS_ChannelGetLength(channel.Channel, BASS_POS_BYTE);
				if (length > startPos.value())
					BASS_ChannelSetPosition(channel.Channel, startPos.value(), BASS_POS_BYTE);
			}
			return true;
		}

		// Load track file
		std::string fullPath;
		if (!LoadTrackFile(track, fullPath))
			return false;

		// Prepare BASS flags
		DWORD bassFlags = BASS_STREAM_AUTOFREE | BASS_SAMPLE_FLOAT | BASS_ASYNCFILE;
		if (flags & TrackFlags::Loop)
			bassFlags |= BASS_SAMPLE_LOOP;

		// Handle crossfade/fadeout of existing track
		if (flags & TrackFlags::Crossfade)
			HandleCrossfade(channelID, { NULL, track, flags, fadeInTime, fadeOutTime, crossfadeTime });
		else if (channel.Active)
			Stop(channelID, fadeOutTime);

		// Create new stream
		HSTREAM stream = BASS_StreamCreateFile(false, fullPath.c_str(), 0, 0, bassFlags);
		if (stream == NULL)
		{
			int error = BASS_ErrorGetCode();
			TENLog("Failed to create stream for: " + track + " (Error: " + std::to_string(error) + ")", LogLevel::Error);
			return false;
		}

		// Configure channel
		channel.Channel = stream;
		channel.Track = track;
		channel.Flags = flags;
		channel.FadeInTime = fadeInTime;
		channel.FadeOutTime = fadeOutTime;
		channel.CrossfadeTime = crossfadeTime;
		channel.Active = true;
		channel.Volume = 1.0f;

		// Handle BGM damping
		if (flags & TrackFlags::DampBGM && channelID != DEFAULT_BGM_CHANNEL)
			HandleBGMDamping(true, crossfadeTime > 0 ? crossfadeTime : DEFAULT_CROSSFADE_TIME);

		// Set up restore callback
		if (flags & TrackFlags::RestoreBGM)
		{
			BASS_ChannelSetSync(stream, BASS_SYNC_FREE | BASS_SYNC_ONETIME | BASS_SYNC_MIXTIME,
				0, OnTrackFinished, reinterpret_cast<void*>(channelID));
		}

		// Apply fade-in
		if (fadeInTime > 0 || ((flags & TrackFlags::Crossfade) && channel.Active))
		{
			BASS_ChannelSetAttribute(stream, BASS_ATTRIB_VOL, 0.0f);
			int actualFadeTime = fadeInTime > 0 ? fadeInTime : crossfadeTime;
			BASS_ChannelSlideAttribute(stream, BASS_ATTRIB_VOL, m_GlobalVolume / 100.0f, actualFadeTime);

			// Shuffle start position for variety
			if ((flags & TrackFlags::ShuffleStart) && !startPos.has_value())
			{
				QWORD length = BASS_ChannelGetLength(stream, BASS_POS_BYTE);
				QWORD newPos = static_cast<QWORD>(length * (rand() / static_cast<float>(RAND_MAX)));
				BASS_ChannelSetPosition(stream, newPos, BASS_POS_BYTE);
			}
		}
		else
		{
			BASS_ChannelSetAttribute(stream, BASS_ATTRIB_VOL, m_GlobalVolume / 100.0f);
		}

		// Start playback
		BASS_ChannelPlay(stream, false);

		// Set custom position if provided
		if (startPos.has_value())
		{
			QWORD length = BASS_ChannelGetLength(stream, BASS_POS_BYTE);
			if (length > startPos.value())
				BASS_ChannelSetPosition(stream, startPos.value(), BASS_POS_BYTE);
		}

		return true;
	}

	void SoundTrackManager::Stop(int channelID, std::optional<int> fadeOutTime)
	{
		if (!EnsureChannelExists(channelID))
			return;

		auto& channel = m_Channels[channelID];
		if (!channel.Active || channel.Channel == NULL)
			return;

		int actualFadeTime = fadeOutTime.has_value() ? fadeOutTime.value() : channel.FadeOutTime;

		if (BASS_ChannelIsActive(channel.Channel))
		{
			if (actualFadeTime > 0)
				BASS_ChannelSlideAttribute(channel.Channel, BASS_ATTRIB_VOL, -1.0f, actualFadeTime);
			else
				BASS_ChannelStop(channel.Channel);
		}

		channel.Reset();
	}

	void SoundTrackManager::StopAll(std::optional<int> fadeOutTime, bool excludeChannel, int excludeChannelID)
	{
		for (int i = 0; i < m_Channels.size(); i++)
		{
			if (excludeChannel && i == excludeChannelID)
				continue;
			Stop(i, fadeOutTime);
		}
	}

	void SoundTrackManager::Pause(int channelID)
	{
		if (!EnsureChannelExists(channelID))
			return;

		auto& channel = m_Channels[channelID];
		if (channel.Active && channel.Channel && BASS_ChannelIsActive(channel.Channel) == BASS_ACTIVE_PLAYING)
			BASS_ChannelPause(channel.Channel);
	}

	void SoundTrackManager::PauseAll(bool excludeChannel, int excludeChannelID)
	{
		for (int i = 0; i < m_Channels.size(); i++)
		{
			if (excludeChannel && i == excludeChannelID)
				continue;
			Pause(i);
		}
	}

	void SoundTrackManager::Resume(int channelID)
	{
		if (!EnsureChannelExists(channelID))
			return;

		auto& channel = m_Channels[channelID];
		if (channel.Active && channel.Channel && BASS_ChannelIsActive(channel.Channel) == BASS_ACTIVE_PAUSED)
			BASS_ChannelStart(channel.Channel);
	}

	void SoundTrackManager::ResumeAll()
	{
		for (auto& channel : m_Channels)
		{
			if (channel.Active && channel.Channel && BASS_ChannelIsActive(channel.Channel) == BASS_ACTIVE_PAUSED)
				BASS_ChannelStart(channel.Channel);
		}
	}

	bool SoundTrackManager::IsPlaying(int channelID) const
	{
		// For const methods, we can't auto-create, so just check bounds
		if (channelID < 0 || channelID >= m_Channels.size())
			return false;

		const auto& channel = m_Channels[channelID];
		return channel.Active && channel.Channel && BASS_ChannelIsActive(channel.Channel) == BASS_ACTIVE_PLAYING;
	}

	bool SoundTrackManager::IsPlaying(const std::string& trackName) const
	{
		return FindPlayingTrack(trackName) != -1;
	}

	int SoundTrackManager::FindPlayingTrack(const std::string& trackName) const
	{
		std::string lowerTrack = trackName;
		std::transform(lowerTrack.begin(), lowerTrack.end(), lowerTrack.begin(), ::tolower);

		for (int i = 0; i < m_Channels.size(); i++)
		{
			const auto& channel = m_Channels[i];
			if (!channel.Active || !BASS_ChannelIsActive(channel.Channel))
				continue;

			std::string channelTrack = channel.Track;
			std::transform(channelTrack.begin(), channelTrack.end(), channelTrack.begin(), ::tolower);

			if (channelTrack == lowerTrack)
				return i;
		}

		return -1;
	}

	std::string SoundTrackManager::GetTrackName(int channelID) const
	{
		// For const methods, we can't auto-create, so just check bounds
		if (channelID < 0 || channelID >= m_Channels.size())
			return "";

		return m_Channels[channelID].Track;
	}

	QWORD SoundTrackManager::GetPlaybackPosition(int channelID) const
	{
		// For const methods, we can't auto-create, so just check bounds
		if (channelID < 0 || channelID >= m_Channels.size())
			return 0;

		const auto& channel = m_Channels[channelID];
		if (!channel.Active || !BASS_ChannelIsActive(channel.Channel))
			return 0;

		return BASS_ChannelGetPosition(channel.Channel, BASS_POS_BYTE);
	}

	std::pair<std::string, QWORD> SoundTrackManager::GetTrackInfo(int channelID) const
	{
		// For const methods, we can't auto-create, so just check bounds
		if (channelID < 0 || channelID >= m_Channels.size())
			return {};

		const auto& channel = m_Channels[channelID];
		if (!channel.Active || channel.Track.empty() || !BASS_ChannelIsActive(channel.Channel))
			return {};

		return { channel.Track, BASS_ChannelGetPosition(channel.Channel, BASS_POS_BYTE) };
	}

	float SoundTrackManager::GetLoudness(int channelID) const
	{
		// For const methods, we can't auto-create, so just check bounds
		if (channelID < 0 || channelID >= m_Channels.size())
			return 0.0f;

		const auto& channel = m_Channels[channelID];
		if (!channel.Active || !BASS_ChannelIsActive(channel.Channel))
			return 0.0f;

		float level = 0.0f;
		BASS_ChannelGetLevelEx(channel.Channel, &level, 0.1f, BASS_LEVEL_MONO | BASS_LEVEL_RMS);
		return std::clamp(level * 2.0f, 0.0f, 1.0f);
	}

	void SoundTrackManager::SetGlobalVolume(int volume)
	{
		m_GlobalVolume = std::clamp(volume, 0, 100);

		for (int i = 0; i < m_Channels.size(); i++)
		{
			if (m_Channels[i].Active)
				ApplyVolume(i, m_Channels[i].Volume);
		}
	}

	void SoundTrackManager::SetChannelVolume(int channelID, float volume)
	{
		if (!EnsureChannelExists(channelID))
			return;

		m_Channels[channelID].Volume = std::clamp(volume, 0.0f, 1.0f);
		ApplyVolume(channelID, m_Channels[channelID].Volume);
	}

	bool SoundTrackManager::AddChannel()
	{
		// Add a single channel at the end
		if (m_Channels.size() >= m_MaxChannels)
		{
			TENLog("Cannot add channel: maximum of " + std::to_string(m_MaxChannels) +
				" channels reached", LogLevel::Warning);
			return false;
		}

		TrackChannel newChannel;
		newChannel.Reset();
		m_Channels.push_back(newChannel);

		TENLog("Manually added channel " + std::to_string(m_Channels.size() - 1), LogLevel::Info);
		return true;
	}

	void SoundTrackManager::Update()
	{
		// Clean up any channels that have finished playing
		for (auto& channel : m_Channels)
		{
			if (channel.Active && channel.Channel)
			{
				if (BASS_ChannelIsActive(channel.Channel) == BASS_ACTIVE_STOPPED)
				{
					channel.Reset();
				}
			}
		}
	}
}