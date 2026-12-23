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

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: W3DInGameUI.cpp //////////////////////////////////////////////////////////////////////////
// Author: Colin Day, April 2001
// Desct:	 In game user interface implementation for W3D
///////////////////////////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <cmath>
#include <cstdio>

#include "Common/GlobalData.h"
#include "Common/ThingTemplate.h"
#include "Common/ThingFactory.h"
#include "GameLogic/TerrainLogic.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/Object.h"
#include "GameClient/Drawable.h"
#include "GameClient/GadgetListBox.h"
#include "GameClient/GameClient.h"
#include "GameClient/GameWindowManager.h"
#include "GameClient/GadgetSlider.h"
#include "GameClient/ControlBar.h"
#include "W3DDevice/GameClient/W3DAssetManager.h"
#include "W3DDevice/GameClient/W3DGUICallbacks.h"
#include "W3DDevice/GameClient/W3DInGameUI.h"
#include "W3DDevice/GameClient/W3DDisplay.h"
#include "W3DDevice/GameClient/W3DScene.h"
#include "W3DDevice/Common/W3DConvert.h"
#include "GameClient/TouchPlacementCancel.h"
#include "GameClient/TouchHudButtons.h"
#include "WW3D2/ww3d.h"
#include "WW3D2/hanim.h"

#include "Common/UnitTimings.h" //Contains the DO_UNIT_TIMINGS define jba.



#ifdef RTS_DEBUG
#include "W3DDevice/GameClient/HeightMap.h"
#include "WW3D2/dx8indexbuffer.h"
#include "WW3D2/dx8vertexbuffer.h"
#include "WW3D2/vertmaterial.h"
class DebugHintObject : public RenderObjClass
{

public:

	DebugHintObject();
	DebugHintObject(const DebugHintObject & src);
	DebugHintObject & operator = (const DebugHintObject &);
	~DebugHintObject();

	virtual RenderObjClass *	Clone() const;
	virtual int						Class_ID() const;
	virtual void					Render(RenderInfoClass & rinfo);
	virtual Bool					Cast_Ray(RayCollisionTestClass & raytest);

	virtual void					Get_Obj_Space_Bounding_Sphere(SphereClass & sphere) const;
  virtual void					Get_Obj_Space_Bounding_Box(AABoxClass & aabox) const;

	int updateBlock();
	void freeMapResources();
	void setLocAndColorAndSize(const Coord3D *loc, Int argb, Int size);

protected:

	Coord3D m_myLoc;
	Int m_myColor;	// argb
	Int m_mySize;

	DX8IndexBufferClass				*m_indexBuffer;
	ShaderClass								m_shaderClass; //shader or rendering state for heightmap
	VertexMaterialClass	  	  *m_vertexMaterialClass;
	DX8VertexBufferClass			*m_vertexBufferTile;	//First vertex buffer.

	void initData();
};

// Texturing, no zbuffer, disabled zbuffer write, primary gradient, alpha blending
#define SC_ALPHA ( SHADE_CNST(ShaderClass::PASS_ALWAYS, ShaderClass::DEPTH_WRITE_DISABLE, ShaderClass::COLOR_WRITE_ENABLE, ShaderClass::SRCBLEND_SRC_ALPHA, \
	ShaderClass::DSTBLEND_ONE_MINUS_SRC_ALPHA, ShaderClass::FOG_DISABLE, ShaderClass::GRADIENT_MODULATE, ShaderClass::SECONDARY_GRADIENT_DISABLE, ShaderClass::TEXTURING_ENABLE, \
	ShaderClass::ALPHATEST_DISABLE, ShaderClass::CULL_MODE_ENABLE, \
	ShaderClass::DETAILCOLOR_DISABLE, ShaderClass::DETAILALPHA_DISABLE) )


DebugHintObject::~DebugHintObject()
{
	freeMapResources();
}

DebugHintObject::DebugHintObject() :
	m_indexBuffer(nullptr),
	m_vertexMaterialClass(nullptr),
	m_vertexBufferTile(nullptr),
	m_myColor(0),
	m_mySize(0)
{
	initData();
}

Bool DebugHintObject::Cast_Ray(RayCollisionTestClass & raytest)
{
	return false;
}

DebugHintObject::DebugHintObject(const DebugHintObject & src)
{
	*this = src;
}

DebugHintObject & DebugHintObject::operator = (const DebugHintObject & that)
{
	DEBUG_CRASH(("oops"));
	return *this;
}

void DebugHintObject::Get_Obj_Space_Bounding_Sphere(SphereClass & sphere) const
{
	Vector3	ObjSpaceCenter((float)1000*0.5f,(float)1000*0.5f,(float)0);
	float length = ObjSpaceCenter.Length();
	sphere.Init(ObjSpaceCenter, length);
}

