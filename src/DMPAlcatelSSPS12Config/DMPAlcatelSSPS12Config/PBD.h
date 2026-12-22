#if !defined(AFX_PBD_H__54621281_86CF_42AC_806A_5BCC7B0ADB6B__INCLUDED_)
#define AFX_PBD_H__54621281_86CF_42AC_806A_5BCC7B0ADB6B__INCLUDED_


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PBD.h : header file
//


#include ".\Shared\ListCtrl\ListOptionsCtrl.h"
#include ".\Registry\Source\ReadParametersGlobalFileIDManager.h"
#include ".\Registry\Source\ReadParametersInstanceGeneral.h"
#include ".\Registry\Source\ReadParametersBD.h"

#include "afxwin.h"


/////////////////////////////////////////////////////////////////////////////
// CPBD dialog
/////////////////////////////////////////////////////////////////////////////
class CPBD : public CPropertyPage
{
	DECLARE_DYNCREATE(CPBD)

// Construction
public:
	CPBD();
	~CPBD();

// Dialog Data
	//{{AFX_DATA(CPBD)
	enum { IDD = IDD_PROPBD };
	DWORD m_dwSchedule;

	CString m_strDBConnectionHidePasswordSP;	
	int m_nFileIDManagerType;
	CString	m_strGetLastIDSP;
	BOOL m_BFinalizerSP;
	CString m_strFinalizerSP;
	DWORD   m_dwCommitLimit;
	DWORD   m_dwRetrySleepTime;
	DWORD   m_dwNumberOfRetries;

	CString m_strDBConnectionHidePasswordTABLES;
	CListOptionsCtrl m_cListUploadTables;
	vecCString m_vetstrArray;
    //}}AFX_DATA

	CReadParametersGlobalFileIDManager	*m_pcRegGlobalFileIDManager;		// GlobalFileIDManager
	CReadParametersInstanceGeneral		*m_pcRegParamsInstancia;			// parametros gerais da instancia -> Para o SCHEDULE
    CReadParametersBD					*m_pcRegParams;						// parametros da BD
	

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPBD)
	public:
	virtual BOOL OnApply();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
	vecINT m_vetnArray;

// Implementation
protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );

	// Generated message map functions
	//{{AFX_MSG(CPBD)
	virtual BOOL OnInitDialog();
	afx_msg void OnUpdateParams();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	


public:
	CButton m_CtrlChkSchedule;
	CEdit m_CtrlEditSchedule;
	CEdit m_CtrlEditGetLastIDSP;
	CEdit m_CtrlEditFinalizerSP;

	afx_msg void OnBnClickedCheckSchedule();
	afx_msg void OnEnKillfocusSchedule();
	afx_msg void OnBnClickedCheckFinalizersp();
	afx_msg void OnEnKillfocusDbFinalizersp();
	afx_msg void OnBnClickedSetSPs();
	afx_msg void OnBnClickedSetTables();
	afx_msg void OnLvnItemchangingListUploadTables(NMHDR *pNMHDR, LRESULT *pResult);

	bool Init(CString str_Tipo_Instancia);



private:
	void PreencherToolTips();
	void OnUpdateIDC_COMBO_FILEIDMANAGERTYPE();
	CString GetDBConnectionHidePassword(CString str_DBConnection_View_Password);
	void PreencherSourceList();
	void RetrieveSourceList();

	CString m_strDBConnectionViewPasswordSP;
	CString m_strDBConnectionViewPasswordTABLES;
	vecSTRUCTCAPKEYVALUE	m_vetUploadTables;
	CString m_strTipoInstancia;

protected:
	COXToolTipCtrl m_toolTip;

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PBD_H__54621281_86CF_42AC_806A_5BCC7B0ADB6B__INCLUDED_)
