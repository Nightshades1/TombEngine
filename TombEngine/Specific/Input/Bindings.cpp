#include "framework.h"
#include "Specific/Input/Bindings.h"
#include "Specific/Input/OIS_Keys.h"
#include "Specific/Input/InputAction.h"
#include "Specific/Input/Keys.h"
#include <SDL3/SDL.h>

namespace TEN::Input
{
	BindingManager g_Bindings;

	const BindingProfile DEFAULT_KEYBOARD_MOUSE_BINDING_PROFILE =
	{
		{ In::Forward,		  SDL_SCANCODE_UP },
		{ In::Back,			  SDL_SCANCODE_DOWN },
		{ In::Left,			  SDL_SCANCODE_LEFT },
		{ In::Right,		  SDL_SCANCODE_RIGHT },
		{ In::StepLeft,		  SDL_SCANCODE_DELETE },
		{ In::StepRight,	  SDL_SCANCODE_PAGEDOWN },
		{ In::Action,		  SDL_SCANCODE_RCTRL },
		{ In::Walk,			  SDL_SCANCODE_RSHIFT },
		{ In::Sprint,		  SDL_SCANCODE_SLASH },
		{ In::Crouch,		  SDL_SCANCODE_PERIOD },
		{ In::Jump,			  SDL_SCANCODE_RALT },
		{ In::Roll,			  SDL_SCANCODE_END },
		{ In::Draw,			  SDL_SCANCODE_SPACE },
		{ In::Look,			  SDL_SCANCODE_KP_0 },

		{ In::Accelerate,	  SDL_SCANCODE_RCTRL },
		{ In::Reverse,		  SDL_SCANCODE_DOWN },
		{ In::Faster,		  SDL_SCANCODE_SLASH },
		{ In::Slower,		  SDL_SCANCODE_RSHIFT },
		{ In::Brake,		  SDL_SCANCODE_RALT },
		{ In::Fire,			  SDL_SCANCODE_SPACE },

		{ In::Flare,		  SDL_SCANCODE_COMMA },
		{ In::SmallMedipack,  SDL_SCANCODE_MINUS },
		{ In::LargeMedipack,  SDL_SCANCODE_EQUALS },
		{ In::PreviousWeapon, SDL_SCANCODE_LEFTBRACKET },
		{ In::NextWeapon,	  SDL_SCANCODE_RIGHTBRACKET },
		{ In::Weapon1,		  SDL_SCANCODE_1 },
		{ In::Weapon2,		  SDL_SCANCODE_2 },
		{ In::Weapon3,		  SDL_SCANCODE_3 },
		{ In::Weapon4,		  SDL_SCANCODE_4 },
		{ In::Weapon5,		  SDL_SCANCODE_5 },
		{ In::Weapon6,		  SDL_SCANCODE_6 },
		{ In::Weapon7,		  SDL_SCANCODE_7 },
		{ In::Weapon8,		  SDL_SCANCODE_8 },
		{ In::Weapon9,		  SDL_SCANCODE_9 },
		{ In::Weapon10,		  SDL_SCANCODE_0 },

		{ In::Select,		  SDL_SCANCODE_RETURN },
		{ In::Deselect,		  SDL_SCANCODE_ESCAPE },
		{ In::Pause,		  SDL_SCANCODE_P },
		{ In::Inventory,	  SDL_SCANCODE_ESCAPE },
		{ In::Save,			  SDL_SCANCODE_F5 },
		{ In::Load,			  SDL_SCANCODE_F6 }
	};