void DebugHintObject::Get_Obj_Space_Bounding_Box(AABoxClass & box) const
{
	Vector3	minPt(0,0,0);
	Vector3	maxPt((float)1000,(float)1000,(float)1000);
	box.Init(minPt,maxPt);
}

Int DebugHintObject::Class_ID() const
{
	return RenderObjClass::CLASSID_UNKNOWN;
}

RenderObjClass * DebugHintObject::Clone() const
{
	DEBUG_CRASH(("oops"));
	return NEW DebugHintObject(*this);
}


void DebugHintObject::freeMapResources()
{
	REF_PTR_RELEASE(m_indexBuffer);
	REF_PTR_RELEASE(m_vertexBufferTile);
	REF_PTR_RELEASE(m_vertexMaterialClass);
}

//Allocate a heightmap of x by y vertices.
//data must be an array matching this size.
void DebugHintObject::initData()
{
	freeMapResources();	//free old data and ib/vb

	m_indexBuffer = NEW_REF(DX8IndexBufferClass,(3));

	// Fill up the IB
	{
		DX8IndexBufferClass::WriteLockClass lockIdxBuffer(m_indexBuffer);
		UnsignedShort *ib=lockIdxBuffer.Get_Index_Array();
		ib[0]=0;
		ib[1]=1;
		ib[2]=2;
	}

	m_vertexBufferTile = NEW_REF(DX8VertexBufferClass,(DX8_FVF_XYZDUV1,3,DX8VertexBufferClass::USAGE_DEFAULT));

	//go with a preset material for now.
	m_vertexMaterialClass = VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_DIFFUSE);

	//use a multi-texture shader: (text1*diffuse)*text2.
	m_shaderClass = ShaderClass(SC_ALPHA);
}

void DebugHintObject::setLocAndColorAndSize(const Coord3D *loc, Int argb, Int size)
{
	m_myLoc = *loc;
	m_myColor = argb;
	m_mySize = size;

	if (m_myLoc.z < 0 && TheTerrainRenderObject)
	{
		m_myLoc.z = TheTerrainRenderObject->getHeightMapHeight(m_myLoc.x, m_myLoc.y, nullptr);
	}

	if (m_vertexBufferTile)
	{
		DX8VertexBufferClass::WriteLockClass lockVtxBuffer(m_vertexBufferTile);
		VertexFormatXYZDUV1 *vb = (VertexFormatXYZDUV1*)lockVtxBuffer.Get_Vertex_Array();

		Real x1 = m_mySize * 0.866;	// cos(30)
		Real y1 = m_mySize * 0.5;		// sin(30)

		// note, pts must go in a counterclockwise order!
		vb[0].x = 0;
		vb[0].y = m_mySize;
		vb[0].z = 0;
		vb[0].diffuse = m_myColor;
		vb[0].u1 = 0;
		vb[0].v1 = 0;

		vb[1].x = -x1;
		vb[1].y = -y1;
		vb[1].z = 0;
		vb[1].diffuse = m_myColor;
		vb[1].u1 = 0;
		vb[1].v1 = 0;

		vb[2].x = x1;
		vb[2].y = -y1;
		vb[2].z = 0;
		vb[2].diffuse = m_myColor;
		vb[2].u1 = 0;
		vb[2].v1 = 0;
	}
}

void DebugHintObject::Render(RenderInfoClass & rinfo)
{
	SphereClass bounds(Vector3(m_myLoc.x, m_myLoc.y, m_myLoc.z), m_mySize);
	if (!rinfo.Camera.Cull_Sphere(bounds))
	{
		DX8Wrapper::Set_Material(m_vertexMaterialClass);
		DX8Wrapper::Set_Shader(m_shaderClass);
		DX8Wrapper::Set_Texture(0, nullptr);
		DX8Wrapper::Set_Index_Buffer(m_indexBuffer,0);
		DX8Wrapper::Set_Vertex_Buffer(m_vertexBufferTile);

		Matrix3D tm(Transform);
		Vector3 vec(m_myLoc.x, m_myLoc.y, m_myLoc.z);
		tm.Set_Translation(vec);
		DX8Wrapper::Set_Transform(D3DTS_WORLD, tm);

		DX8Wrapper::Draw_Triangles(	0, 1, 0, 3);
	}
}
#endif // RTS_DEBUG


///////////////////////////////////////////////////////////////////////////////////////////////////
// DEFINITIONS
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DInGameUI::W3DInGameUI()
{
	Int i;

	for( i = 0; i < MAX_MOVE_HINTS; i++ )
	{

		m_moveHintRenderObj[ i ] = nullptr;
		m_moveHintAnim[ i ] = nullptr;

	}

	m_buildingPlacementAnchor = nullptr;
	m_buildingPlacementArrow = nullptr;

}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DInGameUI::~W3DInGameUI()
{
	Int i;

	// remove render objects for hints
	for( i = 0; i < MAX_MOVE_HINTS; i++ )
	{

		REF_PTR_RELEASE( m_moveHintRenderObj[ i ] );
		REF_PTR_RELEASE( m_moveHintAnim[ i ] );

	}

	REF_PTR_RELEASE( m_buildingPlacementAnchor );
	REF_PTR_RELEASE( m_buildingPlacementArrow );

}

