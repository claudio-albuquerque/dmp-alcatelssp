// DMPAlcatelSSPS12Config.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CDMPAlcatelSSPS12ConfigApp:
// See DMPAlcatelSSPS12Config.cpp for the implementation of this class
//

class CDMPAlcatelSSPS12ConfigApp : public CWinApp
{
public:
	CDMPAlcatelSSPS12ConfigApp();

// Overrides
	public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CDMPAlcatelSSPS12ConfigApp theApp;