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

#pragma once

using namespace Ogre;

class CL64_Main_Listener : public FrameListener
{
public:
	CL64_Main_Listener();
	~CL64_Main_Listener();

	Ogre::SceneNode* mCamNode;

	Vector3	mTranslateVector;

	long Saved_Mouse_Point_X;
	long Saved_Mouse_Point_Y;

	int	Wheel;

	float mMoveScale;
	float mMoveSensitivity;

	bool flag_LeftMouseDown;
	bool flag_RightMouseDown;

	bool flag_StopOgre;
	bool flag_Run_Imgui;

private:
	bool frameStarted(const FrameEvent& evt);
	bool frameEnded(const FrameEvent& evt);
	bool frameRenderingQueued(const FrameEvent& evt);

	void Camera_Mode_Model(float DeltaTime);
	void Capture_LeftMouse_Model(void);
	void Capture_RightMouse_Model(void);

	void MoveCamera(void);

	Radian		mRotX;
	Radian		mRotY;

	float mMoveSensitivityMouse;

	POINT Mouse_point;
	int	New_Mouse_PointX;
	int	New_Mouse_PointY;

	float Pl_DeltaMouse;
};

