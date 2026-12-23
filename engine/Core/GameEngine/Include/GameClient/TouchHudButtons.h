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

// GeneralsX @feature OHOS port 23/12/2026 Touch controls around the control bar:
//  - 0-9 army-group buttons in a row at the bar's top edge;
//  - the X scatter button and the waypoint button stacked at the screen's left edge,
//    above the bar (owner feedback 23/12/2026: the right-hand stack covered the right
//    panel, so it moved to the left; group discs get a 0.4 cm gap, the stack sits 1 cm
//    from the screen side and 2 cm above the bar).
// The drawing pass (W3DInGameUI) and the SDL touch pass (SDL3GameEngine) both ask this
// header for the same logical-pixel geometry and active state, so the drawn circle and
// the tappable circle cannot drift apart. The buttons are drawn over the bar, after the
// window manager repaint, and are hit-tested before the normal UI/battlefield path.

#if defined(__OHOS__)

#include "Common/NameKeyGenerator.h"
#include "Common/Player.h"
#include "Common/PlayerList.h"
#include "GameClient/Display.h"
#include "GameClient/GameWindow.h"
#include "GameClient/GameWindowManager.h"
#include "GameClient/InGameUI.h"
#include "GameClient/Shell.h"
#include "GameClient/TouchHudLayout.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/Squad.h"
#include <cmath>
#include <cfloat>

enum GXHudTouchButtonIndex
{
	GX_HUD_TOUCH_GROUP_FIRST = 0,
	GX_HUD_TOUCH_GROUP_LAST = 9,
	GX_HUD_TOUCH_SCATTER = 10,
	GX_HUD_TOUCH_WAYPOINT = 11,
	GX_HUD_TOUCH_BUTTON_COUNT = 12
};

struct GXHudTouchGeometry
{
	float groupCx[10];
	float groupCy[10];
	float groupRadius;
	float groupHitRadius;
	float scatterCx, scatterCy, scatterRadius, scatterHitRadius;
	float waypointCx, waypointCy, waypointRadius, waypointHitRadius;
	float cmPx;
	float cmGapPx;
	Bool valid;
};

inline GameWindow *gxHudTouchBarWindow()
{
	if( TheWindowManager == nullptr || TheNameKeyGenerator == nullptr )
		return nullptr;
	static NameKeyType s_barId = NAMEKEY_INVALID;
	if( s_barId == NAMEKEY_INVALID )
		s_barId = TheNameKeyGenerator->nameToKey( "ControlBar.wnd:ControlBarParent" );
	return TheWindowManager->winGetWindowFromId( nullptr, s_barId );
}

inline Bool gxHudTouchBarRect( Int &x, Int &y, Int &w, Int &h )
{
	GameWindow *bar = gxHudTouchBarWindow();
	if( bar == nullptr || bar->winIsHidden() )
		return FALSE;
	bar->winGetScreenPosition( &x, &y );
	bar->winGetSize( &w, &h );
	return w > 0 && h > 0;
}

inline Bool gxHudTouchButtonsActive()
{
	if( TheDisplay == nullptr || TheWindowManager == nullptr || TheInGameUI == nullptr ||
			TheGameLogic == nullptr || TheNameKeyGenerator == nullptr )
		return FALSE;
	if( TheShell != nullptr && TheShell->isShellActive() )
		return FALSE;
	if( !TheGameLogic->isInInteractiveGame() || TheGameLogic->getFrame() <= 0 )
		return FALSE;
	if( TheGameLogic->isGamePaused() )
		return FALSE;
	if( !TheInGameUI->getInputEnabled() || TheInGameUI->isQuitMenuVisible() )
		return FALSE;
	// A dialog, message box or the in-game options menu owns the screen above us.
	if( TheWindowManager->winHasModal() )
		return FALSE;
	Int x, y, w, h;
	return gxHudTouchBarRect( x, y, w, h );
}

inline GXHudTouchGeometry gxHudTouchGeometry( float screenW, float screenH,
	float barX, float barY, float barW, float barH )
{
	GXHudTouchGeometry g = {};
	if( screenW <= 0.0f || screenH <= 0.0f || barW <= 0.0f || barH <= 0.0f )
		return g;

	// The row is a row of small discs; X is deliberately slightly larger. These are
	// relative to the picture height, so they keep their size on the tablet's panel.
	g.groupRadius = screenH * 0.019f;
	if( g.groupRadius < 22.0f )
		g.groupRadius = 22.0f;
	if( g.groupRadius > 60.0f )
		g.groupRadius = 60.0f;
	// The owner asked for physical gaps. The tablet's 1600-pixel panel is about 16.7 cm
	// tall, so 1 cm is ~6% of the picture height; the other quantities follow from that.
	g.cmPx = screenH * 0.060f;
	const float groupGap = g.cmPx * 0.40f;
	const float rowWidth = 10.0f * ( 2.0f * g.groupRadius ) + 9.0f * groupGap;
	const float rowCenterX = barX + barW * 0.5f;
	float baseGroupCy = barY - g.groupRadius - screenH * 0.008f;
	if( baseGroupCy < g.groupRadius + 4.0f )
		baseGroupCy = g.groupRadius + 4.0f;
	for( Int i = 0; i < 10; ++i )
	{
		g.groupCx[i] = rowCenterX - rowWidth * 0.5f + g.groupRadius +
			i * ( 2.0f * g.groupRadius + groupGap ) +
			GXHudLayout::offsetX( i ) * screenH;
		g.groupCy[i] = baseGroupCy + GXHudLayout::offsetY( i ) * screenH;
	}
	g.groupHitRadius = g.groupRadius * 1.45f;

	g.cmGapPx = g.cmPx * 0.50f;
	g.scatterRadius = g.groupRadius * 1.18f;
	g.waypointRadius = g.scatterRadius;
	const float sideMargin = g.cmPx * 1.0f;
	const float barGap = g.cmPx * 2.0f;
	g.scatterCx = sideMargin + g.scatterRadius;
	g.scatterCy = barY - barGap - g.scatterRadius;
	g.waypointCx = g.scatterCx;
	g.waypointCy = g.scatterCy - ( 2.0f * g.scatterRadius + g.cmGapPx );
	g.scatterCx += GXHudLayout::offsetX( GX_HUD_TOUCH_SCATTER ) * screenH;
	g.scatterCy += GXHudLayout::offsetY( GX_HUD_TOUCH_SCATTER ) * screenH;
	g.waypointCx += GXHudLayout::offsetX( GX_HUD_TOUCH_WAYPOINT ) * screenH;
	g.waypointCy += GXHudLayout::offsetY( GX_HUD_TOUCH_WAYPOINT ) * screenH;
	g.scatterHitRadius = g.scatterRadius * 1.35f;
	g.waypointHitRadius = g.waypointRadius * 1.35f;
	g.valid = TRUE;
	return g;
}

