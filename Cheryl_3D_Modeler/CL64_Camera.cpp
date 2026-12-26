/*
Copyright (c) 2024 - 2027 HGT_Software W.T.Flanigan H.C.Flanigan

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
#include "CL64_Camera.h"

CL64_Camera::CL64_Camera(void)
{
	m_CamNode = nullptr;
}

CL64_Camera::~CL64_Camera(void)
{
}

// *************************************************************************
// *			Reset_Camera:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Camera::Reset_Camera(float x, float y, float z)
{
	if (m_CamNode)
	{
		m_CamNode->setOrientation(Ogre::Quaternion::IDENTITY);
		m_CamNode->setPosition(Ogre::Vector3(x, y, z));
		m_CamNode->lookAt(Ogre::Vector3(0, 0, 0), Ogre::Node::TS_WORLD);
	}
}

// *************************************************************************
// *		Reset_View_and_Zoom:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Camera::Reset_View_and_Zoom(void)
{
	Ogre::Vector3 cameraPosition;

	Reset_Camera(0, 5, 35);
	App->CL_Gizmos->Reset_Grid();
	App->CL_Model->Reset_Model();

	App->CL_Ogre->Listener_OGL->RX = 0;
	App->CL_Ogre->Listener_OGL->RZ = 0;

	// Calculate the center of the bounding box
	const auto& boundingBox = App->CL_Model->Imported_Ogre_Ent->getBoundingBox();
	float centerY = (boundingBox.getMaximum().y + boundingBox.getMinimum().y) * 0.5f;
	cameraPosition = Ogre::Vector3(0.0f, centerY, 0.0f);
	App->CL_Ogre->Main_Camera_Node->setPosition(cameraPosition + Ogre::Vector3(0, 0, App->CL_Model->Imported_Ogre_Ent->getBoundingRadius() * 2.8f));

	App->CL_Ogre->Main_Camera_Node->setOrientation(Ogre::Quaternion::IDENTITY);
}
