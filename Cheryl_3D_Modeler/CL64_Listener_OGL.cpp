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
#include "CL64_Listener_OGL.h"

CL64_Listener_OGL::CL64_Listener_OGL(void)
{
	RX = 0;
	RZ = 0;

	flag_Render_Groups = false;
}

CL64_Listener_OGL::~CL64_Listener_OGL(void)
{
}

// *************************************************************************
// *			renderQueueStarted:- Terry and Hazel Flanigan 2025		   *
// *************************************************************************
void CL64_Listener_OGL::renderQueueStarted(Ogre::uint8 queueGroupId, const Ogre::String& invocation, bool& skipThisInvocation)
{
}

// *************************************************************************
// *			renderQueueEnded:- Terry and Hazel Flanigan 2025		   *
// *************************************************************************
void CL64_Listener_OGL::renderQueueEnded(Ogre::uint8 queueGroupId, const Ogre::String& invocation, bool& repeatThisInvocation)
{
	/*if (App->CL_Editor_Control->flag_Scene_Game_Running == true)
	{
		return;
	}*/

	if (queueGroupId != Ogre::RENDER_QUEUE_MAIN)
	{
		return;
	}

	PreRender();

	Render_Loop();

	PostRender();
}

// *************************************************************************
// *				PreRender:- Terry and Hazel Flanigan 2024			   *
// *************************************************************************
void CL64_Listener_OGL::PreRender()
{
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity(); //Texture addressing should start out as direct.

	Ogre::RenderSystem* renderSystem = App->CL_Ogre->manObj->_getManager()->getDestinationRenderSystem();
	Ogre::Node* parentNode = App->CL_Ogre->manObj->getParentNode();

#pragma warning(disable : 4996) // Nightmare why

	renderSystem->_setWorldMatrix(parentNode->_getFullTransform());
	renderSystem->_setWorldMatrix(parentNode->_getFullTransform());
	renderSystem->_setViewMatrix(App->CL_Ogre->mCamera->getViewMatrix());
	renderSystem->_setProjectionMatrix(App->CL_Ogre->mCamera->getProjectionMatrixWithRSDepth());

	static Ogre::Pass* clearPass = NULL;
	if (!clearPass)
	{
		Ogre::MaterialPtr clearMat = Ogre::MaterialManager::getSingleton().getByName("BaseWhite");
		clearPass = clearMat->getTechnique(0)->getPass(0);
	}

	//Set a clear pass to give the renderer a clear renderstate
	App->CL_Ogre->mSceneMgr->_setPass(clearPass, true);

	// save attribs
	glPushAttrib(GL_ALL_ATTRIB_BITS);
}

// *************************************************************************
// *				PostRender:- Terry and Hazel Flanigan 2024			   *
// *************************************************************************
void CL64_Listener_OGL::PostRender()
{
	// restore original state
	glPopAttrib();

	// restore matrices
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();
}

