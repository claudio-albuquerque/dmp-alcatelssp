// BannerPSheet.cpp : implementation file
//

#include "stdafx.h"
#include ".\..\..\DMPAlcatelSSPS12ConfigDlg.h"
#include "BannerPSheet.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBannerPSheet

IMPLEMENT_DYNAMIC(CBannerPSheet, CPropertySheet)

CBannerPSheet::CBannerPSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

CBannerPSheet::CBannerPSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
}

CBannerPSheet::~CBannerPSheet()
{
}


BEGIN_MESSAGE_MAP(CBannerPSheet, CPropertySheet)
	//{{AFX_MSG_MAP(CBannerPSheet)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBannerPSheet message handlers

int CBannerPSheet::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CPropertySheet::OnCreate(lpCreateStruct) == -1)
		return -1;
		
	return 0;
}

BOOL CBannerPSheet::OnInitDialog() 
{
	CPropertySheet::OnInitDialog();
	
	m_banner.Attach(this, KCSB_ATTACH_LEFT);

    m_banner.SetColBkg( GetSysColor( COLOR_3DFACE ) );
	m_banner.SetColBkg2( RGB(101,141,190) );
	m_banner.SetColEdge( RGB(0,0,0) );
	m_banner.SetIcon( AfxGetApp()->LoadIcon(IDR_MAINFRAME), KCSB_ICON_LEFT | KCSB_ICON_VCENTER );
	m_banner.SetTitle(TITLEBANNER);
	m_banner.SetCaption(CAPTIONBANNER);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
