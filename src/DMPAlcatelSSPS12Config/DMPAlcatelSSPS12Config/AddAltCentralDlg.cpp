// AddAltCentralDlg.cpp : implementation file
//

#include "stdafx.h"
#include "DMPAlcatelSSPS12ConfigDlg.h"
#include "AddAltCentralDlg.h"
#include ".\addaltcentraldlg.h"


// CAddAltCentralDlg dialog

IMPLEMENT_DYNAMIC(CAddAltCentralDlg, CDialog)
CAddAltCentralDlg::CAddAltCentralDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAddAltCentralDlg::IDD, pParent)
	, m_strCentral(_T(""))
{
}

CAddAltCentralDlg::~CAddAltCentralDlg()
{
}

void CAddAltCentralDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDITCENTRAL, m_strCentral);
	DDX_Control(pDX, IDC_EDITCENTRAL, m_ctrlEditCentral);
}


BEGIN_MESSAGE_MAP(CAddAltCentralDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CAddAltCentralDlg message handlers

BOOL CAddAltCentralDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  Add extra initialization here

	// Update dos Dados
	UpdateData(FALSE);

	m_ctrlEditCentral.SetSel(0,-1,TRUE);

	this->SetWindowText(TITLEBANNER);		// Titulo do Dialogo

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CAddAltCentralDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here

	// Update dos Dados
	UpdateData(TRUE);

	OnOK();
}