// loadText ===================================================================
/** Load text from the file */
//=============================================================================
static void loadText( char *filename, GameWindow *listboxText )
{
	if (!listboxText)
		return;
	GadgetListBoxReset(listboxText);

	FILE *fp;

	// open the file
	fp = fopen( filename, "r" );
	if( fp == nullptr )
		return;

	char buffer[ 1024 ];
	UnicodeString line;
	Color color = GameMakeColor(255, 255, 255, 255);
	while( fgets( buffer, 1024, fp ) != nullptr )
	{
		line.translate(buffer);
		line.trim();
		if (line.isEmpty())
			line = L" ";
		GadgetListBoxAddEntryText(listboxText, line, color, -1, -1);
	}

	// close the file
	fclose( fp );

}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DInGameUI::init()
{

	// extending functionality
	InGameUI::init();
	// for the beta, they didn't want the help menu showing up, but I left this as a bock
	// comment because we'll probably want to add this back in.
/*
		// create the MOTD
		GameWindow *motd = TheWindowManager->winCreateFromScript( "MOTD.wnd" );
		if( motd )
		{
			NameKeyType listboxTextID = TheNameKeyGenerator->nameToKey( "MOTD.wnd:ListboxMOTD" );
			GameWindow *listboxText = TheWindowManager->winGetWindowFromId(motd, listboxTextID);

			loadText( "HelpScreen.txt", listboxText );

			// hide it for now
			motd->winHide( TRUE );

		}
*/

}

//-------------------------------------------------------------------------------------------------
/** Update in game UI */
//-------------------------------------------------------------------------------------------------
void W3DInGameUI::update()
{

	// call base
	InGameUI::update();

}

//-------------------------------------------------------------------------------------------------
/** Reset the in game ui */
//-------------------------------------------------------------------------------------------------
void W3DInGameUI::reset()
{

	// call base
	InGameUI::reset();

}

//-------------------------------------------------------------------------------------------------
/** Draw member for the W3D implementation of the game user interface */
//-------------------------------------------------------------------------------------------------
#if defined(__OHOS__)
namespace
{
	// GeneralsX @feature OHOS port 22/12/2026 Small translucent red cancel pad
	// shown while a building/defense placement is pending. Drawn in the 2D
	// overlay's logical pixels; the same geometry is hit-tested by
	// SDL3GameEngine.cpp so a tap here cancels with placeBuildAvailable(nullptr).
	void gxDrawPlacementCancelButton()
	{
		if( TheDisplay == nullptr )
			return;
		const GXPlacementCancelButton b =
			gxPlacementCancelButtonGeometry( (float)TheDisplay->getWidth(), (float)TheDisplay->getHeight() );
		if( b.radius <= 0.0f )
			return;

		const Int cx = (Int)b.cx;
		const Int cy = (Int)b.cy;
		const Int r = (Int)b.radius;
		const UnsignedInt fillColor = GameMakeColor( 215, 35, 35, 80 );
		const UnsignedInt rimColor = GameMakeColor( 255, 80, 80, 225 );
		const UnsignedInt markColor = GameMakeColor( 255, 245, 245, 240 );

		// Translucent disc, one horizontal scanline per row (the 2D layer has
		// no filled-circle primitive).
		for( Int dy = -r; dy <= r; ++dy )
		{
			const Int half = (Int)sqrtf( (float)( r * r - dy * dy ) );
			TheDisplay->drawFillRect( cx - half, cy + dy, half * 2 + 1, 1, fillColor );
		}

		// Bright rim.
		const Int segments = 48;
		const Real rimWidth = fmaxf( 3.0f, b.radius * 0.075f );
		const Real twoPi = 6.28318530718f;
		for( Int i = 0; i < segments; ++i )
		{
			const Real a0 = twoPi * (Real)i / (Real)segments;
			const Real a1 = twoPi * (Real)( i + 1 ) / (Real)segments;
			TheDisplay->drawLine(
				cx + (Int)( cosf( a0 ) * b.radius ), cy + (Int)( sinf( a0 ) * b.radius ),
				cx + (Int)( cosf( a1 ) * b.radius ), cy + (Int)( sinf( a1 ) * b.radius ),
				rimWidth, rimColor );
		}

		// The cross in the middle: the cancellation mark.
		const Real arm = b.radius * 0.42f;
		const Real markWidth = fmaxf( 4.0f, b.radius * 0.11f );
		TheDisplay->drawLine(
			(Int)( b.cx - arm ), (Int)( b.cy - arm ),
			(Int)( b.cx + arm ), (Int)( b.cy + arm ),
			markWidth, markColor );
		TheDisplay->drawLine(
			(Int)( b.cx - arm ), (Int)( b.cy + arm ),
			(Int)( b.cx + arm ), (Int)( b.cy - arm ),
			markWidth, markColor );
	}