	const BindingProfile DEFAULT_GAMEPAD_BINDING_PROFILE =
	{
		{ In::Forward,		  XK_AXIS_X_NEG },
		{ In::Back,			  XK_AXIS_X_POS },
		{ In::Left,			  XK_AXIS_Y_NEG },
		{ In::Right,		  XK_AXIS_Y_POS },
		{ In::StepLeft,		  XK_L_STICK },
		{ In::StepRight,	  XK_R_STICK },
		{ In::Action,		  XK_A },
		{ In::Walk,			  XK_R_SHIFT },
		{ In::Sprint,		  XK_AXIS_R_TRIGGER_NEG },
		{ In::Crouch,		  XK_AXIS_L_TRIGGER_NEG },
		{ In::Jump,			  XK_X },
		{ In::Roll,			  XK_B },
		{ In::Draw,			  XK_Y },
		{ In::Look,			  XK_L_SHIFT },

		{ In::Accelerate,	  XK_A },
		{ In::Reverse,		  XK_AXIS_X_POS },
		{ In::Faster,		  XK_AXIS_R_TRIGGER_NEG },
		{ In::Slower,		  XK_R_SHIFT },
		{ In::Brake,		  XK_X },
		{ In::Fire,			  XK_AXIS_L_TRIGGER_NEG },

		{ In::Flare,		  XK_DPAD_DOWN },
		// queste azioni secondarie restano su tastiera
		{ In::SmallMedipack,  SDL_SCANCODE_MINUS },
		{ In::LargeMedipack,  SDL_SCANCODE_EQUALS },
		{ In::PreviousWeapon, SDL_SCANCODE_LEFTBRACKET },
		{ In::NextWeapon,	  SDL_SCANCODE_RIGHTBRACKET },
		{ In::Weapon1,		  SDL_SCANCODE_1 },
		{ In::Weapon2,		  SDL_SCANCODE_2 },
		{ In::Weapon3,		  SDL_SCANCODE_3 },
		{ In::Weapon4,		  SDL_SCANCODE_4 },
		{ In::Weapon5,		  SDL_SCANCODE_5 },
		{ In::Weapon6,		  SDL_SCANCODE_6 },
		{ In::Weapon7,		  SDL_SCANCODE_7 },
		{ In::Weapon8,		  SDL_SCANCODE_8 },
		{ In::Weapon9,		  SDL_SCANCODE_9 },
		{ In::Weapon10,		  SDL_SCANCODE_0 },

		{ In::Select,		  SDL_SCANCODE_RETURN },
		{ In::Deselect,		  XK_SELECT },
		{ In::Pause,		  XK_START },
		{ In::Inventory,	  XK_SELECT },
		{ In::Save,			  SDL_SCANCODE_F5 },
		{ In::Load,			  SDL_SCANCODE_F6 }
	};

	const BindingProfile RAW_EVENT_BINDING_PROFILE
	{
		{ In::A,				SDL_SCANCODE_A },
		{ In::B,				SDL_SCANCODE_B },
		{ In::C,				SDL_SCANCODE_C },
		{ In::D,				SDL_SCANCODE_D },
		{ In::E,				SDL_SCANCODE_E },
		{ In::F,				SDL_SCANCODE_F },
		{ In::G,				SDL_SCANCODE_G },
		{ In::H,				SDL_SCANCODE_H },
		{ In::I,				SDL_SCANCODE_I },
		{ In::J,				SDL_SCANCODE_J },
		{ In::K,				SDL_SCANCODE_K },
		{ In::L,				SDL_SCANCODE_L },
		{ In::M,				SDL_SCANCODE_M },
		{ In::N,				SDL_SCANCODE_N },
		{ In::O,				SDL_SCANCODE_O },
		{ In::P,				SDL_SCANCODE_P },
		{ In::Q,				SDL_SCANCODE_Q },
		{ In::R,				SDL_SCANCODE_R },
		{ In::S,				SDL_SCANCODE_S },
		{ In::T,				SDL_SCANCODE_T },
		{ In::U,				SDL_SCANCODE_U },
		{ In::V,				SDL_SCANCODE_V },
		{ In::W,				SDL_SCANCODE_W },
		{ In::X,				SDL_SCANCODE_X },
		{ In::Y,				SDL_SCANCODE_Y },
		{ In::Z,				SDL_SCANCODE_Z },

		{ In::Num0,				SDL_SCANCODE_0 },
		{ In::Num1,				SDL_SCANCODE_1 },
		{ In::Num2,				SDL_SCANCODE_2 },
		{ In::Num3,				SDL_SCANCODE_3 },
		{ In::Num4,				SDL_SCANCODE_4 },
		{ In::Num5,				SDL_SCANCODE_5 },
		{ In::Num6,				SDL_SCANCODE_6 },
		{ In::Num7,				SDL_SCANCODE_7 },
		{ In::Num8,				SDL_SCANCODE_8 },
		{ In::Num9,				SDL_SCANCODE_9 },

		{ In::Minus,			SDL_SCANCODE_MINUS },
		{ In::Equals,			SDL_SCANCODE_EQUALS },
		{ In::Escape,			SDL_SCANCODE_ESCAPE },
		{ In::Tab, 				SDL_SCANCODE_TAB },
		{ In::Shift, 			SDL_SCANCODE_RSHIFT },
		{ In::Ctrl, 			SDL_SCANCODE_RCTRL },
		{ In::Alt, 				SDL_SCANCODE_RALT },
		{ In::Space, 			SDL_SCANCODE_SPACE },
		{ In::Home,				SDL_SCANCODE_HOME },
		{ In::End,				SDL_SCANCODE_END },
		{ In::Delete,			SDL_SCANCODE_DELETE },
		{ In::Return,			SDL_SCANCODE_RETURN },
		{ In::Backspace, 		SDL_SCANCODE_BACKSPACE },
		{ In::BracketLeft, 		SDL_SCANCODE_LEFTBRACKET },
		{ In::BracketRight,		SDL_SCANCODE_RIGHTBRACKET },
		{ In::Backslash, 		SDL_SCANCODE_BACKSLASH },
		{ In::Semicolon, 		SDL_SCANCODE_SEMICOLON },
		{ In::Apostrophe, 		SDL_SCANCODE_APOSTROPHE },
		{ In::Comma, 			SDL_SCANCODE_COMMA },
		{ In::Period, 			SDL_SCANCODE_PERIOD },
		{ In::Slash, 			SDL_SCANCODE_SLASH },
		{ In::ArrowUp, 			SDL_SCANCODE_UP },
		{ In::ArrowDown, 		SDL_SCANCODE_DOWN },
		{ In::ArrowLeft, 		SDL_SCANCODE_LEFT },
		{ In::ArrowRight, 		SDL_SCANCODE_RIGHT },

		{ In::MouseClickLeft,	 MK_LCLICK },
		{ In::MouseClickMiddle,  MK_MCLICK },
		{ In::MouseClickRight,	 MK_RCLICK },
		{ In::MouseScrollUp,	 MK_AXIS_Z_NEG },
		{ In::MouseScrollDown,	 MK_AXIS_Z_POS }
	};

