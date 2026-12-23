/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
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

// GeneralsX @feature OHOS port 22/12/2026 Floating "cancel building placement"
// button. The drawing code lives in W3DInGameUI's 2D overlay and the hit test
// in SDL3GameEngine; both use this same logical-pixel geometry, so the visible
// circle and the tappable circle can never drift apart.
struct GXPlacementCancelButton
{
	float cx;
	float cy;
	float radius;
	float hitRadius;
};

inline GXPlacementCancelButton gxPlacementCancelButtonGeometry( float screenW, float screenH )
{
	GXPlacementCancelButton b;
	b.radius = screenH * 0.034f;
	if( b.radius < 26.0f )
		b.radius = 26.0f;
	if( b.radius > 80.0f )
		b.radius = 80.0f;
	// Right side, just above the command bar: reachable with the right thumb
	// while leaving the bottom of the battlefield and the minimap untouched.
	// GeneralsX @tweak OHOS port 22/12/2026 Moved left from 0.11H because it
	// overlapped the Generals powers shortcut bar along the right edge.
	b.cx = screenW - screenH * 0.18f;
	b.cy = screenH * 0.58f;
	if( b.cx < b.radius * 1.5f )
		b.cx = screenW * 0.88f;
	b.hitRadius = b.radius * 1.45f;
	return b;
}
