#pragma once

#include ".\Registry\Source\ReadParametersNumberingPlan.h"
#include "Resource.h"
#include "afxwin.h"

// CPropNumberingPlan dialog

class CPropNumberingPlan : public CPropertyPage
{
	DECLARE_DYNAMIC(CPropNumberingPlan)

public:
	CPropNumberingPlan();
	virtual ~CPropNumberingPlan();

// Dialog Data
	enum { IDD = IDD_PROP_NUMBERINGPLAN };

protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnApply();
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
	
	int CBAddStringAndData(CWnd* pDlg, int nIDC, LPCTSTR pszString, DWORD dwItemData);

public:
	//
	int			m_nNumberingPlan_Country;		//CString	m_strNumberingPlan_Country;
	CString		m_strNumberingPlan_Operator;
	CString		m_strNumberingPlan_Local_Size;
	CString		m_strNumberingPlan_Example;
	CString		m_strSwitch_MIN_Size;

	//
	CComboBox	m_ctrlNumberingPlan_Country;
	CEdit		m_ctrlNumberingPlan_Operator;


	// Variaveis da "Page" NumberingPlan
	CReadParametersNumberingPlan			m_cRegParamsNumberingPlan;

	//
	afx_msg void OnNumberingPlanCountry();
	afx_msg void OnNumberingPlanOperator();
	afx_msg void OnNumberingPlanLocalSize();
	afx_msg void OnSwitch_MIN_Size();

	afx_msg void OnEnKillfocusNumberingplanLocalsize();
	afx_msg void OnUpdateParams();

private:
	void PreencherToolTips();
	void UpdateExample();


protected:
	COXToolTipCtrl m_toolTip;
	
};