	int BindingManager::GetBoundKeyID(BindingProfileID profileID, ActionID actionID) const
	{
		// Find binding profile.
		auto profileIt = _bindings.find(profileID);
		if (profileIt == _bindings.end())
			return KEY_UNASSIGNED;

		// Get binding profile.
		const auto& [inputDeviceID, profile] = *profileIt;

		// Find key-action binding.
		auto keyIt = profile.find(actionID);
		if (keyIt == profile.end())
			return KEY_UNASSIGNED;

		// Return key binding.
		const auto& [keyActionID, keyID] = *keyIt;
		return keyID;
	}

	const BindingProfile& BindingManager::GetBindingProfile(BindingProfileID profileID) const
	{
		// Find binding profile.
		auto profileIt = _bindings.find(profileID);
		TENAssert(profileIt != _bindings.end(), "Attempted to get missing binding profile " + std::to_string((int)profileID) + ".");

		// Return binding profile.
		const auto& [keyProfileID, profile] = *profileIt;
		return profile;
	}

	void BindingManager::SetKeyBinding(BindingProfileID profileID, ActionID actionID, int keyID)
	{
		// Overwrite or add key-action binding.
		_bindings[profileID][actionID] = keyID;
	}

	void BindingManager::SetBindingProfile(BindingProfileID profileID, const BindingProfile& bindingProfile)
	{
		// Overwrite or create binding profile.
		_bindings[profileID] = bindingProfile;
	}

	void BindingManager::SetDefaultBindingProfile(BindingProfileID profileID)
	{
		// Reset binding profile defaults.
		switch (profileID)
		{
		case BindingProfileID::Default:
			_bindings[profileID] = DEFAULT_KEYBOARD_MOUSE_BINDING_PROFILE;
			break;

		case BindingProfileID::Custom:
			_bindings[profileID] = DEFAULT_KEYBOARD_MOUSE_BINDING_PROFILE;
			break;

		default:
			TENLog("Failed to reset defaults for binding profile " + std::to_string((int)profileID) + ".", LogLevel::Warning);
			return;
		}
	}

	void BindingManager::SetConflict(ActionID actionID, bool value)
	{
		_conflicts[actionID] = value;
	}

	bool BindingManager::TestConflict(ActionID actionID)
	{
		return _conflicts.at(actionID);
	}

