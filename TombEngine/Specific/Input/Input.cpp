#include "framework.h"
#include "Specific/Input/Input.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_gamepad.h>
#include "Game/camera.h"
#include "Game/Gui.h"
#include "Game/items.h"
#include "Game/savegame.h"
#include "Math/Math.h"
#include "Renderer/Renderer.h"
#include "Sound/sound.h"
#include "Specific/clock.h"
#include "Specific/trutils.h"
#include "Specific/engine_main.h"

using namespace TEN::Gui;
using namespace TEN::Math;
using namespace TEN::Utils;
using TEN::Renderer::g_Renderer;

// Big TODO: Make an Input class and handle everything inside it.

namespace TEN::Input
{
	constexpr auto AXIS_SCALE			 = 1.5f;
	constexpr auto AXIS_DEADZONE		 = 8000;
	constexpr auto AXIS_OFFSET			 = 0.2f;
	constexpr auto MOUSE_AXIS_CONSTRAINT = 100.0f;

	// Globals

	RumbleData									   RumbleInfo = {};
	std::unordered_map<int, float>				   KeyMap;			// Key = key ID, value = key value.
	std::unordered_map<ActionID, Action>		   ActionMap;		// Key = action ID, value = action.
	std::unordered_map<ActionID, ActionQueueState> ActionQueueMap;	// Key = action ID, value = action queue state.
	std::unordered_map<AxisID, Vector2>			   AxisMap;			// Key = axis ID, value = axis.

	bool InputLocked = false; // Disables control polling in case application is defocused.

	// SDL3 handles
	static SDL_Gamepad* SdlGamepad = nullptr;
	static bool         SdlHasRumble = false;
	static int			SdlMouseWheelX = 0;
	static int			SdlMouseWheelY = 0;

	void OnSDLEvent(const SDL_Event& e)
	{
		if (e.type == SDL_EVENT_MOUSE_WHEEL)
		{
			SdlMouseWheelX += e.wheel.x;
			SdlMouseWheelY += e.wheel.y;
		}
	}

	void InitializeInput()
	{
		TENLog("Initializing input system (SDL)...", LogLevel::Info);

		RumbleInfo = {};

		// Initialize key map.
		for (int i = 0; i < KEY_COUNT; i++)
			KeyMap[i] = 0.0f;

		// Initialize action and action queue maps.
		for (int i = 0; i < (int)ActionID::Count; i++)
		{
			auto actionID = (ActionID)i;
			ActionMap[actionID] = Action(actionID);
			ActionQueueMap[actionID] = ActionQueueState::None;
		}

		// Initialize axis map.
		for (int i = 0; i < (int)AxisID::Count; i++)
		{
			auto axisID = (AxisID)i;
			AxisMap[axisID] = Vector2::Zero;
		}

		// Assumo che SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS, ...) sia già stato fatto altrove.
		// Qui attivo solo le parti per gamepad/joystick/haptics.
		if (SDL_InitSubSystem(SDL_INIT_GAMEPAD | SDL_INIT_JOYSTICK | SDL_INIT_HAPTIC) == false)
		{
			TENLog(
				std::string("SDL_InitSubSystem for input failed: ") + SDL_GetError(),
				LogLevel::Warning);
			return;
		}

		// Apri il primo gamepad disponibile (se presente).
		int count = 0;
		SDL_JoystickID* ids = SDL_GetGamepads(&count);
		if (!ids || count == 0)
		{
			TENLog("No gamepads found.", LogLevel::Info);
			if (ids)
				SDL_free(ids);
			return;
		}

		SdlGamepad = SDL_OpenGamepad(ids[0]);
		if (!SdlGamepad)
		{
			TENLog(
				std::string("Failed to open gamepad: ") + SDL_GetError(),
				LogLevel::Warning);
			SDL_free(ids);
			return;
		}

		TENLog(
			"Found " + std::to_string(count) + " connected game controller" + ((count > 1) ? "s." : "."),
			LogLevel::Info);

		for (int i = 0; i < count; ++i)
		{
			const char* name = SDL_GetGamepadNameForID(ids[i]);
			TENLog("Gamepad " + std::to_string(i) + ": '" + std::string(name ? name : "<unknown>") + "'",
				LogLevel::Info);
		}
		SDL_free(ids);

		const char* usedName = SDL_GetGamepadName(SdlGamepad);
		TENLog("Using '" + std::string(usedName ? usedName : "<unknown>") + "' device for input.",
			LogLevel::Info);

		SDL_PropertiesID props = SDL_GetGamepadProperties(SdlGamepad);
		if (props != 0)
		{
			bool hasRumble = SDL_GetBooleanProperty(
				props,
				SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN,
				false);

			SdlHasRumble = (hasRumble == true);
		}

		if (SdlHasRumble)
		{
			TENLog("Controller supports rumble.", LogLevel::Info);
		}
		else
		{
			TENLog("Controller does not report rumble capability.", LogLevel::Info);
		}

		// Se è un controller tipo Xbox, applichiamo i default XInput
		if (ApplyDefaultXInputBindings())
		{
			g_Configuration.EnableRumble = SdlHasRumble;
			g_Configuration.EnableThumbstickCamera = true;
			SaveConfiguration();
		}
	}