	// GeneralsX @feature OHOS port 23/12/2026 The army row and the two order discs.
	// Drawn in the 2D overlay after the window manager repaint, using the same geometry
	// the touch path in SDL3GameEngine hit-tests. A seven-segment digit avoids depending
	// on a font resource; the state is still visible: a digit with a group is bright,
	// an empty group's digit is dim, and the waypoint button lights while its mode is on.
	void gxHudTouchFillCircle( Int cx, Int cy, Int radius, UnsignedInt color )
	{
		for( Int dy = -radius; dy <= radius; ++dy )
		{
			const float span = (float)( radius * radius - dy * dy );
			if( span <= 0.0f )
				continue;
			const Int half = (Int)sqrtf( span );
			TheDisplay->drawFillRect( cx - half, cy + dy, half * 2 + 1, 1, color );
		}
	}

	void gxHudTouchDrawDisc( Int cx, Int cy, float radius, UnsignedInt fill,
		UnsignedInt rim, float rimWidth )
	{
		gxHudTouchFillCircle( cx, cy, (Int)radius, fill );
		if( rimWidth <= 0.0f )
			return;
		const Int segments = 32;
		const Real twoPi = 6.28318530718f;
		for( Int i = 0; i < segments; ++i )
		{
			const Real a0 = twoPi * (Real)i / (Real)segments;
			const Real a1 = twoPi * (Real)( i + 1 ) / (Real)segments;
			TheDisplay->drawLine(
				cx + (Int)( cosf( a0 ) * radius ), cy + (Int)( sinf( a0 ) * radius ),
				cx + (Int)( cosf( a1 ) * radius ), cy + (Int)( sinf( a1 ) * radius ),
				rimWidth, rim );
		}
	}

	void gxHudTouchSevenSegment( Int digit, Int cx, Int cy, float radius, UnsignedInt color )
	{
		static const UnsignedInt masks[10] = {
			63,		// 0
			6,		// 1
			91,		// 2
			79,		// 3
			102,	// 4
			109,	// 5
			125,	// 6
			7,		// 7
			127,	// 8
			111		// 9
		};
		if( digit < 0 || digit > 9 )
			return;
		const UnsignedInt mask = masks[digit];
		const Real halfW = radius * 0.48f;
		const Real halfH = radius * 0.86f;
		const Real stroke = fmaxf( 2.4f, radius * 0.15f );
		Real left = (Real)cx - halfW;
		Real right = (Real)cx + halfW;
		if( digit == 1 )
		{
			// The one is two right-hand bars; centre it in the circle.
			left -= halfW;
			right -= halfW;
		}
		const Real top = (Real)cy - halfH;
		const Real mid = (Real)cy;
		const Real bottom = (Real)cy + halfH;
		const Real gap = stroke * 0.55f;
		if( mask & 1 )
			TheDisplay->drawLine( (Int)( left + gap ), (Int)top, (Int)( right - gap ), (Int)top, stroke, color );
		if( mask & 2 )
			TheDisplay->drawLine( (Int)right, (Int)( top + gap ), (Int)right, (Int)( mid - gap ), stroke, color );
		if( mask & 4 )
			TheDisplay->drawLine( (Int)right, (Int)( mid + gap ), (Int)right, (Int)( bottom - gap ), stroke, color );
		if( mask & 8 )
			TheDisplay->drawLine( (Int)( left + gap ), (Int)bottom, (Int)( right - gap ), (Int)bottom, stroke, color );
		if( mask & 16 )
			TheDisplay->drawLine( (Int)left, (Int)( mid + gap ), (Int)left, (Int)( bottom - gap ), stroke, color );
		if( mask & 32 )
			TheDisplay->drawLine( (Int)left, (Int)( top + gap ), (Int)left, (Int)( mid - gap ), stroke, color );
		if( mask & 64 )
			TheDisplay->drawLine( (Int)( left + gap ), (Int)mid, (Int)( right - gap ), (Int)mid, stroke, color );
	}

	void gxHudTouchCross( Int cx, Int cy, float radius, UnsignedInt color )
	{
		const Real arm = radius * 0.38f;
		const Real stroke = fmaxf( 3.0f, radius * 0.16f );
		TheDisplay->drawLine(
			(Int)( cx - arm ), (Int)( cy - arm ),
			(Int)( cx + arm ), (Int)( cy + arm ), stroke, color );
		TheDisplay->drawLine(
			(Int)( cx - arm ), (Int)( cy + arm ),
			(Int)( cx + arm ), (Int)( cy - arm ), stroke, color );
	}

