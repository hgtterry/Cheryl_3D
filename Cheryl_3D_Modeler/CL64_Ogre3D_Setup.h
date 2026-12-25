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

#include "OgreImGuiOverlay.h"
#include <OgreImGuiInputListener.h>
#include "OgreTrays.h"
#include "SdkSample.h"
#include "CL64_Main_Listener.h"
#include "CL64_Listener_OGL.h"

using namespace Ogre;
using namespace OgreBites;

class CL64_Ogre3D_Setup : public SdkSample, public RenderTargetListener
{
public:
	CL64_Ogre3D_Setup(void);
	~CL64_Ogre3D_Setup(void);

	void Init_3D(void);
	void RenderFrame(int How_Many);
	bool Render_Loop_3D(void);

	Ogre::String mResourcePath;

	Ogre::String App_Resource_Group;		// App Resource Group

	Ogre::Root* mRoot;
	Ogre::RenderWindow* mWindow;
	Ogre::SceneManager* mSceneMgr;
	Ogre::Camera* mCamera;
	Ogre::SceneNode* Main_Camera_Node;

	Ogre::ManualObject* manObj;
	Ogre::SceneNode* ModelNode;

	Ogre::OverlaySystem* mOverlaySystem;
	Ogre::Viewport* vp;

	CL64_Main_Listener* Main_Listener;
	CL64_Listener_OGL* Listener_OGL;

	int FPSLock; // FPS Lock Setable (60 FPS Default)

	HWND RenderHwnd;

private:
	void Initialize_3D_Components();

	void Init_CreateRoot(void);
	void Init_Load_Resources();
	void Init_Configure(void);
	void Init_ChooseSceneManager(void);
	void Init_CreateCamera(void);
	void Init_CreateViewports(void);
	void Init_Resources(void);
	void Init_CreateFrameListener(void);
	void ReverseBackSlash(char* buf);

	char Return_Chr[MAX_PATH];

	Ogre::Timer FPStimer;
};