inline Int gxHudTouchHitTest( const GXHudTouchGeometry &g, float x, float y )
{
	if( !g.valid )
		return -1;
	Int best = -1;
	float bestD2 = FLT_MAX;
	for( Int i = 0; i < 10; ++i )
	{
		const float dx = x - g.groupCx[i];
		const float dy = y - g.groupCy[i];
		const float d2 = dx * dx + dy * dy;
		if( d2 <= g.groupHitRadius * g.groupHitRadius && d2 < bestD2 )
		{
			bestD2 = d2;
			best = i;
		}
	}
	const float sdx = x - g.scatterCx;
	const float sdy = y - g.scatterCy;
	const float sd2 = sdx * sdx + sdy * sdy;
	if( sd2 <= g.scatterHitRadius * g.scatterHitRadius && sd2 < bestD2 )
	{
		bestD2 = sd2;
		best = GX_HUD_TOUCH_SCATTER;
	}
	const float wdx = x - g.waypointCx;
	const float wdy = y - g.waypointCy;
	const float wd2 = wdx * wdx + wdy * wdy;
	if( wd2 <= g.waypointHitRadius * g.waypointHitRadius && wd2 < bestD2 )
	{
		bestD2 = wd2;
		best = GX_HUD_TOUCH_WAYPOINT;
	}
	// The group discs now have a visible gap. A tap between two discs would otherwise fall
	// through to the battlefield and become an order, so the stock row is one control:
	// anything in the row's vertical band between the first and last cell goes to the
	// nearest disc. The row's cells extend half a centre spacing past the first and last
	// centres, matching the midpoint rule used between the discs. Once the owner drags any
	// disc out of the evenly spaced row, there is no longer a meaningful row to fill: only
	// the discs themselves take a tap, so the gaps around a custom layout stay battlefield.
	Bool rowRegular = TRUE;
	const float spacing = g.groupCx[1] - g.groupCx[0];
	if( spacing <= 0.0f )
		rowRegular = FALSE;
	for( Int i = 0; rowRegular && i < 10; ++i )
	{
		if( fabsf( g.groupCy[i] - g.groupCy[0] ) > 0.5f ||
			fabsf( g.groupCx[i] - g.groupCx[0] - spacing * (float)i ) > 0.5f )
			rowRegular = FALSE;
	}
	if( rowRegular && best < 0 &&
		y >= g.groupCy[0] - g.groupHitRadius && y <= g.groupCy[0] + g.groupHitRadius )
	{
		const float left = g.groupCx[0] - spacing * 0.5f;
		const float right = g.groupCx[9] + spacing * 0.5f;
		if( x >= left && x <= right )
		{
			float nearest = FLT_MAX;
			for( Int i = 0; i < 10; ++i )
			{
				const float dx = x - g.groupCx[i];
				const float d2 = dx * dx;
				if( d2 < nearest )
				{
					nearest = d2;
					bestD2 = d2;
					best = i;
				}
			}
		}
	}
	return best;
}

inline void gxHudTouchButtonGeometry( const GXHudTouchGeometry &g, Int button,
	float &cx, float &cy, float &radius )
{
	cx = 0.0f;
	cy = 0.0f;
	radius = 0.0f;
	if( !g.valid )
		return;
	if( button >= GX_HUD_TOUCH_GROUP_FIRST && button <= GX_HUD_TOUCH_GROUP_LAST )
	{
		cx = g.groupCx[button];
		cy = g.groupCy[button];
		radius = g.groupRadius;
	}
	else if( button == GX_HUD_TOUCH_SCATTER )
	{
		cx = g.scatterCx;
		cy = g.scatterCy;
		radius = g.scatterRadius;
	}
	else if( button == GX_HUD_TOUCH_WAYPOINT )
	{
		cx = g.waypointCx;
		cy = g.waypointCy;
		radius = g.waypointRadius;
	}
}

inline Bool gxHudTouchGroupEmpty( Int group )
{
	if( ThePlayerList == nullptr )
		return TRUE;
	Player *player = ThePlayerList->getLocalPlayer();
	if( player == nullptr )
		return TRUE;
	Squad *squad = player->getHotkeySquad( group );
	return squad == nullptr || squad->getLiveObjects().empty();
}

// Implemented in SDL3GameEngine.cpp: the button currently held by a finger (-1 if none),
// read by the drawing pass so the circle can show a pressed state.
Int gxTouchHudButtonsGetPressed();

#endif