	void gxHudTouchRoute( Int cx, Int cy, float radius, UnsignedInt color )
	{
		const Real p0x = cx - radius * 0.42f, p0y = cy + radius * 0.28f;
		const Real p1x = cx - radius * 0.06f, p1y = cy - radius * 0.36f;
		const Real p2x = cx + radius * 0.42f, p2y = cy + radius * 0.18f;
		const Real stroke = fmaxf( 2.4f, radius * 0.14f );
		TheDisplay->drawLine(
			(Int)p0x, (Int)p0y, (Int)p1x, (Int)p1y, stroke, color );
		TheDisplay->drawLine(
			(Int)p1x, (Int)p1y, (Int)p2x, (Int)p2y, stroke, color );
		const Int nodeR = max( 2, (Int)( radius * 0.11f ) );
		gxHudTouchFillCircle( (Int)p0x, (Int)p0y, nodeR, color );
		gxHudTouchFillCircle( (Int)p2x, (Int)p2y, nodeR, color );
	}

	void gxDrawHudTouchButtons()
	{
		if( !gxHudTouchButtonsActive() || TheDisplay == nullptr )
			return;
		Int bx, by, bw, bh;
		if( !gxHudTouchBarRect( bx, by, bw, bh ) )
			return;
		const GXHudTouchGeometry geo = gxHudTouchGeometry(
			(float)TheDisplay->getWidth(), (float)TheDisplay->getHeight(),
			(float)bx, (float)by, (float)bw, (float)bh );
		if( !geo.valid )
			return;
		static Bool s_hudLayoutLogged = FALSE;
		if( !s_hudLayoutLogged )
		{
			s_hudLayoutLogged = TRUE;
			fprintf( stderr,
				"[GX-HUD] layout screen=%dx%d bar=(%d,%d %dx%d) cm=%.2fpx groupGap=%.2fpx "
				"scatter=(%.1f,%.1f) waypoint=(%.1f,%.1f) radius=%.1f\n",
				TheDisplay->getWidth(), TheDisplay->getHeight(), bx, by, bw, bh,
				geo.cmPx, geo.cmPx * 0.40f, geo.scatterCx, geo.scatterCy,
				geo.waypointCx, geo.waypointCy, geo.scatterRadius );
			fflush( stderr );
		}

		const Int pressedIndex = gxTouchHudButtonsGetPressed();
		const Bool waypointActive = TheInGameUI != nullptr && TheInGameUI->isInWaypointMode();
		const Bool editing = GXHudLayout::editMode();

		for( Int i = GX_HUD_TOUCH_GROUP_FIRST; i <= GX_HUD_TOUCH_GROUP_LAST; ++i )
		{
			const Bool pressed = pressedIndex == i;
			const Bool empty = gxHudTouchGroupEmpty( i );
			UnsignedInt fill = pressed
				? GameMakeColor( 150, 150, 150, 150 )
				: GameMakeColor( 120, 120, 120, 105 );
			UnsignedInt rim = pressed
				? GameMakeColor( 255, 255, 255, 235 )
				: GameMakeColor( 205, 205, 205, 195 );
			if( editing )
			{
				fill = pressed
					? GameMakeColor( 190, 145, 45, 190 )
					: GameMakeColor( 140, 100, 30, 130 );
				rim = GameMakeColor( 255, 205, 80, 255 );
			}
			const UnsignedInt ink = empty
				? GameMakeColor( 175, 175, 175, 190 )
				: GameMakeColor( 245, 245, 245, 240 );
			gxHudTouchDrawDisc( (Int)geo.groupCx[i], (Int)geo.groupCy[i], geo.groupRadius,
				fill, rim, fmaxf( 1.5f, geo.groupRadius * 0.075f ) );
			gxHudTouchSevenSegment( i, (Int)geo.groupCx[i], (Int)geo.groupCy[i], geo.groupRadius, ink );
		}

		{
			const Bool pressed = pressedIndex == GX_HUD_TOUCH_SCATTER;
			UnsignedInt fill = pressed
				? GameMakeColor( 150, 150, 150, 150 )
				: GameMakeColor( 120, 120, 120, 105 );
			UnsignedInt rim = pressed
				? GameMakeColor( 255, 255, 255, 235 )
				: GameMakeColor( 205, 205, 205, 195 );
			if( editing )
			{
				fill = pressed
					? GameMakeColor( 190, 145, 45, 190 )
					: GameMakeColor( 140, 100, 30, 130 );
				rim = GameMakeColor( 255, 205, 80, 255 );
			}
			gxHudTouchDrawDisc( (Int)geo.scatterCx, (Int)geo.scatterCy, geo.scatterRadius,
				fill, rim, fmaxf( 1.5f, geo.scatterRadius * 0.075f ) );
			gxHudTouchCross( (Int)geo.scatterCx, (Int)geo.scatterCy, geo.scatterRadius,
				GameMakeColor( 245, 245, 245, 240 ) );
		}

		{
			const Bool pressed = pressedIndex == GX_HUD_TOUCH_WAYPOINT;
			const Bool active = pressed || waypointActive;
			UnsignedInt fill = active
				? GameMakeColor( 150, 150, 150, 150 )
				: GameMakeColor( 120, 120, 120, 105 );
			UnsignedInt rim = active
				? GameMakeColor( 255, 255, 255, 235 )
				: GameMakeColor( 205, 205, 205, 195 );
			if( editing )
			{
				fill = pressed
					? GameMakeColor( 190, 145, 45, 190 )
					: GameMakeColor( 140, 100, 30, 130 );
				rim = GameMakeColor( 255, 205, 80, 255 );
			}
			const UnsignedInt ink = active
				? GameMakeColor( 255, 255, 255, 250 )
				: GameMakeColor( 245, 245, 245, 240 );
			gxHudTouchDrawDisc( (Int)geo.waypointCx, (Int)geo.waypointCy, geo.waypointRadius,
				fill, rim, fmaxf( 1.5f, geo.waypointRadius * 0.075f ) );
			gxHudTouchRoute( (Int)geo.waypointCx, (Int)geo.waypointCy, geo.waypointRadius, ink );
		}
	}
}
#endif

