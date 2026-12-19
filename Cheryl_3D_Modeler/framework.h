#pragma once

#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif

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
}