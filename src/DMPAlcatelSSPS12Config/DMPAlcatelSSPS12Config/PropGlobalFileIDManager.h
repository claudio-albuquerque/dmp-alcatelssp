#if !defined(AFX_PROPGLOBALFILEIDMANAGER_H__D42AF523_0BE8_412C_AC9C_1DE826B0C023__INCLUDED_)
#define AFX_PROPGLOBALFILEIDMANAGER_H__D42AF523_0BE8_412C_AC9C_1DE826B0C023__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PFiles.h : header file
//

#include ".\Shared\ListCtrl\ListOptionsCtrl.h"
#include ".\Registry\Source\ReadParametersGlobalFileIDManager.h"

#include "afxwin.h"

/////////////////////////////////////////////////////////////////////////////
// CPropGlobalFileIDManager dialog
/////////////////////////////////////////////////////////////////////////////
class CPropGlobalFileIDManager : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropGlobalFileIDManager)

// Construction
public:
	CPropGlobalFileIDManager();
	~CPropGlobalFileIDManager();

// Dialog Data
	//{{AFX_DATA(CPropGlobalFileIDManager)
	enum { IDD = IDD_PROP_GLOBAL_FILEID_MANAGER };
	CString		m_strGlobalLastIDSP;
	CListOptionsCtrl m_cListTypeInstanceLastIDSP;
	CString m_strArray[MAXTYPEINSTANCES];
	CString		m_strDBConnectionHidePassword;
	//}}AFX_DATA

    CReadParametersGlobalFileIDManager				m_cRegParams;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropGlobalFileIDManager)
	public:
	virtual BOOL OnApply();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
	int m_nArray[MAXTYPEINSTANCES];

// Implementation
protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );

	// Generated message map functions
	//{{AFX_MSG(CPropGlobalFileIDManager)
	virtual BOOL OnInitDialog();
	afx_msg void OnUpdateParams();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()


private:
	void PreencherToolTips();

	void PreencherSourceList();
	void RetrieveSourceList();
	CString GetDBConnectionHidePassword(CString str_DBConnection_View_Password);

	CString m_strDBConnectionViewPassword;

protected:
	COXToolTipCtrl m_toolTip;


public:
	afx_msg void OnBnClickedSet();
	afx_msg void OnLvnItemchangingListTypeinstanceLastidSp(NMHDR *pNMHDR, LRESULT *pResult);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPGLOBALFILEIDMANAGER_H__D42AF523_0BE8_412C_AC9C_1DE826B0C023__INCLUDED_)
