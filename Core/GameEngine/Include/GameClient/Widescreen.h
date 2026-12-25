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

// TheSuperHackers @feature Math to present the camera and UI, which were designed for 4:3, on wide displays.

#pragma once

#include "Common/GameDefines.h"
#include "Lib/BaseType.h"

#include <math.h>

namespace widescreen
{

const Real BaseAspect = (Real)DEFAULT_DISPLAY_WIDTH / (Real)DEFAULT_DISPLAY_HEIGHT;

// Displays wider than 21:9 crop the view vertically again, because the edges distort too much beyond that.
const Real MaxViewAspect = 2.4f;

// Returns how much wider than 4:3 the world is shown. Is 1 on 4:3 and narrower displays.
inline Real getViewWidthScale(Real displayWidth, Real displayHeight)
{
	if (displayWidth <= 0.0f || displayHeight <= 0.0f)
		return 1.0f;

	Real aspect = displayWidth / displayHeight;
	if (aspect > MaxViewAspect)
		aspect = MaxViewAspect;

	return aspect > BaseAspect ? aspect / BaseAspect : 1.0f;
}

// Widens a horizontal field of view that was designed for 4:3, such that the vertical field of view is preserved.
inline Real widenFieldOfView(Real horizontalAngle, Real viewWidthScale)
{
	if (viewWidthScale == 1.0f)
		return horizontalAngle;

	return 2.0f * (Real)atan(tan(horizontalAngle * 0.5f) * viewWidthScale);
}

// Maps UI creation coordinates to display coordinates.
struct UITransform
{
	Real scaleX;
	Real scaleY;
	Real offsetX;
};

// The original behaviour stretches the UI over the whole display. With keepAspect the UI is instead
// scaled by the display height and centered horizontally if the display is wider than the UI was created for.
inline UITransform getUITransform(Real displayWidth, Real displayHeight, Real creationWidth, Real creationHeight, Bool keepAspect)
{
	UITransform transform;
	transform.scaleX = displayWidth / creationWidth;
	transform.scaleY = displayHeight / creationHeight;
	transform.offsetX = 0.0f;

	if (keepAspect && transform.scaleX > transform.scaleY)
	{
		transform.scaleX = transform.scaleY;
		transform.offsetX = (Real)floor((displayWidth - creationWidth * transform.scaleX) * 0.5f);
	}

	return transform;
}

} // namespace widescreen