void W3DInGameUI::draw()
{
	TheDisplay->beginBatch();
	preDraw();

	// draw selection region if drag selecting
	if( m_isDragSelecting )
		drawSelectionRegion();

	// for each view draw hints
	/// @todo should the UI be iterating through views like this?
	if( TheDisplay )
	{
		View *view;

		for( view = TheDisplay->getFirstView();
				 view;
				 view = TheDisplay->getNextView( view ) )
		{

			// draw move hints
			drawMoveHints( view );

			// draw attack hints
			drawAttackHints( view );

			// draw placement angle selection if needed
			drawPlaceAngle( view );

		}

	}

#if defined(__OHOS__)
	if( getPendingPlaceType() != nullptr && !isQuitMenuVisible() )
	{
		gxDrawPlacementCancelButton();
	}
#endif

	// repaint all our windows

#ifdef EXTENDED_STATS
	if (!DX8Wrapper::stats.m_disableConsole) {
#endif

#ifdef DO_UNIT_TIMINGS
#pragma MESSAGE("*** WARNING *** DOING DO_UNIT_TIMINGS!!!!")
	extern Bool g_UT_startTiming;
	if (!g_UT_startTiming)
#endif

	postDraw();

	TheWindowManager->winRepaint();

	postWindowDraw();

#ifdef EXTENDED_STATS
	}
#endif

#if defined(__OHOS__)
	gxDrawHudTouchButtons();
#endif

	TheDisplay->endBatch();

}

//-------------------------------------------------------------------------------------------------
/** draw 2d selection region on screen */
//-------------------------------------------------------------------------------------------------
void W3DInGameUI::drawSelectionRegion()
{
	Real width = 2.0f;
	UnsignedInt color = 0x9933FF33;  //0xAARRGGBB

	TheDisplay->drawOpenRect( m_dragSelectRegion.lo.x,
														m_dragSelectRegion.lo.y,
														m_dragSelectRegion.hi.x - m_dragSelectRegion.lo.x,
														m_dragSelectRegion.hi.y - m_dragSelectRegion.lo.y,
														width,
														color );

}

//-------------------------------------------------------------------------------------------------
/** Draw the visual feedback for clicking in the world and telling units
	* to move there */
