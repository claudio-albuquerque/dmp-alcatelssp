// PropPerfMon.cpp : implementation file
//

#include "stdafx.h"
#include "DMPAlcatelSSPS12Config.h"
#include "PropPerfMon.h"


// CPropPerfMon dialog

IMPLEMENT_DYNAMIC(CPropPerfMon, CPropertyPage)

CPropPerfMon::CPropPerfMon()
	: CPropertyPage(CPropPerfMon::IDD)
{

}

CPropPerfMon::~CPropPerfMon()
{
}

void CPropPerfMon::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRAFICO_ALL, m_ctrlGrafico_All);
}


BEGIN_MESSAGE_MAP(CPropPerfMon, CPropertyPage)
END_MESSAGE_MAP()


// CPropPerfMon message handlers
BOOL CPropPerfMon::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);

	return CPropertyPage::PreTranslateMessage(pMsg);
}


BOOL CPropPerfMon::OnInitDialog()
{
	CDialog::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	UpdateData(FALSE);		// Update dos Dados

	return TRUE;  // return TRUE  unless you set the focus to a control
}


void CPropPerfMon::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	// Tooltips
	m_toolTip.AddTool( GetDlgItem(IDC_GRAFICO_ALL), IDS_IDC_GRAFICO_ALL);

}