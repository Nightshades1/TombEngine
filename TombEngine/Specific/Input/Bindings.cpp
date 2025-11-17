#include "framework.h"
#include "Specific/Input/Bindings.h"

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
}
