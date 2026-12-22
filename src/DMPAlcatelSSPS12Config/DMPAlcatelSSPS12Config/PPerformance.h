#if !defined(AFX_PPERFORMANCE_H__54621281_86CF_42AC_806A_5BCC7B0ADB6B__INCLUDED_)
#define AFX_PPERFORMANCE_H__54621281_86CF_42AC_806A_5BCC7B0ADB6B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PPerformance.h : header file
//

#include ".\Registry\Source\ReadParametersInstanceGeneral.h"
#include "afxwin.h"
#include "grafico.h"
/////////////////////////////////////////////////////////////////////////////
// CPPerformance dialog

class CPPerformance : public CPropertyPage
{
	DECLARE_DYNCREATE(CPPerformance)

// Construction
public:
	CPPerformance();
	~CPPerformance();

// Dialog Data
	//{{AFX_DATA(CPPerformance)
	enum { IDD = IDD_PROPPERFORMANCE };
	DWORD m_dwNumThreads_Interpreter;
	DWORD m_dwNumThreads_BD;
	CGrafico m_ctrlGrafico;
    //}}AFX_DATA

	CReadParametersInstanceGeneral *m_pcRegParamsInstancia;			// parametros gerais da instancia -> Todos os outros para além do SCHEDULE
	

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPPerformance)
	public:
	virtual BOOL OnApply();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );

	// Generated message map functions
	//{{AFX_MSG(CPPerformance)
	virtual BOOL OnInitDialog();
	afx_msg void OnUpdateParams();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	


public:
	afx_msg void OnBnClickedRadioCdrGlobal();
	afx_msg void OnBnClickedRadioCdrProcessador();
	afx_msg void OnBnClickedRadioBdGlobal();
	afx_msg void OnBnClickedRadioBdProcessador();

private:
	void PreencherToolTips();


protected:
	COXToolTipCtrl m_toolTip;

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PPERFORMANCE_H__54621281_86CF_42AC_806A_5BCC7B0ADB6B__INCLUDED_)
