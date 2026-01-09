#pragma once
#include <string>
#include <vector>
#include <optional>
#include <map>
#include <bass.h>

namespace TEN::Sound
{
	// Channel flags for configuring playback behavior
	enum class TrackFlags : uint32_t
	{
		None = 0,
		Loop = 1 << 0,
		Crossfade = 1 << 1,
		AutoFree = 1 << 2,
		ShuffleStart = 1 << 3,	// Start at random position
		DampBGM = 1 << 4,		// Damp background music when playing
		RestoreBGM = 1 << 5		// Restore BGM volume when finished
	};

	inline TrackFlags operator|(TrackFlags a, TrackFlags b)
	{
		return static_cast<TrackFlags>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
	}

	inline bool operator&(TrackFlags a, TrackFlags b)
	{
		return (static_cast<uint32_t>(a) & static_cast<uint32_t>(b)) != 0;
	}

	// Preset configurations for common use cases
	struct TrackPreset
	{
		TrackFlags Flags;
		int FadeInTime;
		int FadeOutTime;
		int CrossfadeTime;

		static TrackPreset OneShot()
		{
			return { TrackFlags::AutoFree | TrackFlags::DampBGM | TrackFlags::RestoreBGM, 0, 500, 0 };
		}

		static TrackPreset Voice()
		{
			return { TrackFlags::AutoFree, 0, 500, 0 };
		}

		static TrackPreset BackgroundMusic()
		{
			return { TrackFlags::Loop | TrackFlags::Crossfade | TrackFlags::ShuffleStart, 0, 0, 2000 };
		}

		static TrackPreset Custom(TrackFlags flags, int fadeIn, int fadeOut, int crossfade)
		{
			return { flags, fadeIn, fadeOut, crossfade };
		}
	};

	class SoundTrackManager
	{
	private:
		struct TrackChannel
		{
			HSTREAM Channel = NULL;
			std::string Track;
			TrackFlags Flags = TrackFlags::None;
			int FadeInTime = 0;
			int FadeOutTime = 0;
			int CrossfadeTime = 0;
			float Volume = 1.0f;
			bool Active = false;

			void Reset()
			{
				Channel = NULL;
				Track.clear();
				Flags = TrackFlags::None;
				Active = false;
			}
		};

		std::vector<TrackChannel> m_Channels;
		int m_GlobalVolume;
		std::string m_AudioDirectory;
		int m_MaxChannels;

		// Private helper methods
		bool EnsureChannelExists(int channelID);
		bool LoadTrackFile(const std::string& track, std::string& outFullPath);
		void ApplyVolume(int channelID, float volume, int slideTime = 0);
		void HandleCrossfade(int channelID, const TrackChannel& newChannel);
		void HandleBGMDamping(bool damp, int fadeTime);
		static void CALLBACK OnTrackFinished(HSYNC handle, DWORD channel, DWORD data, void* userData);

	public:
		static const int DEFAULT_BGM_CHANNEL = 0;
		static const int DEFAULT_ONESHOT_CHANNEL = 1;
		static const int DEFAULT_VOICE_CHANNEL = 2;
		static const int DEFAULT_CHANNEL_COUNT = 3;
		static const int MAX_CHANNELS = 16; // Reasonable upper limit

		explicit SoundTrackManager(int channelCount = DEFAULT_CHANNEL_COUNT, int maxChannels = MAX_CHANNELS);
		~SoundTrackManager();

		// Core playback functions
		bool Play(int channelID, const std::string& track, const TrackPreset& preset, std::optional<QWORD> startPos = std::nullopt);
		bool Play(int channelID, const std::string& track, TrackFlags flags = TrackFlags::None,
			int fadeInTime = 0, int fadeOutTime = 500, int crossfadeTime = 0, std::optional<QWORD> startPos = std::nullopt);

		void Stop(int channelID, std::optional<int> fadeOutTime = std::nullopt);
		void StopAll(std::optional<int> fadeOutTime = std::nullopt, bool excludeChannel = false, int excludeChannelID = -1);

		void Pause(int channelID);
		void PauseAll(bool excludeChannel = false, int excludeChannelID = -1);

		void Resume(int channelID);
		void ResumeAll();

		// Query functions
		bool IsPlaying(int channelID) const;
		bool IsPlaying(const std::string& trackName) const;
		int FindPlayingTrack(const std::string& trackName) const;

		std::string GetTrackName(int channelID) const;
		QWORD GetPlaybackPosition(int channelID) const;
		std::pair<std::string, QWORD> GetTrackInfo(int channelID) const;
		float GetLoudness(int channelID) const;

		// Volume control
		void SetGlobalVolume(int volume);
		int GetGlobalVolume() const { return m_GlobalVolume; }
		void SetChannelVolume(int channelID, float volume);

		// Configuration
		void SetAudioDirectory(const std::string& directory) { m_AudioDirectory = directory; }
		int GetChannelCount() const { return static_cast<int>(m_Channels.size()); }
		bool AddChannel(); // Dynamically add a new channel

		// Utility
		void Update(); // Call this each frame to handle cleanup
	};

	// Global instance - define in cpp file
	extern SoundTrackManager* g_SoundTrackManager;
}