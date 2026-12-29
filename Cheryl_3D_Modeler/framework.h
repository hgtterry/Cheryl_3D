#pragma once

#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif

#pragma warning( disable : 4251 4193 4275 4005 4267 4244)
#pragma warning( disable : 4305 4311 4302)
#pragma warning(disable : 4996 4715) // Needs Looking At
#pragma warning(disable : 5033) // C++ 17 Stuff

#include "targetver.h"

// Windows Header Files
#include <windows.h>

// C RunTime Header Files
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <direct.h>
#include <Commctrl.h>   // includes the Common control header
#include <string>

#include "Ogre.h"
#include "OgreConfigFile.h"
#include "OgreStringConverter.h"
#include "OgreException.h"
#include "OgreTextAreaOverlayElement.h"

#include <gl/gl.h>
#include <gl/glu.h>

#define Debug App->Say_Win("Here");//, "  Internal Debug Message  ");

namespace Enums
{
	enum Selected_Map_View
	{
		Selected_Map_View_None = 0,
		Selected_Map_View_3D = 1,
		Selected_Map_View_TL = 2,
		Selected_Map_View_TR = 3,
		Selected_Map_View_BL = 4
	};

	enum Model_Type
	{
		Model_Type_None = 0,
		Model_Type_Ogre3D = 1,
		Model_Type_Assimp = 2,
		Model_Type_Brush = 3
	};

	enum UpdateViews
	{
		UpdateViews_None = 0,
		UpdateViews_Grids = 1,
		UpdateViews_3D = 2,
		UpdateViews_All = 3
	};
}