	void DeinitializeInput()
	{
		TENLog("Shutting down SDL input...", LogLevel::Info);

		if (SdlGamepad)
		{
			SDL_CloseGamepad(SdlGamepad);
			SdlGamepad = nullptr;
		}

		SdlHasRumble = false;
		SdlMouseWheelX = 0;
		SdlMouseWheelY = 0;
	}

	void SetInputLockState(bool locked)
	{
		InputLocked = locked;
	}

	void ClearInputData()
	{
		for (auto& [keyID, value] : KeyMap)
			value = 0.0f;

		for (auto& [axisID, axis] : AxisMap)
			axis = Vector2::Zero;
	}

	void ApplyActionQueue()
	{
		for (int i = 0; i < (int)ActionID::Count; i++)
		{
			auto actionID = (ActionID)i;
			switch (ActionQueueMap[actionID])
			{
			default:
			case ActionQueueState::None:
				break;

			case ActionQueueState::Update:
				ActionMap[actionID].Update(true);
				break;

			case ActionQueueState::Clear:
				ActionMap[actionID].Clear();
				break;
			}
		}

		for (auto& [actionID, queue] : ActionQueueMap)
			queue = ActionQueueState::None;
	}

	static bool TestBoundKey(int keyID)
	{
		for (int i = 1; i >= 0; i--)
		{
			auto profileID = (BindingProfileID)i;
			for (int j = 0; j < (int)ActionID::Count; j++)
			{
				auto actionID = (ActionID)j;
				if (g_Bindings.GetBoundKeyID(profileID, actionID) == keyID)
					return true;
			}
		}

		return false;
	}

	// Merge right and left Ctrl, Shift, and Alt keys.
	static int WrapSimilarKeys(int source)
	{
		switch (source)
		{
		case SDL_SCANCODE_LCTRL:
			return SDL_SCANCODE_RCTRL;

		case SDL_SCANCODE_LSHIFT:
			return SDL_SCANCODE_RSHIFT;

		case SDL_SCANCODE_LALT:
			return SDL_SCANCODE_RALT;
		}

		return source;
	}

	void DefaultConflict()
	{
		for (const auto& actionIDGroup : ACTION_ID_GROUPS)
		{
			for (auto actionID : actionIDGroup)
			{
				g_Bindings.SetConflict(actionID, false);

				int key = g_Bindings.GetBoundKeyID(BindingProfileID::Default, actionID);
				for (auto conflictActionID : actionIDGroup)
				{
					if (key != g_Bindings.GetBoundKeyID(BindingProfileID::Custom, conflictActionID))
						continue;

					g_Bindings.SetConflict(actionID, true);
					break;
				}
			}
		}
	}

	static void SetDiscreteAxisValues(unsigned int keyID)
	{
		for (int i = 0; i < (int)BindingProfileID::Count; i++)
		{
			auto profileID = (BindingProfileID)i;
			if (g_Bindings.GetBoundKeyID(profileID, In::Forward) == keyID)
			{
				AxisMap[AxisID::Move].y = 1.0f;
			}
			else if (g_Bindings.GetBoundKeyID(profileID, In::Back) == keyID)
			{
				AxisMap[AxisID::Move].y = -1.0f;
			}
			else if (g_Bindings.GetBoundKeyID(profileID, In::Left) == keyID)
			{
				AxisMap[AxisID::Move].x = -1.0f;
			}
			else if (g_Bindings.GetBoundKeyID(profileID, In::Right) == keyID)
			{
				AxisMap[AxisID::Move].x = 1.0f;
			}
		}
	}

