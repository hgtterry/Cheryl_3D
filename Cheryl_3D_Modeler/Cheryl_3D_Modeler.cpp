/*
Copyright (c) 2024 - 2026 HGT_Software W.T.Flanigan H.C.Flanigan

Cheryl 3D Modeler

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
*/

#include "pch.h"
#include "framework.h"
#include "Cheryl_3D_Modeler.h"

#include "G_Box.h"

#define MAX_LOADSTRING 100

// Global Variables:
TCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
TCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

bool Block_Call = false;

CL64_App* App = NULL;

// *************************************************************************
// *				WinMain:- Terry and Hazel Flanigan 2026   			   *
// *************************************************************************
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    InitCommonControls();

    // Create Main App Control
    App = new CL64_App();

    // Get current working directory
    char* a_cwd = _getcwd(App->App_Directory_FullPath, MAX_PATH);

    // Initialize application
    App->InitApp();

    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // Initialize global strings
    LoadString(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadString(hInstance, IDC_CHERYL3DMODELER, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    App->SetMainWinCentre();
    ShowWindow(App->MainHwnd, SW_SHOWMAXIMIZED);
    UpdateWindow(App->MainHwnd);

    App->CL_Top_ToolBar->Start_Top_ToolBar();
    App->CL_Interface->Resize_Top_ToolBar_Dlg();
  
    App->CL_Brush_Mgr->Init_Brush_System();
    App->CL_Views_Com->Init_Map_Views();
   
    // Reset views and initialize components
    App->CL_Views_Com->Reset_Views_All(1);

    App->CL_Ogre->Init_3D();
   
    // Set timer for the main window
    SetTimer(App->MainHwnd, 1, 100, NULL);

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CHERYL3DMODELER));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}

// *************************************************************************
// *			MyRegisterClass:- Terry and Hazel Flanigan 2026 	 	   *
// *************************************************************************
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEX wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = 0;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CHERYL3DMODELER));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(CreateSolidBrush(RGB(0, 0, 0)));
    wcex.lpszMenuName   = MAKEINTRESOURCE(IDC_CHERYL3DMODELER);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassEx(&wcex);
}

// *************************************************************************
// *			InitInstance:- Terry and Hazel Flanigan 2026      		   *
// *************************************************************************
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    App->hInst = hInstance; // Store instance handle in our global variable

    App->MainHwnd = CreateWindow(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        0, 0, 1200, 770, nullptr, nullptr, hInstance, nullptr);

   if (!App->MainHwnd)
   {
      return FALSE;
   }

   return TRUE;
}