//-------------------------------------------------------------------------------------------------
void W3DInGameUI::drawMoveHints( View *view )
{
	Int i;
//	Real width = 1.0f;
//	UnsignedInt color = 0x9933FF33;  //0xAARRGGBB

	for( i = 0; i < MAX_MOVE_HINTS; i++ )
	{
		Int elapsed = TheGameClient->getFrame() - m_moveHint[i].frame;

		if( elapsed <= 40 )
		{
			RectClass rect;

			// if this hint is not in this view ignore it
			/// @todo write this to check if point is visible in view
//			if( view->pointInView( &m_moveHint[ i ].pos == FALSE )
//				continue;

			// create render object and add to scene of needed
			if( m_moveHintRenderObj[ i ] == nullptr )
			{
				RenderObjClass *hint;
				HAnimClass *anim;

				// create hint object
				hint = W3DDisplay::m_assetManager->Create_Render_Obj(TheGlobalData->m_moveHintName.str());

				AsciiString animName;
				animName.format("%s.%s", TheGlobalData->m_moveHintName.str(), TheGlobalData->m_moveHintName.str());
				anim = W3DDisplay::m_assetManager->Get_HAnim(animName.str());

				// sanity
				if( hint == nullptr )
				{

					DEBUG_CRASH(("unable to create hint"));
					return;

				}

				// assign render objects to GUI data
				m_moveHintRenderObj[ i ] = hint;

				// note that 'anim' is returned from Get_HAnim with an AddRef, so we don't need to addref it again.
				// however, we do need to release the contents of moveHintAnim (if any)
				REF_PTR_RELEASE(m_moveHintAnim[i]);
				m_moveHintAnim[i] = anim;

			}

			// show the render object if hidden
			if( m_moveHintRenderObj[ i ]->Is_Hidden() == 1 ) {
				m_moveHintRenderObj[ i ]->Set_Hidden( 0 );
				// add to scene
				W3DDisplay::m_3DScene->Add_Render_Object( m_moveHintRenderObj[ i ] );
				if (m_moveHintAnim[i])
					m_moveHintRenderObj[i]->Set_Animation(m_moveHintAnim[i], 0, RenderObjClass::ANIM_MODE_ONCE);
			}

			// move this hint render object to the position and align with terrain
			Matrix3D transform;
			PathfindLayerEnum layer = TheTerrainLogic->alignOnTerrain( 0, m_moveHint[ i ].pos, true, transform );

			Real waterZ;
			if (layer == LAYER_GROUND && TheTerrainLogic->isUnderwater(m_moveHint[ i ].pos.x, m_moveHint[ i ].pos.y, &waterZ))
			{
				Coord3D tmp = m_moveHint[ i ].pos;
				tmp.z = waterZ;
				Coord3D normal;
				normal.x = 0;
				normal.y = 0;
				normal.z = 1;
				makeAlignToNormalMatrix(0, tmp, normal, transform);
			}

			m_moveHintRenderObj[ i ]->Set_Transform( transform );

#if 0
			// if there is a source then draw line from source to destination
			Object *obj = TheGameLogic->getObject( m_moveHint[ i ].sourceID );
			if( obj )
			{
				Drawable *source = obj->getDrawable();

				if( source )
				{
					Coord3D pos;
					ICoord2D start, end;

					// project start and end point to screen point
					source->getPosition( &pos );
					view->worldToScreen( &pos, &start );
					view->worldToScreen( &hintPos, &end );

					// draw the line
					TheDisplay->drawLine( start.x, start.y, end.x, end.y, width, color );

				}
			}
#endif

		}
		else
		{

			// hide hint marker
			if( m_moveHintRenderObj[ i ] )
				if( m_moveHintRenderObj[ i ]->Is_Hidden() == 0 ) {
					m_moveHintRenderObj[ i ]->Set_Hidden( 1 );
					W3DDisplay::m_3DScene->Remove_Render_Object( m_moveHintRenderObj[ i ] );
				}

		}

	}

}

//-------------------------------------------------------------------------------------------------
/** Draw visual back for clicking to attack a unit in the world */
//-------------------------------------------------------------------------------------------------
void W3DInGameUI::drawAttackHints( View *view )
{

}

