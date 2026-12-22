// GeneralTabCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "GeneralTabCtrl.h"

#include "PropConfig.h"
#include "PropGlobalFileIDManager.h"
#include "PropCache.h"
#include "PropNumberingPlan.h"
#include "PropPerfMon.h"


// CGeneralTabCtrl

IMPLEMENT_DYNAMIC(CGeneralTabCtrl, CTabCtrl)
CGeneralTabCtrl::CGeneralTabCtrl()
{
	m_pTabs[0]=new CPropConfig;								// Tab nº1 -> Config
	m_pTabs[1]=new CPropGlobalFileIDManager;				// Tab nº2 -> GlobalFileIDManager
	m_pTabs[2]=new CPropCache;								// Tab nº3 -> Cache
	m_pTabs[3]=new CPropNumberingPlan;						// Tab nº4 -> NumberingPlan
	m_pTabs[4]=new CPropPerfMon;							// Tab nº5 -> Perfmon
}

CGeneralTabCtrl::~CGeneralTabCtrl()
{
	// Eliminar as Paginas/Tabs
	for(int nCount=0; nCount < NUMBER_OF_PAGES; nCount++){
		delete m_pTabs[nCount];
	}
}


BEGIN_MESSAGE_MAP(CGeneralTabCtrl, CTabCtrl)
	ON_NOTIFY(TCN_SELCHANGE, IDC_CTRL_GENERALTAB, OnTcnSelchangeTab1)
END_MESSAGE_MAP()



void CGeneralTabCtrl::Init()
{
	m_pTabs[0]->Create(IDD_PROP_CONFIG, GetParent());
	m_pTabs[1]->Create(IDD_PROP_GLOBAL_FILEID_MANAGER, GetParent());
	m_pTabs[2]->Create(IDD_PROP_CACHE, GetParent());
	m_pTabs[3]->Create(IDD_PROP_NUMBERINGPLAN, GetParent());
	m_pTabs[4]->Create(IDD_PROP_PERFMON, GetParent());

	m_pTabs[0]->ShowWindow(SW_SHOW);
	m_pTabs[1]->ShowWindow(SW_HIDE);
	m_pTabs[2]->ShowWindow(SW_HIDE);
	m_pTabs[3]->ShowWindow(SW_HIDE);
	m_pTabs[4]->ShowWindow(SW_HIDE);
}


//////////////////////////////////////////////////////////////////////////
// CGeneralTabCtrl message handlers
//////////////////////////////////////////////////////////////////////////

void CGeneralTabCtrl::OnTcnSelchangeTab1(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here

	ActivateTabDialogs();

	*pResult = 0;
}


void CGeneralTabCtrl::ActivateTabDialogs()
{
	int nSel = GetCurSel();
	if(m_pTabs[nSel]->m_hWnd)
		m_pTabs[nSel]->ShowWindow(SW_HIDE);

	CRect l_rectClient;
	CRect l_rectWnd;

	GetClientRect(l_rectClient);
	AdjustRect(FALSE,l_rectClient);
	GetWindowRect(l_rectWnd);
	GetParent()->ScreenToClient(l_rectWnd);
	l_rectClient.OffsetRect(l_rectWnd.left,l_rectWnd.top);
	for(int nCount=0; nCount < NUMBER_OF_PAGES; nCount++){
		m_pTabs[nCount]->SetWindowPos(&wndTop, l_rectClient.left,l_rectClient.top,l_rectClient.Width(),l_rectClient.Height(),SWP_HIDEWINDOW);
	}
	m_pTabs[nSel]->SetWindowPos(&wndTop,l_rectClient.left,l_rectClient.top,l_rectClient.Width(),l_rectClient.Height(),SWP_SHOWWINDOW);

	m_pTabs[nSel]->ShowWindow(SW_SHOW);
}

void CGeneralTabCtrl::ApplyToAll()
{
	// Percorrer as Paginas/Tabs
	for(int nCount=0; nCount < NUMBER_OF_PAGES; nCount++){
		m_pTabs[nCount]->OnApply();
	}
}