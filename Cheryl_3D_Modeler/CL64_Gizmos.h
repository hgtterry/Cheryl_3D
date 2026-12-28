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
class CL64_Gizmos
{
public:

	CL64_Gizmos(void);
	~CL64_Gizmos(void);

	void Init_Gizmos(Ogre::SceneManager* m_SceneMgr);
	void Hair_Update(bool Create);
	void Enable_Hair(bool Enable);
	
	void Grid_Update(bool Create);
	void Reset_Grid();
	void Enable_Grid(bool Enable);

	void Reset_Grid_And_Hair();

	// Grid
	Ogre::ManualObject* Grid_Manual;
	Ogre::SceneNode* Grid_Node;

	bool flag_ShowGrid;
	bool flag_ShowDivisions;
	bool flag_Grid_Created;

	Ogre::ColourValue Grid_ColourMain;
	Ogre::ColourValue Grid_ColourDivision;

	int Grid_XAxis_min;
	int	Grid_XAxis_max;
	int Grid_YAxis_min;
	int	Grid_YAxis_max;
	int Grid_ZAxis_min;
	int	Grid_ZAxis_max;

	Ogre::Vector2 Grid_Division;
	Ogre::Vector3 Grid_Scale;

	Ogre::ManualObject* Hair_Manual;
	Ogre::SceneNode* Hair_Node;

	int Hair_Extend;
	Ogre::ColourValue Colour_HairX;
	Ogre::ColourValue Colour_HairZ;
	Ogre::ColourValue Colour_HairY;

private:
	Ogre::SceneManager* mSceneMgr;
};

