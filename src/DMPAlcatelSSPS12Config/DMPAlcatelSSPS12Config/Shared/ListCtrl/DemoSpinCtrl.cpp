#include "stdafx.h"
#include "ListOptionsCtrl.h"
#include "DemoSpinCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CDemoSpin, CListOptionsSpinCtrl)

BEGIN_MESSAGE_MAP(CDemoSpin, CListOptionsSpinCtrl)
	ON_WM_CREATE()
END_MESSAGE_MAP()

int CDemoSpin::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
  //Let the base class do its thing
	if (CListOptionsSpinCtrl::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	return 0;
}