	static void ReadKeyboard()
	{
		if (InputLocked)
			return;

		int numKeys = 0;
		const bool* state = SDL_GetKeyboardState(&numKeys);

		for (int scancode = 0; scancode < numKeys; ++scancode)
		{
			if (!state[scancode])
				continue;

			int key = WrapSimilarKeys(scancode);
			KeyMap[key] = 1.0f;

			// Interpreta i tasti direzionali come assi discreti
			SetDiscreteAxisValues(key);
		}
	}


	static void ReadMouse()
	{
		if (InputLocked)
			return;

		// Stato assoluto (posizione + bottoni)
		float mouseX = 0, mouseY = 0;
		Uint32 buttons = SDL_GetMouseState(&mouseX, &mouseY);

		for (int i = 0; i < MOUSE_BUTTON_COUNT; i++)
		{
			// Mappo: 0=Left,1=Right,2=Middle,3=X1,4=X2
			Uint32 mask = SDL_BUTTON_MASK(i + 1);
			KeyMap[KEY_OFFSET_MOUSE + i] = (buttons & mask) ? 1.0f : 0.0f;
		}

		// Movimento relativo (per gli assi)
		float relX = 0, relY = 0;
		SDL_GetRelativeMouseState(&relX, &relY);

		// "Z" (rotellina): accumulato via eventi SDL_EVENT_MOUSE_WHEEL
		int relZ = SdlMouseWheelY;
		SdlMouseWheelX = 0;
		SdlMouseWheelY = 0;

		// Registra i tasti discreti per X-/X+, Y-/Y+, Z-/Z+
		int baseIndex = KEY_OFFSET_MOUSE + MOUSE_BUTTON_COUNT;
		for (int pass = 0; pass < (MOUSE_AXIS_COUNT * 2); pass++)
		{
			switch (pass)
			{
				// Mouse X-
			case 0:
				if (relX >= 0)
					continue;
				break;

				// Mouse X+
			case 1:
				if (relX <= 0)
					continue;
				break;

				// Mouse Y-
			case 2:
				if (relY >= 0)
					continue;
				break;

				// Mouse Y+
			case 3:
				if (relY <= 0)
					continue;
				break;

				// Mouse Z-
			case 4:
				if (relZ >= 0)
					continue;
				break;

				// Mouse Z+
			case 5:
				if (relZ <= 0)
					continue;
				break;
			}

			int keyID = baseIndex + pass;
			KeyMap[keyID] = 1.0f;
			SetDiscreteAxisValues(keyID);
		}

		// Normalizza come facevi con OIS
		auto rawAxes = Vector2((float)relX, (float)relY);
		auto normAxes = Vector2(
			(((rawAxes.x - -DISPLAY_SPACE_RES.x) * 2.0f) / float(DISPLAY_SPACE_RES.x - -DISPLAY_SPACE_RES.x)) - 1.0f,
			(((rawAxes.y - -DISPLAY_SPACE_RES.y) * 2.0f) / float(DISPLAY_SPACE_RES.y - -DISPLAY_SPACE_RES.y)) - 1.0f);

		float sensitivity = (g_Configuration.MouseSensitivity * 0.1f) + 0.4f;
		normAxes *= sensitivity;

		AxisMap[AxisID::Mouse] = normAxes;
	}
	