// *************************************************************************
// *				Render_Loop:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Listener_OGL::Render_Loop()
{
	//HGLRC  test = wglGetCurrentContext();
	//wglDeleteContext(test);

	GLboolean depthTestEnabled = glIsEnabled(GL_DEPTH_TEST);
	glDisable(GL_DEPTH_TEST);
	GLboolean stencilTestEnabled = glIsEnabled(GL_STENCIL_TEST);
	glDisable(GL_STENCIL_TEST);

	//glDisable(GL_CULL_FACE);

	//if (Light_Activated == 0)
	{
		glDisable(GL_LIGHTING);
	}
	/*else
	{
		glEnable(GL_LIGHTING);

		GLfloat ambientLightFull[] = { 0.2f, 0.2f, 0.2f, 1.0f };

		glLightModelfv(GL_LIGHT_MODEL_AMBIENT,
			ambientLightFull);
		glEnable(GL_LIGHT0);
	}*/

	//glColor3f(0.8f, 0.8f, 0.8f);
	glColor3f(0.0f, 1.0f, 0.0f);
	Translate();

	if (flag_Render_Groups == true)
	{
		glLineWidth(2);
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		Mesh_Groups_Faces();
	}

	/*if (Render_Mode == Enums::Render_Brushes && flag_Render_Brushes == 1)
	{
		glColor4f(0.0f, 1.0f, 0.0f, 0.8f);
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		Brushes_Render_Faces();
	}*/

	// ---------------------- Selected Brush
	//if (flag_Show_Selected_Brush == 1)
	//{
	//	glColor3f(0.0f, 1, 1);
	//	glLineWidth(1);

	//	int BC = App->CL_X_Brush->Get_Brush_Count();
	//	if (BC > 0)
	//	{
	//		glDisable(GL_CULL_FACE);
	//		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	//		//Render_Selected_Brush();
	//		Render_Brush(App->CL_Doc->CurBrush);
	//	}
	//}

	// ---------------------- Selected Face
	/*if (flag_Show_Selected_Face == 1)
	{
		glDisable(GL_CULL_FACE);
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		glLineWidth(5);
		Render_Selected_Face();
	}*/

	//----------------------------------------------------------------------------- 
	// 

	//---------------------- Textured
	/*if (App->CL_Model->flag_Model_Loaded == true && flag_ShowTextured == true)
	{
		glEnable(GL_DEPTH_TEST);
		glShadeModel(GL_SMOOTH);

		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		MeshData_Render_Textures();
	}*/

	// ---------------------- Mesh Material Faces
	/*if (App->CL_Model->flag_Model_Loaded == true && flag_Show_Material_Faces == true)
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		MeshData_Render_Material_Faces();
	}*/

	// ---------------------- Mesh
	/*if (App->CL_Model->flag_Model_Loaded == true && flag_ShowFaces == true)
	{
		glLineWidth(1);

		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		MeshData_Render_Faces();
	}*/

	// ---------------------- Points
	/*if (App->CL_Model->flag_Model_Loaded == 1 && flag_ShowPoints == true)
	{
		MeshData_Render_Points();
	}*/

	// ---------------------- Normals
	/*if (App->CL_Model->flag_Model_Loaded == true && flag_ShowNormals == true)
	{
		MeshData_Render_Normals();
	}*/

	// ---------------------- Bounding Box
	/*if (App->CL_Model->flag_Model_Loaded && flag_ShowBoundingBox == true)
	{
		MeshData_Render_BoundingBox();
	}*/

	// ---------------------- Bones
	/*if (App->CL_Model->flag_Model_Loaded == true && flag_ShowBones == true)
	{
		MeshData_RenderBones();
	}*/

	// ---------------------- Crosshair
	/*if (flag_Show_Bone_Crosshair == true)
	{
		RenderCrossHair();
	}*/

	if (depthTestEnabled)
	{
		glEnable(GL_DEPTH_TEST);
	}
	if (stencilTestEnabled)
	{
		glEnable(GL_STENCIL_TEST);
	}
}

// *************************************************************************
// *				Translate:- Terry and Hazel Flanigan 2024			   *
// *************************************************************************
void CL64_Listener_OGL::Translate(void)
{
	glRotatef(RX, 1.0, 0.0, 0.0); // Rotations of the object 

	glRotatef(RZ, 0.0, 1.0, 0.0);
	glRotatef(0.0, 0.0, 0.0, 1.0);
}

// *************************************************************************
// *		Groups_Render_Faces:- Terry and Hazel Flanigan 2026		 	   *
// *************************************************************************
void CL64_Listener_OGL::Mesh_Groups_Faces(void)
{
	int Count = 0;
	int GroupCount = App->CL_Model->GroupCount;

	/*if (flag_Just_Face == 1)
	{
		Groups_Faces_Parts(App->CL_Picking->m_SubMesh);
	}
	else*/
	{
		Count = 0;
		while (Count < GroupCount)
		{
			Mesh_Group_Faces_Parts(Count);
			Count++;
		}
	}

}

// *************************************************************************
// *		Mesh_Groups_Faces_Parts:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Listener_OGL::Mesh_Group_Faces_Parts(int Count)
{
	int FaceCount = 0;
	int A = 0;
	int B = 0;
	int C = 0;
	
	while (FaceCount < App->CL_Mesh->Mesh_Group[Count]->GroupFaceCount)
	{
		A = App->CL_Mesh->Mesh_Group[Count]->Face_Data[FaceCount].a;
		B = App->CL_Mesh->Mesh_Group[Count]->Face_Data[FaceCount].b;
		C = App->CL_Mesh->Mesh_Group[Count]->Face_Data[FaceCount].c;

		glBegin(GL_POLYGON);

		//-----------------------------------------------

		glVertex3fv(&App->CL_Mesh->Mesh_Group[Count]->vertex_Data[A].x);
		glVertex3fv(&App->CL_Mesh->Mesh_Group[Count]->vertex_Data[B].x);
		glVertex3fv(&App->CL_Mesh->Mesh_Group[Count]->vertex_Data[C].x);

		FaceCount++;

		//-----------------------------------------------

		glEnd();
	}
}
