/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2026 TheSuperHackers
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

#include "GameClient/KeyDefs.h"

//-----------------------------------------------------------------------------
// TheSuperHackers @feature Scrolls the camera with the WASD keys.
// These keys are also used by commands and command button hotkeys, therefore
//
//  W, A, S, D on their own scroll the camera
//  SHIFT + W, A, S, D trigger what the key triggers on its own without this feature
//  all other modifier combinations are left alone
//
// The meaning of a key is decided when it is pressed and is kept until it is pressed anew, so that it
// does not matter in which order the key and its modifier are released.
//
// The translators process all messages of a frame one translator after another. Therefore each
// translator needs its own instance of this class.
//-----------------------------------------------------------------------------
class WasdKeys
{
public:
	enum Direction CPP_11(: Int)
	{
		DIRECTION_NONE = -1,
		DIRECTION_UP = 0,
		DIRECTION_DOWN,
		DIRECTION_LEFT,
		DIRECTION_RIGHT,
		DIRECTION_COUNT
	};

	enum Usage CPP_11(: Int)
	{
		USAGE_REGULAR = 0, ///< Key is not affected by this feature
		USAGE_SCROLL, ///< Key scrolls the camera and must not trigger anything else
		USAGE_SHORTCUT, ///< Key was pressed with SHIFT and triggers what it does without SHIFT
	};

	WasdKeys()
	{
		for (Int i = 0; i < DIRECTION_COUNT; ++i)
			m_usage[i] = USAGE_REGULAR;
	}

	static Direction getDirection(Int key)
	{
		switch (key)
		{
			case KEY_W: return DIRECTION_UP;
			case KEY_S: return DIRECTION_DOWN;
			case KEY_A: return DIRECTION_LEFT;
			case KEY_D: return DIRECTION_RIGHT;
		}
		return DIRECTION_NONE;
	}

	/// Must be called for all raw key messages. Enabled must be false when the keys can not scroll, for example in the menus.
	Usage onKey(Int key, Int keyState, Bool enabled)
	{
		const Direction direction = getDirection(key);
		if (direction == DIRECTION_NONE)
			return USAGE_REGULAR;

		const Bool isNewPress = (keyState & KEY_STATE_DOWN) != 0 && (keyState & KEY_STATE_AUTOREPEAT) == 0;
		if (isNewPress)
			m_usage[direction] = enabled ? getUsageForModifiers(keyState) : USAGE_REGULAR;

		return m_usage[direction];
	}

private:
	static Usage getUsageForModifiers(Int keyState)
	{
		if ((keyState & KEY_STATE_MODIFIERS) == 0)
			return USAGE_SCROLL;

		if ((keyState & (KEY_STATE_CONTROL | KEY_STATE_ALT)) == 0)
			return USAGE_SHORTCUT;

		return USAGE_REGULAR;
	}

	Usage m_usage[DIRECTION_COUNT];
};