	static void ReadGamepad()
	{
		if (InputLocked || !SdlGamepad)
			return;

		// Aggiorna lo stato interno dei joystick/gamepad (serve anche per il rumble)
		SDL_UpdateJoysticks();

		// Bottoni
		for (int b = 0; b < GAMEPAD_BUTTON_COUNT; b++)
		{
			auto sdlButton = static_cast<SDL_GamepadButton>(b);
			bool pressed = SDL_GetGamepadButton(SdlGamepad, sdlButton) != 0;
			KeyMap[KEY_OFFSET_GAMEPAD + b] = pressed ? 1.0f : 0.0f;
		}

		// Assi (stick + trigger)
		for (int axis = 0; axis < GAMEPAD_AXIS_COUNT; axis++)
		{
			if (axis >= SDL_GAMEPAD_AXIS_COUNT)
				break;

			Sint16 raw = SDL_GetGamepadAxis(SdlGamepad, static_cast<SDL_GamepadAxis>(axis));

			if (std::abs(raw) < AXIS_DEADZONE)
				continue;

			float normalizedValue =
				float(raw + (raw > 0 ? -AXIS_DEADZONE : AXIS_DEADZONE)) /
				float(SHRT_MAX - AXIS_DEADZONE);

			float scaledValue = (std::abs(normalizedValue) * AXIS_SCALE) + AXIS_OFFSET;

			int negKeyID = (KEY_OFFSET_GAMEPAD + GAMEPAD_BUTTON_COUNT) + (axis * 2);
			int posKeyID = negKeyID + 1;

			KeyMap[negKeyID] = (normalizedValue > 0) ? std::abs(normalizedValue) : 0.0f;
			KeyMap[posKeyID] = (normalizedValue < 0) ? std::abs(normalizedValue) : 0.0f;

			int usedKeyID = (normalizedValue > 0) ? negKeyID : posKeyID;

			if (g_Bindings.GetBoundKeyID(BindingProfileID::Custom, In::Forward) == usedKeyID)
			{
				AxisMap[AxisID::Move].y = std::abs(scaledValue);
			}
			else if (g_Bindings.GetBoundKeyID(BindingProfileID::Custom, In::Back) == usedKeyID)
			{
				AxisMap[AxisID::Move].y = -std::abs(scaledValue);
			}
			else if (g_Bindings.GetBoundKeyID(BindingProfileID::Custom, In::Left) == usedKeyID)
			{
				AxisMap[AxisID::Move].x = -std::abs(scaledValue);
			}
			else if (g_Bindings.GetBoundKeyID(BindingProfileID::Custom, In::Right) == usedKeyID)
			{
				AxisMap[AxisID::Move].x = std::abs(scaledValue);
			}
			else if (!TestBoundKey(usedKeyID))
			{
				// Se non è usato come movimento, lo uso come camera
				if ((axis % 2) == 0)
					AxisMap[AxisID::Camera].y = normalizedValue;
				else
					AxisMap[AxisID::Camera].x = normalizedValue;
			}
		}

		// D-Pad: mappato su 4 "tasti" come prima coi POV
		int baseKeyID = (KEY_OFFSET_GAMEPAD + GAMEPAD_BUTTON_COUNT) + (GAMEPAD_AXIS_COUNT * 2);

		if (SDL_GetGamepadButton(SdlGamepad, SDL_GAMEPAD_BUTTON_DPAD_UP))
		{
			int keyID = baseKeyID + 0;
			KeyMap[keyID] = 1.0f;
			SetDiscreteAxisValues(keyID);
		}
		if (SDL_GetGamepadButton(SdlGamepad, SDL_GAMEPAD_BUTTON_DPAD_DOWN))
		{
			int keyID = baseKeyID + 1;
			KeyMap[keyID] = 1.0f;
			SetDiscreteAxisValues(keyID);
		}
		if (SDL_GetGamepadButton(SdlGamepad, SDL_GAMEPAD_BUTTON_DPAD_LEFT))
		{
			int keyID = baseKeyID + 2;
			KeyMap[keyID] = 1.0f;
			SetDiscreteAxisValues(keyID);
		}
		if (SDL_GetGamepadButton(SdlGamepad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT))
		{
			int keyID = baseKeyID + 3;
			KeyMap[keyID] = 1.0f;
			SetDiscreteAxisValues(keyID);
		}
	}


	static float Key(ActionID actionID)
	{
		int keyID = OIS::KC_UNASSIGNED;
		for (int i = (int)BindingProfileID::Count - 1; i >= 0; i--)
		{
			auto profileID = (BindingProfileID)i;
			if (profileID == BindingProfileID::Default && g_Bindings.TestConflict(actionID))
				continue;

			int newKeyID = g_Bindings.GetBoundKeyID(profileID, actionID);
			if (KeyMap[newKeyID] != 0.0f)
			{
				keyID = newKeyID;
				break;
			}
		}

		return KeyMap[keyID];
	}

	void SolveActionCollisions()
	{
		// Block simultaneous Left+Right actions.
		if (IsHeld(In::Left) && IsHeld(In::Right))
		{
			ClearAction(In::Left);
			ClearAction(In::Right);
		}
	}

