#if !defined(AFX_BANNERPSHEET_H__D588FE7E_6727_4B3F_B4B8_3868A198AB5E__INCLUDED_)
#define AFX_BANNERPSHEET_H__D588FE7E_6727_4B3F_B4B8_3868A198AB5E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BannerPSheet.h : header file
//
#include "KCSideBannerWnd.h"
/////////////////////////////////////////////////////////////////////////////
// CBannerPSheet


class CBannerPSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CBannerPSheet)

// Construction
public:
    CBannerPSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CBannerPSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBannerPSheet)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CBannerPSheet();

	// Generated message map functions
protected:
	//{{AFX_MSG(CBannerPSheet)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

    CKCSideBannerWnd m_banner;
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BANNERPSHEET_H__D588FE7E_6727_4B3F_B4B8_3868A198AB5E__INCLUDED_)