	void BindingManager::Initialize()
	{
		// Initialize bindings.
		_bindings =
		{
			{ BindingProfileID::Default, DEFAULT_KEYBOARD_MOUSE_BINDING_PROFILE },
			{ BindingProfileID::Custom,	 DEFAULT_KEYBOARD_MOUSE_BINDING_PROFILE },
			{ BindingProfileID::Raw,	 RAW_EVENT_BINDING_PROFILE }
		};

		// Initialize conflicts.
		_conflicts.reserve((int)ActionID::Count);
		for (int i = 0; i < (int)ActionID::Count; i++)
		{
			auto actionID = (ActionID)i;
			_conflicts.insert({ actionID, false });
		}
	}

	int BindingManager::MigrateOISKeyToSDL(int oldKey)
	{
		using KC = OIS::KeyCode;

		switch (oldKey)
		{
			// --- numeri ---
		case KC::KC_0:         return SDL_SCANCODE_0;
		case KC::KC_1:         return SDL_SCANCODE_1;
		case KC::KC_2:         return SDL_SCANCODE_2;
		case KC::KC_3:         return SDL_SCANCODE_3;
		case KC::KC_4:         return SDL_SCANCODE_4;
		case KC::KC_5:         return SDL_SCANCODE_5;
		case KC::KC_6:         return SDL_SCANCODE_6;
		case KC::KC_7:         return SDL_SCANCODE_7;
		case KC::KC_8:         return SDL_SCANCODE_8;
		case KC::KC_9:         return SDL_SCANCODE_9;

			// --- lettere ---
		case KC::KC_A:         return SDL_SCANCODE_A;
		case KC::KC_B:         return SDL_SCANCODE_B;
		case KC::KC_C:         return SDL_SCANCODE_C;
		case KC::KC_D:         return SDL_SCANCODE_D;
		case KC::KC_E:         return SDL_SCANCODE_E;
		case KC::KC_F:         return SDL_SCANCODE_F;
		case KC::KC_G:         return SDL_SCANCODE_G;
		case KC::KC_H:         return SDL_SCANCODE_H;
		case KC::KC_I:         return SDL_SCANCODE_I;
		case KC::KC_J:         return SDL_SCANCODE_J;
		case KC::KC_K:         return SDL_SCANCODE_K;
		case KC::KC_L:         return SDL_SCANCODE_L;
		case KC::KC_M:         return SDL_SCANCODE_M;
		case KC::KC_N:         return SDL_SCANCODE_N;
		case KC::KC_O:         return SDL_SCANCODE_O;
		case KC::KC_P:         return SDL_SCANCODE_P;
		case KC::KC_Q:         return SDL_SCANCODE_Q;
		case KC::KC_R:         return SDL_SCANCODE_R;
		case KC::KC_S:         return SDL_SCANCODE_S;
		case KC::KC_T:         return SDL_SCANCODE_T;
		case KC::KC_U:         return SDL_SCANCODE_U;
		case KC::KC_V:         return SDL_SCANCODE_V;
		case KC::KC_W:         return SDL_SCANCODE_W;
		case KC::KC_X:         return SDL_SCANCODE_X;
		case KC::KC_Y:         return SDL_SCANCODE_Y;
		case KC::KC_Z:         return SDL_SCANCODE_Z;

			// --- simboli / tasti vari ---
		case KC::KC_MINUS:     return SDL_SCANCODE_MINUS;
		case KC::KC_EQUALS:    return SDL_SCANCODE_EQUALS;
		case KC::KC_LBRACKET:  return SDL_SCANCODE_LEFTBRACKET;
		case KC::KC_RBRACKET:  return SDL_SCANCODE_RIGHTBRACKET;
		case KC::KC_SEMICOLON: return SDL_SCANCODE_SEMICOLON;
		case KC::KC_APOSTROPHE:return SDL_SCANCODE_APOSTROPHE;
		case KC::KC_GRAVE:     return SDL_SCANCODE_GRAVE;
		case KC::KC_BACKSLASH: return SDL_SCANCODE_BACKSLASH;
		case KC::KC_COMMA:     return SDL_SCANCODE_COMMA;
		case KC::KC_PERIOD:    return SDL_SCANCODE_PERIOD;
		case KC::KC_SLASH:     return SDL_SCANCODE_SLASH;
		case KC::KC_OEM_102:   return SDL_SCANCODE_NONUSBACKSLASH;

			// --- controllo / modificatori ---
		case KC::KC_ESCAPE:    return SDL_SCANCODE_ESCAPE;
		case KC::KC_TAB:       return SDL_SCANCODE_TAB;
		case KC::KC_BACK:      return SDL_SCANCODE_BACKSPACE;
		case KC::KC_RETURN:    return SDL_SCANCODE_RETURN;

		case KC::KC_LSHIFT:    return SDL_SCANCODE_LSHIFT;
		case KC::KC_RSHIFT:    return SDL_SCANCODE_RSHIFT;
		case KC::KC_LCONTROL:  return SDL_SCANCODE_LCTRL;
		case KC::KC_RCONTROL:  return SDL_SCANCODE_RCTRL;
		case KC::KC_LMENU:     return SDL_SCANCODE_LALT;
		case KC::KC_RMENU:     return SDL_SCANCODE_RALT;

		case KC::KC_SPACE:     return SDL_SCANCODE_SPACE;
		case KC::KC_CAPITAL:   return SDL_SCANCODE_CAPSLOCK;

			// --- F-keys ---
		case KC::KC_F1:        return SDL_SCANCODE_F1;
		case KC::KC_F2:        return SDL_SCANCODE_F2;
		case KC::KC_F3:        return SDL_SCANCODE_F3;
		case KC::KC_F4:        return SDL_SCANCODE_F4;
		case KC::KC_F5:        return SDL_SCANCODE_F5;
		case KC::KC_F6:        return SDL_SCANCODE_F6;
		case KC::KC_F7:        return SDL_SCANCODE_F7;
		case KC::KC_F8:        return SDL_SCANCODE_F8;
		case KC::KC_F9:        return SDL_SCANCODE_F9;
		case KC::KC_F10:       return SDL_SCANCODE_F10;
		case KC::KC_F11:       return SDL_SCANCODE_F11;
		case KC::KC_F12:       return SDL_SCANCODE_F12;

			// --- navigazione ---
		case KC::KC_HOME:      return SDL_SCANCODE_HOME;
		case KC::KC_END:       return SDL_SCANCODE_END;
		case KC::KC_PGUP:      return SDL_SCANCODE_PAGEUP;
		case KC::KC_PGDOWN:    return SDL_SCANCODE_PAGEDOWN;
		case KC::KC_INSERT:    return SDL_SCANCODE_INSERT;
		case KC::KC_DELETE:    return SDL_SCANCODE_DELETE;

		case KC::KC_LEFT:      return SDL_SCANCODE_LEFT;
		case KC::KC_RIGHT:     return SDL_SCANCODE_RIGHT;
		case KC::KC_UP:        return SDL_SCANCODE_UP;
		case KC::KC_DOWN:      return SDL_SCANCODE_DOWN;

			// --- tastierino numerico ---
		case KC::KC_NUMLOCK:   return SDL_SCANCODE_NUMLOCKCLEAR;
		case KC::KC_SCROLL:    return SDL_SCANCODE_SCROLLLOCK;

		case KC::KC_NUMPAD0:   return SDL_SCANCODE_KP_0;
		case KC::KC_NUMPAD1:   return SDL_SCANCODE_KP_1;
		case KC::KC_NUMPAD2:   return SDL_SCANCODE_KP_2;
		case KC::KC_NUMPAD3:   return SDL_SCANCODE_KP_3;
		case KC::KC_NUMPAD4:   return SDL_SCANCODE_KP_4;
		case KC::KC_NUMPAD5:   return SDL_SCANCODE_KP_5;
		case KC::KC_NUMPAD6:   return SDL_SCANCODE_KP_6;
		case KC::KC_NUMPAD7:   return SDL_SCANCODE_KP_7;
		case KC::KC_NUMPAD8:   return SDL_SCANCODE_KP_8;
		case KC::KC_NUMPAD9:   return SDL_SCANCODE_KP_9;

		case KC::KC_ADD:       return SDL_SCANCODE_KP_PLUS;
		case KC::KC_SUBTRACT:  return SDL_SCANCODE_KP_MINUS;
		case KC::KC_MULTIPLY:  return SDL_SCANCODE_KP_MULTIPLY;
		case KC::KC_DIVIDE:    return SDL_SCANCODE_KP_DIVIDE;
		case KC::KC_DECIMAL:   return SDL_SCANCODE_KP_PERIOD;
		case KC::KC_NUMPADENTER:return SDL_SCANCODE_KP_ENTER;

		default:
			return KEY_UNASSIGNED;
		}
	}
}
