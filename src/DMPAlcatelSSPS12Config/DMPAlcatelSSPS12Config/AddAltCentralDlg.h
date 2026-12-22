#pragma once
#include "afxwin.h"


// CAddAltCentralDlg dialog

class CAddAltCentralDlg : public CDialog
{
	DECLARE_DYNAMIC(CAddAltCentralDlg)

public:
	CAddAltCentralDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAddAltCentralDlg();

// Dialog Data
	enum { IDD = IDD_CENTRAL_ADD_ALT_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CString m_strCentral;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	CEdit m_ctrlEditCentral;
};
