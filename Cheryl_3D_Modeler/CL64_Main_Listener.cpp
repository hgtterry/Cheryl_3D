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
	mCamNode = App->CL_Ogre->Main_Camera_Node;

	Wheel = 0;
	mMoveSensitivity = 50;
	mTranslateVector = Ogre::Vector3::ZERO;
	mMoveScale = 0;
	mMoveSensitivityMouse = 50;

	flag_LeftMouseDown = false;
	flag_RightMouseDown = false;

	Saved_Mouse_Point_X = App->CursorPosX;
	Saved_Mouse_Point_Y = App->CursorPosY;

	Pl_DeltaMouse = 0;
	New_Mouse_PointX = 0;
	New_Mouse_PointY = 0;

	mRotX = 0;
	mRotY = 0;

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

	Camera_Mode_Model(evt.timeSinceLastFrame);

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

// *************************************************************************
// *		Camera_Mode_Model:- Terry and Hazel Flanigan 2026 			   *
// *************************************************************************
void CL64_Main_Listener::Camera_Mode_Model(float DeltaTime)
{
	mRotX = 0;
	mRotY = 0;

	mTranslateVector = Ogre::Vector3::ZERO;

	mMoveScale = mMoveSensitivity * DeltaTime;

	// Mouse Wheel Zoom
	if (Wheel < 0) // Mouse Wheel Forward
	{
		mTranslateVector.z = -mMoveScale * App->CL_Keyboard->Mouse_Wheel_Zoom;
	}
	else if (Wheel > 0) // Mouse Wheel Back
	{
		mTranslateVector.z = mMoveScale * App->CL_Keyboard->Mouse_Wheel_Zoom;
	}

	App->CL_Keyboard->Keyboard_Mode_Model(DeltaTime);

	// Left Mouse
	if (flag_LeftMouseDown == 1 && flag_RightMouseDown == 0)
	{
		Capture_LeftMouse_Model();
	}

	// Right Mouse
	if (flag_LeftMouseDown == 0 && flag_RightMouseDown == 1)
	{
		Capture_RightMouse_Model();
	}

	MoveCamera();
}

// *************************************************************************
// *		Capture_LeftMouse_Model:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Main_Listener::Capture_LeftMouse_Model(void)
{

	GetCursorPos(&Mouse_point);

	New_Mouse_PointX = static_cast<int>(Mouse_point.x);
	New_Mouse_PointY = static_cast<int>(Mouse_point.y);

	// Calculate mouse movement delta
	auto calculateMouseDelta = [&](int mousePos, int centerPos)
		{
			return static_cast<float>(mousePos - centerPos);
		};

	// Handle horizontal movement[Left Right]
	if (std::abs(New_Mouse_PointX - Saved_Mouse_Point_X) > 2)
	{
		Pl_DeltaMouse = calculateMouseDelta(New_Mouse_PointX, Saved_Mouse_Point_X);
		float yawAmount = Pl_DeltaMouse * (mMoveSensitivityMouse / 1000) * 2;

		if (App->CL_Gizmos->flag_Grid_Created == true)
		{
			App->CL_Gizmos->Grid_Node->yaw(Ogre::Degree(yawAmount), Ogre::Node::TS_LOCAL);
			//App->CL_Gizmos->Hair_Node->yaw(Ogre::Degree(yawAmount), Ogre::Node::TS_LOCAL);
		}

		//App->CL_Ogre->OGL_Listener->RZ = App->CL_Ogre->OGL_Listener->RZ + (Pl_DeltaMouse * (mMoveSensitivityMouse / 1000) * 2);

		/*if (App->CL_Mesh_Mgr->World_Node)
		{
			App->CL_Mesh_Mgr->World_Node->yaw(Ogre::Degree(yawAmount), Ogre::Node::TS_LOCAL);

		}*/

		if (App->CL_Model->Model_Type == Enums::Model_Type_Ogre3D)
		{
			App->CL_Model->Imported_Ogre_Node->yaw(Ogre::Degree(yawAmount), Ogre::Node::TS_LOCAL);
		}

		SetCursorPos(App->CursorPosX, App->CursorPosY);
	}

	// Handle vertical movement [ Up Down ]
	if (std::abs(New_Mouse_PointY - Saved_Mouse_Point_Y) > 2)
	{
		Pl_DeltaMouse = calculateMouseDelta(New_Mouse_PointY, Saved_Mouse_Point_Y);
		float pitchAmount = Pl_DeltaMouse * (mMoveSensitivityMouse / 1000) * 2;

		if (App->CL_Gizmos->flag_Grid_Created == true)
		{
			App->CL_Gizmos->Grid_Node->pitch(Ogre::Degree(pitchAmount), Ogre::Node::TS_PARENT);
			//App->CL_Gizmos->Hair_Node->pitch(Ogre::Degree(pitchAmount), Ogre::Node::TS_PARENT);
		}
		//App->CL_Ogre->OGL_Listener->RX = App->CL_Ogre->OGL_Listener->RX + (Pl_DeltaMouse * (mMoveSensitivityMouse / 1000) * 2);

		/*if (App->CL_Mesh_Mgr->World_Node)
		{
			App->CL_Mesh_Mgr->World_Node->pitch(Ogre::Degree(pitchAmount), Ogre::Node::TS_PARENT);
		}*/

		if (App->CL_Model->Model_Type == Enums::Model_Type_Ogre3D)
		{
			App->CL_Model->Imported_Ogre_Node->pitch(Ogre::Degree(pitchAmount), Ogre::Node::TS_PARENT);
		}

		SetCursorPos(App->CursorPosX, App->CursorPosY);
	}
}

// *************************************************************************
// *	Capture_RightMouse_Model:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Main_Listener::Capture_RightMouse_Model(void)
{
	GetCursorPos(&Mouse_point);

	New_Mouse_PointX = static_cast<int>(Mouse_point.x);
	New_Mouse_PointY = static_cast<int>(Mouse_point.y);

	// Handle horizontal movement [ Left Right ]
	long delta = New_Mouse_PointX - Saved_Mouse_Point_X;

	if (std::abs(delta) > 2) // Check if the movement is significant
	{
		Pl_DeltaMouse = static_cast<float>(std::abs(delta));
		mTranslateVector.x = (delta < 0 ? Pl_DeltaMouse : -Pl_DeltaMouse) * (mMoveSensitivityMouse / 1000);
		SetCursorPos(App->CursorPosX, App->CursorPosY);
	}

	// Handle vertical movement [ Up Down ]
	delta = Saved_Mouse_Point_Y - New_Mouse_PointY;

	if (std::abs(delta) > 2) // Check if the movement is significant
	{
		Pl_DeltaMouse = static_cast<float>(std::abs(delta));
		Ogre::Real rate = Pl_DeltaMouse * (mMoveSensitivityMouse / 1000);
		Ogre::Vector3 oldPos = mCamNode->getPosition();

		oldPos.y += (delta < 0 ? rate : -rate); // Adjust camera position based on mouse movement
		mCamNode->setPosition(oldPos);
		SetCursorPos(App->CursorPosX, App->CursorPosY);
	}
}

// *************************************************************************
// *			MoveCamera:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_Main_Listener::MoveCamera(void)
{
	mCamNode->yaw(mRotX, Ogre::Node::TS_PARENT);
	mCamNode->pitch(mRotY);
	mCamNode->translate(mTranslateVector, Ogre::Node::TS_LOCAL); // Position Relative
	Wheel = 0;
}
