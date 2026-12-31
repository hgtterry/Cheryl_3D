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
#include "CL64_Gizmos.h"

CL64_Gizmos::CL64_Gizmos(void)
{
	mSceneMgr = nullptr;

	// Grid
	Grid_Manual = nullptr;
	Grid_Node = nullptr;

	flag_ShowGrid = true;
	flag_ShowDivisions = true;
	flag_Grid_Created = false;

	Grid_YAxis_min = -8;
	Grid_YAxis_max = 8;
	Grid_ZAxis_min = -8;
	Grid_ZAxis_max = 8;
	Grid_XAxis_min = -8;
	Grid_XAxis_max = 8;

	Grid_Division = (Ogre::Vector2(2, 2));
	Grid_Scale = (Ogre::Vector3(4, 4, 4));

	Grid_ColourMain = Ogre::ColourValue(0.7, 0.7, 0, 0.6);
	Grid_ColourDivision = Ogre::ColourValue(1, 1, 1, 0.4);

	// Cross Hair
	Hair_Manual = nullptr;
	Hair_Node = nullptr;

	Hair_Extend = 8;
	Colour_HairX = Ogre::ColourValue(0, 0, 1, 1);
	Colour_HairZ = Ogre::ColourValue(1, 0, 0, 1);
	Colour_HairY = Ogre::ColourValue(0, 1, 0, 1);

}

CL64_Gizmos::~CL64_Gizmos(void)
{
}

// *************************************************************************
// *	  		Init_Gizmos:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_Gizmos::Init_Gizmos(Ogre::SceneManager* m_SceneMgr)
{
	mSceneMgr = m_SceneMgr;

	Grid_Update(true);
	flag_Grid_Created = true;

	Hair_Update(true);

	/*Face_Update(true);
	MarkerBox_Setup();
	Load_PickSight();
	Load_Crosshair();
	Load_All_Axis();*/
}

// *************************************************************************
// *	  		Grid_Update:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_Gizmos::Grid_Update(bool Create)
{
	if (Create == true)
	{
		Grid_Manual = mSceneMgr->createManualObject("Grid_Manual");
	}

	Grid_Manual->clear();
	Grid_Manual->begin("Template/Alpha_Blend_GD64", Ogre::RenderOperation::OT_LINE_LIST, "App_Resource_Group");

	if (flag_ShowGrid == true)
	{
		float r = 0;

		for (int x = Grid_XAxis_min; x <= Grid_XAxis_max; ++x)
		{
			Grid_Manual->position(x, 0, Grid_ZAxis_min);
			Grid_Manual->colour(Grid_ColourMain);
			Grid_Manual->position(x, 0, Grid_ZAxis_max);
			Grid_Manual->colour(Grid_ColourMain);

			if (x < Grid_XAxis_max && flag_ShowDivisions == true)
			{
				for (int d = 0; d < Grid_Division.x; ++d)
				{
					r = x + (1.0 / Ogre::Real(Grid_Division.x)) * Ogre::Real(d);
					Grid_Manual->position(r, 0, Grid_ZAxis_min);
					Grid_Manual->colour(Grid_ColourDivision);
					Grid_Manual->position(r, 0, Grid_ZAxis_max);
					Grid_Manual->colour(Grid_ColourDivision);
				}
			}
		}

		for (int z = Grid_ZAxis_min; z <= Grid_ZAxis_max; ++z)
		{
			Grid_Manual->position(Ogre::Vector3(Grid_XAxis_min, 0, z));
			Grid_Manual->colour(Grid_ColourMain);
			Grid_Manual->position(Ogre::Vector3(Grid_XAxis_max, 0, z));
			Grid_Manual->colour(Grid_ColourMain);

			if (z < Grid_ZAxis_max && flag_ShowDivisions == true)
			{
				for (int d = 1; d < Grid_Division.y; ++d)
				{
					r = z + (1.0 / Ogre::Real(Grid_Division.y)) * Ogre::Real(d);
					Grid_Manual->position(Grid_XAxis_min, 0, r);
					Grid_Manual->colour(Grid_ColourDivision);
					Grid_Manual->position(Grid_XAxis_max, 0, r);
					Grid_Manual->colour(Grid_ColourDivision);
				}
			}
		}
	}

	Grid_Manual->end();

	if (Create == true)
	{
		Grid_Node = mSceneMgr->getRootSceneNode()->createChildSceneNode();
		Grid_Node->attachObject(Grid_Manual);
	}

	Grid_Node->setPosition(0, 0, 0);
	Grid_Node->setVisible(true);
	Grid_Node->setScale(Grid_Scale.x, Grid_Scale.y, Grid_Scale.z);
}