//-------------------------------------------------------------------------------------------------
/** Draw the angle selection for placing building if needed */
//-------------------------------------------------------------------------------------------------
void W3DInGameUI::drawPlaceAngle( View *view )
{
#if defined(__OHOS__)
	// GeneralsX @feature OHOS port 21/12/2026 Touch placement draws a single-direction dashed
	// handle instead of the 3D Locater arrow. The handle is also the rotation grip: holding it
	// and dragging around the ghost rotates the building (see TouchDock placement helpers in
	// SDL3GameEngine.cpp). Start->end is the placement anchor, so both visuals and input use the
	// same two points.
	(void)view;
	if( !isPlacementAnchored() )
		return;

	ICoord2D start, end;
	getPlacementPoints( &start, &end );
	const float dx = (float)( end.x - start.x );
	const float dy = (float)( end.y - start.y );
	const float length = sqrtf( dx * dx + dy * dy );
	if( length < 5.0f )
		return;

	const float ux = dx / length;
	const float uy = dy / length;
	const float px = -uy;
	const float py = ux;
	const float begin = length * 0.22f;   // leave the building itself unobstructed
	const float dash = 24.0f;
	const float gap = 14.0f;
	const Real width = fmaxf( 3.0f, (Real)TheDisplay->getHeight() / 360.0f );
	const UnsignedInt color = GameMakeColor( 235, 255, 255, 225 );

	// Dashed shaft, one direction only.
	for( float t = begin; t < length - 2.0f; t += dash + gap )
	{
		const float t1 = t;
		const float t2 = fminf( t + dash, length );
		TheDisplay->drawLine(
			(Int)( start.x + ux * t1 ), (Int)( start.y + uy * t1 ),
			(Int)( start.x + ux * t2 ), (Int)( start.y + uy * t2 ),
			width, color );
	}

	// Arrowhead at the handle end, so the direction is unambiguous.
	const float arrowLen = fmaxf( 16.0f, width * 4.5f );
	const float arrowHalf = fmaxf( 9.0f, width * 2.6f );
	const float tipX = (float)end.x;
	const float tipY = (float)end.y;
	const float baseX = tipX - ux * arrowLen;
	const float baseY = tipY - uy * arrowLen;
	TheDisplay->drawLine(
		(Int)tipX, (Int)tipY,
		(Int)( baseX + px * arrowHalf ), (Int)( baseY + py * arrowHalf ),
		width, color );
	TheDisplay->drawLine(
		(Int)tipX, (Int)tipY,
		(Int)( baseX - px * arrowHalf ), (Int)( baseY - py * arrowHalf ),
		width, color );
	return;
#else
//	Coord2D v, p, o;
	//Real size = 15.0f;

	//Create the anchor & arrow if not already created!
	if( !m_buildingPlacementAnchor )
	{
		m_buildingPlacementAnchor = W3DDisplay::m_assetManager->Create_Render_Obj( "Locater01" );

		// sanity
		if( !m_buildingPlacementAnchor )
		{
			DEBUG_CRASH( ("Unable to create BuildingPlacementAnchor (Locator01.w3d) -- cursor for placing buildings") );
			return;
		}
	}
	if( !m_buildingPlacementArrow )
	{
		m_buildingPlacementArrow = W3DDisplay::m_assetManager->Create_Render_Obj( "Locater02" );

		// sanity
		if( !m_buildingPlacementArrow )
		{
			DEBUG_CRASH( ("Unable to create BuildingPlacementArrow (Locator02.w3d) -- cursor for placing buildings") );
			return;
		}
	}

	Bool anchorInScene = m_buildingPlacementAnchor->Peek_Scene() != nullptr;
	Bool arrowInScene	 = m_buildingPlacementArrow->Peek_Scene() != nullptr;

	// get out of here if this display isn't up anyway
	if( isPlacementAnchored() == FALSE )
	{
		if( anchorInScene )
		{
			//If our anchor is in the scene, remove it from the scene but don't delete it.
			W3DDisplay::m_3DScene->Remove_Render_Object( m_buildingPlacementAnchor );
		}
		if( arrowInScene )
		{
			//If our arrow is in the scene, remove it from the scene but don't delete it.
			W3DDisplay::m_3DScene->Remove_Render_Object( m_buildingPlacementArrow );
		}
		return;
	}

	// get the anchor points
	ICoord2D start, end;
	getPlacementPoints( &start, &end );




	Coord3D vector;
	vector.x = end.x - start.x;
	vector.y = end.y - start.y;
	vector.z = 0.0f;
	Real length = vector.length();

	Bool showArrow = length >= 5.0f;

	if( showArrow )
	{
		if( anchorInScene )
		{
			//We're switching to the arrow!
			W3DDisplay::m_3DScene->Remove_Render_Object( m_buildingPlacementAnchor );
		}
		if( !arrowInScene )
		{
			W3DDisplay::m_3DScene->Add_Render_Object( m_buildingPlacementArrow );
			arrowInScene = TRUE;
		}
	}
	else
	{
		if( arrowInScene )
		{
			//We're switching to the anchor!
			W3DDisplay::m_3DScene->Remove_Render_Object( m_buildingPlacementArrow );
		}
		if( !anchorInScene )
		{
			W3DDisplay::m_3DScene->Add_Render_Object( m_buildingPlacementAnchor );
			anchorInScene = TRUE;
		}
	}

	//The proper way to orient the placement arrow is to copy the matrix from the m_placeIcon[0]!
	if( anchorInScene )
	{
		if ( m_placeIcon[ 0 ] )
			m_buildingPlacementAnchor->Set_Transform( *m_placeIcon[ 0 ]->getTransformMatrix() );
	}
	else if( arrowInScene )
	{
		if ( m_placeIcon[ 0 ] )
			m_buildingPlacementArrow->Set_Transform( *m_placeIcon[ 0 ]->getTransformMatrix() );
	}


	//m_buildingPlacementArrow->Set_Transform(

	// draw a little box at the start to show the "anchor" point
	//Real rectSize = 4.0f;
	//TheDisplay->drawFillRect( start.x - rectSize / 2, start.y - rectSize / 2,
	//													rectSize, rectSize, color );

	// compute vector for line
	//v.x = end.x - start.x;
	//v.y = end.y - start.y;
	//v.normalize();

	// compute opposite vector
	//o.x = -v.x;
	//o.y = -v.y;

	// compute perpendicular vector one way
	//p.x = -v.y;
	//p.y = v.x;

	// draw the line
	//start.x = o.x * size + p.x * (size/2.0f) + end.x;
	//start.y = o.y * size + p.y * (size/2.0f) + end.y;
	//TheDisplay->drawLine( start.x, start.y, end.x, end.y, width, color );

	// compute perpendicular vector other way
	//p.x = v.y;
	//p.y = -v.x;

	// draw the line
	//start.x = o.x * size + p.x * (size/2.0f) + end.x;
	//start.y = o.y * size + p.y * (size/2.0f) + end.y;
	//TheDisplay->drawLine( start.x, start.y, end.x, end.y, width, color );

#endif
}