	static void HandleHotkeyActions()
	{
		// Save screenshot.
		static bool dbScreenshot = true;
		if ((KeyMap[SDL_SCANCODE_PRINTSCREEN] || KeyMap[SDL_SCANCODE_F12]) && dbScreenshot)
			g_Renderer.SaveScreenshot();
		dbScreenshot = !(KeyMap[SDL_SCANCODE_PRINTSCREEN] || KeyMap[SDL_SCANCODE_F12]);

		// Toggle fullscreen (Alt+Enter)
		static bool dbFullscreen = true;
		bool altDown = KeyMap[SDL_SCANCODE_LALT] || KeyMap[SDL_SCANCODE_RALT];
		if (altDown && KeyMap[SDL_SCANCODE_RETURN] && dbFullscreen)
		{
			g_Configuration.EnableWindowedMode = !g_Configuration.EnableWindowedMode;
			SaveConfiguration();
			g_Renderer.ToggleFullScreen();
		}
		dbFullscreen = !(altDown && KeyMap[SDL_SCANCODE_RETURN]);

		if (!DebugMode)
			return;

		// Switch debug page.
		static bool dbDebugPage = true;
		if ((KeyMap[SDL_SCANCODE_F10] || KeyMap[SDL_SCANCODE_F11]) && dbDebugPage)
			g_Renderer.SwitchDebugPage(KeyMap[SDL_SCANCODE_F10]);
		dbDebugPage = !(KeyMap[SDL_SCANCODE_F10] || KeyMap[SDL_SCANCODE_F11]);

		// Reload shaders.
		static bool dbReloadShaders = true;
		if (KeyMap[SDL_SCANCODE_F9] && dbReloadShaders)
			g_Renderer.ReloadShaders();
		dbReloadShaders = !KeyMap[SDL_SCANCODE_F9];
	}


	void Rumble(float power, float delaySec, RumbleMode mode)
	{
		if (!g_Configuration.EnableRumble || !SdlGamepad || !SdlHasRumble)
			return;

		power = std::clamp(power, 0.0f, 1.0f);

		if (power == 0.0f || RumbleInfo.Power)
			return;

		RumbleInfo.Mode = mode;
		RumbleInfo.FadeSpeed = power / (delaySec * FPS);
		RumbleInfo.Power = power + RumbleInfo.FadeSpeed;
		RumbleInfo.LastPower = RumbleInfo.Power;
	}

	static void UpdateRumble()
	{
		if (!SdlGamepad || !SdlHasRumble || !RumbleInfo.Power)
			return;

		RumbleInfo.Power -= RumbleInfo.FadeSpeed;

		// Come prima: evitiamo update troppo frequenti
		if (RumbleInfo.Power >= 0.2f && (RumbleInfo.LastPower - RumbleInfo.Power) < 0.1f)
			return;

		if (RumbleInfo.Power <= 0.0f)
		{
			StopRumble();
			return;
		}

		float power = std::clamp(RumbleInfo.Power, 0.0f, 1.0f);

		Uint16 left = 0;
		Uint16 right = 0;
		switch (RumbleInfo.Mode)
		{
		case RumbleMode::Left:  left = (Uint16)(power * 0xFFFF); break;
		case RumbleMode::Right: right = (Uint16)(power * 0xFFFF); break;
		case RumbleMode::Both:  left = right = (Uint16)(power * 0xFFFF); break;
		}

		// durata ~1 frame
		Uint32 durationMs = 16;

		if (!SDL_RumbleGamepad(SdlGamepad, left, right, durationMs))
		{
			TENLog(std::string("Error updating vibration effect: ") + SDL_GetError(), LogLevel::Error);
			SdlHasRumble = false; // evito spam se fallisce sempre
		}

		RumbleInfo.LastPower = RumbleInfo.Power;
	}

	void UpdateInputActions(bool allowAsyncUpdate, bool applyQueue)
	{
		// Don't update input data during frameskip.
		if (allowAsyncUpdate || !g_Synchronizer.Locked())
		{
			ClearInputData();
			UpdateRumble();
			ReadKeyboard();
			ReadMouse();
			ReadGamepad();
		}

		DefaultConflict();

		// Update action map.
		for (auto& [actionID, action] : ActionMap)
			action.Update(Key(action.GetID()));

		if (applyQueue)
			ApplyActionQueue();

		// Additional handling.
		HandleHotkeyActions();
		SolveActionCollisions();
	}

	void ClearAllActions()
	{
		for (auto& [actionID, action] : ActionMap)
			action.Clear();

		for (auto& [actionID, queue] : ActionQueueMap)
			queue = ActionQueueState::None;
	}

	void StopRumble()
	{
		if (SdlGamepad && SdlHasRumble)
			SDL_RumbleGamepad(SdlGamepad, 0, 0, 0);

		RumbleInfo = {};
	}

