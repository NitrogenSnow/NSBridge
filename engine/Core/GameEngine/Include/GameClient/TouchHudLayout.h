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

// GeneralsX @feature OHOS port 23/12/2026 Free placement of the 12 custom HUD touch
// buttons (army groups 0-9, X scatter, waypoint). The offsets are fractions of the
// picture height, so a layout dragged on one resolution keeps its proportions on
// another. They are saved in Options.ini as 12 pairs of thousandths of the picture
// height; SDL3Main reads that value on the next launch and exports it as
// GX_HUD_LAYOUT before the HUD first draws. This header deliberately has no engine
// includes: OptionsMenu, the HUD renderer and SDL3GameEngine all share this state.

#if defined(__OHOS__)

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>

namespace GXHudLayout
{
	enum { ButtonCount = 12, OffsetScale = 1000 };

	struct State
	{
		bool loaded = false;
		bool editMode = false;
		// Offsets from the stock layout, in multiples of the picture height.
		float x[ButtonCount] = {};
		float y[ButtonCount] = {};
	};

	inline State &state()
	{
		static State s;
		return s;
	}

	inline float clampOffset( float value )
	{
		if( value < -2.0f )
			return -2.0f;
		if( value > 2.0f )
			return 2.0f;
		return value;
	}

	inline void ensureLoaded()
	{
		State &s = state();
		if( s.loaded )
			return;
		s.loaded = true;
		const char *value = getenv( "GX_HUD_LAYOUT" );
		if( value == nullptr || *value == '\0' )
			return;
		const char *cursor = value;
		int count = 0;
		for( int i = 0; i < ButtonCount; ++i )
		{
			char *end = nullptr;
			const long ox = strtol( cursor, &end, 10 );
			if( end == cursor )
				break;
			cursor = end;
			const long oy = strtol( cursor, &end, 10 );
			if( end == cursor )
				break;
			cursor = end;
			s.x[i] = clampOffset( (float)ox / (float)OffsetScale );
			s.y[i] = clampOffset( (float)oy / (float)OffsetScale );
			++count;
		}
		fprintf( stderr, "[GX-HUD] loaded button layout offsets for %d/%d buttons\n",
			count, (int)ButtonCount );
	}

	inline bool editMode()
	{
		ensureLoaded();
		return state().editMode;
	}

	inline void setEditMode( bool enabled )
	{
		ensureLoaded();
		state().editMode = enabled;
	}

	inline float offsetX( int button )
	{
		ensureLoaded();
		if( button < 0 || button >= (int)ButtonCount )
			return 0.0f;
		return state().x[button];
	}

	inline float offsetY( int button )
	{
		ensureLoaded();
		if( button < 0 || button >= (int)ButtonCount )
			return 0.0f;
		return state().y[button];
	}

	inline void setOffset( int button, float x, float y )
	{
		ensureLoaded();
		if( button < 0 || button >= (int)ButtonCount )
			return;
		state().x[button] = clampOffset( x );
		state().y[button] = clampOffset( y );
	}

	inline void resetOffsets()
	{
		ensureLoaded();
		State &s = state();
		for( int i = 0; i < ButtonCount; ++i )
		{
			s.x[i] = 0.0f;
			s.y[i] = 0.0f;
		}
	}

	inline void serialize( char *buffer, size_t size )
	{
		if( buffer == nullptr || size == 0 )
			return;
		ensureLoaded();
		const State &s = state();
		size_t used = 0;
		buffer[0] = '\0';
		for( int i = 0; i < ButtonCount; ++i )
		{
			const int ox = (int)lroundf( s.x[i] * (float)OffsetScale );
			const int oy = (int)lroundf( s.y[i] * (float)OffsetScale );
			const int written = snprintf( buffer + used, size - used, "%s%d %d",
				i == 0 ? "" : " ", ox, oy );
			if( written < 0 || (size_t)written >= size - used )
			{
				buffer[size - 1] = '\0';
				break;
			}
			used += (size_t)written;
		}
	}
}

// Implemented in SDL3GameEngine.cpp: writes the current offsets to Options.ini.
void gxHudLayoutSave();

#endif
