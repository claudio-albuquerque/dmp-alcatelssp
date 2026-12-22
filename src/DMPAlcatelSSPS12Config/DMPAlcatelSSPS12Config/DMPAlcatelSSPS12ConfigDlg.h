// DMPAlcatelSSPS12ConfigDlg.h : header file
//

#pragma once

#include ".\Shared\Source\LangControl.h"
#include ".\Shared\Source\KCSideBannerWnd.h"
#include ".\Shared\Source\IconComboBox.h"
#include "Resource.h"

#include "GeneralTabCtrl.h"

// CDMPAlcatelSSPS12ConfigDlg dialog
class CDMPAlcatelSSPS12ConfigDlg : public CDialog
{
// Construction
public:
	CDMPAlcatelSSPS12ConfigDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_DMPALCATELSSPS12CONFIG_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//virtual BOOL PreTranslateMessage( MSG* pMsg );
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

	CKCSideBannerWnd m_banner;

public:
	CGeneralTabCtrl m_GeneralTabCtrl;

	//////////////////////////////////////////////////////////////////////////
	int						m_nLangFlag;					// Lang // Flag
	CSmallIconComboBox		m_ctrlCombo_Flag;				// CComboBox m_ctrlCombo_Flag;	//CLargeIconComboBox m_ctrlCombo_Flag;

	CButton m_BtCtrlApply;

	afx_msg void OnTcnSelchangeCtrlGeneraltab(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnCbnSelchangeComboFlag();
	afx_msg void OnBnClickedApply();
	afx_msg void OnBnClickedOk();
	afx_msg void OnUpdateParams();

	//////////////////////////////////////////////////////////////////////////
	// Settings
	CLangControl				*m_pcLangControl;
	bool						m_bLangeChange;


private:
	void PreencherPageGeneral();
	//void PreencherToolTips();

	//protected:
	//	COXToolTipCtrl m_toolTip;

};