// *************************************************************************
// *			    WndProc:- Terry and Hazel Flanigan 2026      		   *
// *************************************************************************
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case ID_IMPORT_WAVEFRONTOBJ:
            {
                LPCWSTR fileType = L"Wavefront .obj file";
                LPCWSTR fileExtensions = L"*.obj";

                bool test = App->CL_Importers->Assimp_Loader(true, fileType, fileExtensions);

                return 1;
            }

            case ID_WAVEFRONT_MAINHALL:
            {
                App->CL_Model->Clear_Model();

                strcpy(App->CL_File->Loaded_FileName, "MainHall.obj");

                strcpy(App->CL_File->Loaded_PathFileName, App->App_Directory_FullPath);
                strcat(App->CL_File->Loaded_PathFileName, "\\Models\\Wavefront_Obj_Models\\MainHall.obj");

                App->CL_Assimp->Options.SelectedPreset = aiProcess_Triangulate |
                    aiProcess_FlipUVs |
                    aiProcess_GenSmoothNormals |
                    aiProcess_PreTransformVertices;

                App->CL_Assimp->Options.Model_Type = Enums::Model_Type_Assimp;

                bool test = App->CL_Importers->Assimp_Loader(false);

                return 1;
            }

            case ID_SYSTEMDATA:
            {
                App->CL_ImGui_System_Data->Selected_System_Page = 6;

                if (App->CL_ImGui_System_Data->flag_System_Viewer_Active == false)
                {
                    App->CL_ImGui_System_Data->Start_Ogre_Window();
                    Sleep(300);
                }
                else
                {
                    App->CL_ImGui_System_Data->flag_System_Viewer_Active = false;
                    App->CL_ImGui_System_Data->Close_OgreWindow();
                    EndDialog(App->CL_ImGui_System_Data->SD_Dlg_hWnd, 0);
                    Sleep(300);
                }

                return 1;
            }

            case IDM_ABOUT:
                DialogBox(App->hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;

            case IDM_EXIT:    
            {
                App->CL_Dialogs->YesNo("Close Cheryl Modeller", "Are you sure");

                if (App->CL_Dialogs->flag_Dlg_Canceled == true)
                {
                    return 1;
                }

                if (App->CL_Ogre->Main_Listener->flag_StopOgre == false)
                {
                    App->CL_Ogre->Main_Listener->flag_StopOgre = true;
                }

                PostQuitMessage(0);
                break;
            }
                
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;

    case WM_CLOSE:
    {
        App->CL_Dialogs->YesNo("Close Cheryl Modeller", "Are you sure");

        if (App->CL_Dialogs->flag_Dlg_Canceled == true)
        {
            return 1;
        }

        if (App->CL_Ogre->Main_Listener->flag_StopOgre == false)
        {
            App->CL_Ogre->Main_Listener->flag_StopOgre = true;
        }

        PostQuitMessage(0);
        break;
    }

    case WM_TIMER:
    {
        if (wParam == 1)
        {
            if (App->flag_3D_Started == false)
            {
                if (Block_Call == false)
                {
                    Block_Call = true;
                    App->StartOgre();
                }
            }
        }

        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// *************************************************************************
// *			    About:- Terry and Hazel Flanigan 2026         		   *
// *************************************************************************
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
    {
        auto Maths_Lib = CL64_Lib_Maths();
        auto Box_Lib = CX_Box();

        char buf[MAX_PATH];
       /* strcpy(buf, "");
        strcat(buf, App->App_Title);
        strcat(buf, "  (64bit Build)");*/
       // SetDlgItemText(hDlg, IDC_LIST_ABOUT_VERSIONS, buf);

        sprintf(buf, "Build Date  %s Time %s", __DATE__, __TIME__);
       // SetDlgItemText(hDlg, IDC_ST_DATETIME, buf);
        SendDlgItemMessage(hDlg, IDC_LIST_ABOUT_VERSIONS, LB_ADDSTRING, (WPARAM)0, (LPARAM)buf);

        SendDlgItemMessage(hDlg, IDC_LIST_ABOUT_VERSIONS, LB_ADDSTRING, (WPARAM)0, (LPARAM)" ");

        sprintf(buf, "%s", "Instalation Path:- ");
        strcat(buf, App->App_Directory_FullPath);
        SendDlgItemMessage(hDlg, IDC_LIST_ABOUT_VERSIONS, LB_ADDSTRING, (WPARAM)0, (LPARAM)buf);

        SendDlgItemMessage(hDlg, IDC_LIST_ABOUT_VERSIONS, LB_ADDSTRING, (WPARAM)0, (LPARAM)" ");

        SendDlgItemMessage(hDlg, IDC_LIST_ABOUT_VERSIONS, LB_ADDSTRING, (WPARAM)0, (LPARAM)Maths_Lib.GetVersion());

        SendDlgItemMessage(hDlg, IDC_LIST_ABOUT_VERSIONS, LB_ADDSTRING, (WPARAM)0, (LPARAM)" ");

        SendDlgItemMessage(hDlg, IDC_LIST_ABOUT_VERSIONS, LB_ADDSTRING, (WPARAM)0, (LPARAM)Box_Lib.GetVersion());
       
        return (INT_PTR)TRUE;
    }

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }

    return (INT_PTR)FALSE;
}