// *************************************************************************
// *	  		Reset_Grid:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_Gizmos::Reset_Grid()
{
	Grid_Node->setPosition(0, 0, 0);
	Grid_Node->resetOrientation();
}

// *************************************************************************
// *			Enable_Grid:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_Gizmos::Enable_Grid(bool Enable)
{
	Grid_Node->setVisible(Enable);
}

// *************************************************************************
// *	  		Hair_Update:- Terry and Hazel Flanigan 2025				   *
// *************************************************************************
void CL64_Gizmos::Hair_Update(bool Create)
{
	if (Create == 1)
	{
		Hair_Manual = mSceneMgr->createManualObject("Hair_Manual");
	}

	Hair_Manual->clear();


	Hair_Manual->begin("Template/Alpha_Blend_GD64", Ogre::RenderOperation::OT_LINE_LIST, "App_Resource_Group");

	// X Axis
	Hair_Manual->position(Ogre::Vector3(Grid_YAxis_min - Hair_Extend, 0, 0));
	Hair_Manual->colour(Colour_HairX);
	Hair_Manual->position(Ogre::Vector3(Grid_YAxis_max + Hair_Extend, 0, 0));
	Hair_Manual->colour(Colour_HairX);
	// Y Axis
	Hair_Manual->position(Ogre::Vector3(0, Grid_YAxis_min - Hair_Extend, 0));
	Hair_Manual->colour(Colour_HairY);
	Hair_Manual->position(Ogre::Vector3(0, Grid_YAxis_max + Hair_Extend, 0));
	Hair_Manual->colour(Colour_HairY);
	// Z Axis
	Hair_Manual->position(Ogre::Vector3(0, 0, Grid_ZAxis_min - Hair_Extend));
	Hair_Manual->colour(Colour_HairZ);
	Hair_Manual->position(Ogre::Vector3(0, 0, Grid_ZAxis_max + Hair_Extend));
	Hair_Manual->colour(Colour_HairZ);

	Hair_Manual->end();

	if (Create == 1)
	{
		Hair_Node = mSceneMgr->getRootSceneNode()->createChildSceneNode();
		Hair_Node->attachObject(Hair_Manual);
	}

	Hair_Node->setPosition(0, 0, 0);
	Hair_Node->setVisible(true);
	Hair_Node->setScale(Grid_Scale.x, Grid_Scale.y, Grid_Scale.z);
}

// *************************************************************************
// *	  	Enable_Grid_And_Hair:- Terry and Hazel Flanigan 2025		   *
// *************************************************************************
void CL64_Gizmos::Enable_Hair(bool Enable)
{
	Hair_Node->setVisible(Enable);
}

// *************************************************************************
// *	  	Reset_Grid_And_Hair:- Terry and Hazel Flanigan 2025			   *
// *************************************************************************
void CL64_Gizmos::Reset_Grid_And_Hair()
{
	Grid_Node->setPosition(0, 0, 0);
	Hair_Node->setPosition(0, 0, 0);
	Grid_Node->setOrientation(Ogre::Quaternion::IDENTITY);
	Hair_Node->setOrientation(Ogre::Quaternion::IDENTITY);
}

