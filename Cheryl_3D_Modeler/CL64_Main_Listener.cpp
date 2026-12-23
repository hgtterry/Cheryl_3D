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
#include "CL64_App.h"
#include "CL64_Main_Listener.h"

CL64_Main_Listener::CL64_Main_Listener()
{
	flag_StopOgre = false;
	flag_Run_Imgui = true;
}

CL64_Main_Listener::~CL64_Main_Listener()
{
}

// *************************************************************************
// *			frameStarted:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
bool CL64_Main_Listener::frameStarted(const FrameEvent& evt)
{
	return true;
}

// *************************************************************************
// *		frameRenderingQueued:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
bool CL64_Main_Listener::frameRenderingQueued(const FrameEvent& evt)
{
	if (App->CL_ImGui->flag_Imgui_Initialized == true && flag_Run_Imgui == true)
	{
		Ogre::ImGuiOverlay::NewFrame();
		App->CL_ImGui->ImGui_Render_Loop();
	}

	return 1;
}

// *************************************************************************
// *			frameEnded:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
bool CL64_Main_Listener::frameEnded(const FrameEvent& evt)
{

	if (flag_StopOgre == true)
	{
		return false;
	}

	return true;
}