	static void ApplyBindings(const BindingProfile& set)
	{
		g_Bindings.SetBindingProfile(BindingProfileID::Custom, set);
	}

	void ApplyDefaultBindings()
	{
		ApplyBindings(DEFAULT_KEYBOARD_MOUSE_BINDING_PROFILE);
		ApplyDefaultXInputBindings();
	}

	bool ApplyDefaultXInputBindings()
	{
		if (!SdlGamepad)
			return false;

		for (int i = 0; i < (int)ActionID::Count; i++)
		{
			auto actionID = (ActionID)i;

			int defaultKeyID = g_Bindings.GetBoundKeyID(BindingProfileID::Default, actionID);
			int userKeyID = g_Bindings.GetBoundKeyID(BindingProfileID::Custom, actionID);

			if (userKeyID != OIS::KC_UNASSIGNED &&
				userKeyID != defaultKeyID)
			{
				return false;
			}
		}

		auto type = SDL_GetGamepadType(SdlGamepad);
		if (type == SDL_GAMEPAD_TYPE_XBOXONE ||
			type == SDL_GAMEPAD_TYPE_XBOX360 /* ||
			type == SDL_GAMEPAD_TYPE_XBOXONE*/)
		{
			ApplyBindings(DEFAULT_GAMEPAD_BINDING_PROFILE);
			g_Configuration.Bindings = g_Bindings.GetBindingProfile(BindingProfileID::Custom);
			g_Configuration.EnableRumble = true;
			g_Configuration.EnableThumbstickCamera = true;
			return true;
		}
		return false;
	}

	Vector2 GetMouse2DPosition()
	{
		float x = 0, y = 0;
		SDL_GetMouseState(&x, &y);

		auto areaRes = g_Renderer.GetScreenResolution();
		auto areaResFloat = Vector2(areaRes.x, areaRes.y);
		auto areaPos = Vector2((float)x, (float)y);

		return (DISPLAY_SPACE_RES * (areaPos / areaResFloat));
	}


	void ClearAction(ActionID actionID)
	{
		ActionMap[actionID].Clear();
	}

	bool NoAction()
	{
		for (const auto& [actionID, action] : ActionMap)
		{
			if (action.IsHeld())
				return false;
		}

		return true;
	}

	bool IsClicked(ActionID actionID)
	{
		return ActionMap[actionID].IsClicked();
	}

	bool IsHeld(ActionID actionID, float delaySec)
	{
		return ActionMap[actionID].IsHeld(delaySec);
	}

	bool IsPulsed(ActionID actionID, float delaySec, float initialDelaySec)
	{
		return ActionMap[actionID].IsPulsed(delaySec, initialDelaySec);
	}

	bool IsReleased(ActionID actionID, float maxDelaySec)
	{
		return ActionMap[actionID].IsReleased(maxDelaySec);
	}

	float GetActionValue(ActionID actionID)
	{
		return ActionMap[actionID].GetValue();
	}

	// Time in game frames.
	unsigned int GetActionTimeActive(ActionID actionID)
	{
		return ActionMap[actionID].GetTimeActive();
	}

	// Time in game frames.
	unsigned int GetActionTimeInactive(ActionID actionID)
	{
		return ActionMap[actionID].GetTimeInactive();
	}

	bool IsDirectionalActionHeld()
	{
		return (IsHeld(In::Forward) || IsHeld(In::Back) || IsHeld(In::Left) || IsHeld(In::Right));
	}

	bool IsWakeActionHeld()
	{
		if (IsDirectionalActionHeld() || IsHeld(In::StepLeft) || IsHeld(In::StepRight) ||
			IsHeld(In::Walk) || IsHeld(In::Jump) || IsHeld(In::Sprint) || IsHeld(In::Roll) || IsHeld(In::Crouch) ||
			IsHeld(In::Draw) || IsHeld(In::Flare) || IsHeld(In::Action))
		{
			return true;
		}

		return false;
	}

	bool IsOpticActionHeld()
	{
		return (IsDirectionalActionHeld() || IsHeld(In::Action) || IsHeld(In::Crouch) || IsHeld(In::Sprint));
	}

	const Vector2& GetMoveAxis()
	{
		return AxisMap[AxisID::Move];
	}

	const Vector2& GetCameraAxis()
	{
		return AxisMap[AxisID::Camera];
	}

	const Vector2& GetMouseAxis()
	{
		return AxisMap[AxisID::Mouse];
	}
}
