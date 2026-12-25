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

#include <gtest/gtest.h>

#include "Lib/BaseType.h"
#include "GameClient/WasdKeys.h"

TEST(WasdKeysTest, MapsKeysToDirections)
{
	EXPECT_EQ(WasdKeys::getDirection(KEY_W), WasdKeys::DIRECTION_UP);
	EXPECT_EQ(WasdKeys::getDirection(KEY_A), WasdKeys::DIRECTION_LEFT);
	EXPECT_EQ(WasdKeys::getDirection(KEY_S), WasdKeys::DIRECTION_DOWN);
	EXPECT_EQ(WasdKeys::getDirection(KEY_D), WasdKeys::DIRECTION_RIGHT);
	EXPECT_EQ(WasdKeys::getDirection(KEY_Q), WasdKeys::DIRECTION_NONE);
}

TEST(WasdKeysTest, ScrollsWithoutModifiers)
{
	WasdKeys keys;
	EXPECT_EQ(keys.onKey(KEY_W, KEY_STATE_DOWN, TRUE), WasdKeys::USAGE_SCROLL);
	EXPECT_EQ(keys.onKey(KEY_W, KEY_STATE_UP, TRUE), WasdKeys::USAGE_SCROLL);
	EXPECT_EQ(keys.onKey(KEY_A, KEY_STATE_DOWN | KEY_STATE_CAPSLOCK, TRUE), WasdKeys::USAGE_SCROLL);
	EXPECT_EQ(keys.onKey(KEY_Q, KEY_STATE_DOWN, TRUE), WasdKeys::USAGE_REGULAR);
}

TEST(WasdKeysTest, UsesShiftForShortcuts)
{
	WasdKeys keys;
	EXPECT_EQ(keys.onKey(KEY_S, KEY_STATE_DOWN | KEY_STATE_LSHIFT, TRUE), WasdKeys::USAGE_SHORTCUT);
	EXPECT_EQ(keys.onKey(KEY_S, KEY_STATE_UP | KEY_STATE_LSHIFT, TRUE), WasdKeys::USAGE_SHORTCUT);
	EXPECT_EQ(keys.onKey(KEY_D, KEY_STATE_DOWN | KEY_STATE_RSHIFT, TRUE), WasdKeys::USAGE_SHORTCUT);
}

TEST(WasdKeysTest, LeavesOtherModifiersAlone)
{
	WasdKeys keys;
	EXPECT_EQ(keys.onKey(KEY_A, KEY_STATE_DOWN | KEY_STATE_LCONTROL, TRUE), WasdKeys::USAGE_REGULAR);
	EXPECT_EQ(keys.onKey(KEY_A, KEY_STATE_DOWN | KEY_STATE_LALT, TRUE), WasdKeys::USAGE_REGULAR);
	EXPECT_EQ(keys.onKey(KEY_A, KEY_STATE_DOWN | KEY_STATE_LSHIFT | KEY_STATE_LCONTROL, TRUE), WasdKeys::USAGE_REGULAR);
}

TEST(WasdKeysTest, KeepsUsageWhenModifiersChangeWhileHeld)
{
	WasdKeys keys;
	keys.onKey(KEY_W, KEY_STATE_DOWN, TRUE);
	EXPECT_EQ(keys.onKey(KEY_W, KEY_STATE_DOWN | KEY_STATE_AUTOREPEAT | KEY_STATE_LSHIFT, TRUE), WasdKeys::USAGE_SCROLL);
	EXPECT_EQ(keys.onKey(KEY_W, KEY_STATE_UP | KEY_STATE_LCONTROL, TRUE), WasdKeys::USAGE_SCROLL);

	keys.onKey(KEY_A, KEY_STATE_DOWN | KEY_STATE_LSHIFT, TRUE);
	EXPECT_EQ(keys.onKey(KEY_A, KEY_STATE_DOWN | KEY_STATE_AUTOREPEAT, TRUE), WasdKeys::USAGE_SHORTCUT);
	EXPECT_EQ(keys.onKey(KEY_A, KEY_STATE_UP, TRUE), WasdKeys::USAGE_SHORTCUT);
}

TEST(WasdKeysTest, DoesNothingWhenDisabled)
{
	WasdKeys keys;
	EXPECT_EQ(keys.onKey(KEY_W, KEY_STATE_DOWN, FALSE), WasdKeys::USAGE_REGULAR);
	EXPECT_EQ(keys.onKey(KEY_W, KEY_STATE_UP, TRUE), WasdKeys::USAGE_REGULAR);
	EXPECT_EQ(keys.onKey(KEY_S, KEY_STATE_DOWN | KEY_STATE_LSHIFT, FALSE), WasdKeys::USAGE_REGULAR);
}
