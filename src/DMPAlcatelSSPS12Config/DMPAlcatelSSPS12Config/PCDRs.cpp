// PCDRs.cpp : implementation file
//

#include "stdafx.h"
#include "PCDRs.h"
#include ".\pcdrs.h"


// CPCDRs dialog

IMPLEMENT_DYNAMIC(CPCDRs, CPropertyPage)
CPCDRs::CPCDRs()
	: CPropertyPage(CPCDRs::IDD)
	//, m_BProcessStudyCDRs(FALSE)
	//, m_BProcessInvalidCDRs(FALSE)
	, m_dwProcessCDRsFlag (0)
{
}

CPCDRs::~CPCDRs()
{
}

void CPCDRs::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	// Page CDRs
	//DDX_Check(pDX, IDC_CHECK_PROCESSSTUDYCDRS, m_BProcessStudyCDRs);
	//DDX_Check(pDX, IDC_CHECK_PROCESSINVALIDCDRS, m_BProcessInvalidCDRs);

	DDX_Control(pDX, IDC_LIST_ORIGEM, m_cListOrigem);
	DDX_Control(pDX, IDC_LIST_DESTINO, m_cListDestino);
}


BEGIN_MESSAGE_MAP(CPCDRs, CPropertyPage)
	// Page CDRs
	//ON_EN_CHANGE(IDC_CHECK_PROCESSSTUDYCDRS, OnUpdateParams)

	// outros
	ON_BN_CLICKED(IDC_ADD, &CPCDRs::OnBnClickedAdd)
	ON_BN_CLICKED(IDC_ADD_ALL, &CPCDRs::OnBnClickedAddAll)
	ON_BN_CLICKED(IDC_REM, &CPCDRs::OnBnClickedRem)
	ON_BN_CLICKED(IDC_REM_ALL, &CPCDRs::OnBnClickedRemAll)
	//ON_BN_CLICKED(IDC_CHECK_PROCESSSTUDYCDRS, &CPCDRs::OnBnClickedCheckProcessstudycdrs)
	//ON_BN_CLICKED(IDC_CHECK_PROCESSINVALIDCDRS, &CPCDRs::OnBnClickedCheckProcessinvalidcdrs)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CPCDRs message handlers
BOOL CPCDRs::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);

	return CPropertyPage::PreTranslateMessage(pMsg);
}


BOOL CPCDRs::OnInitDialog()
{
	CDialog::OnInitDialog();

	if(m_pcRegParams==NULL) return FALSE;

	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	//m_BProcessStudyCDRs = m_pcRegParams->GetProcessStudyCDRs();
	//m_BProcessInvalidCDRs = m_pcRegParams->GetProcessInvalidCDRs();
	//m_dwProcessCDRsFlag = m_pcRegParams->GetProcessCDRsFlag();

	//FlagToListBox();
	//m_cListDestino.AddString(CDR_STRING_Billing_AMA);

	UpdateData(FALSE);
	return TRUE;  // return TRUE  unless you set the focus to a control
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

void CPCDRs::OnUpdateParams()
{
	SetModified();
}

BOOL CPCDRs::OnApply()
{
	if(m_pcRegParams==NULL) return FALSE;

	UpdateData();

	//ListBoxToFlag();

	//m_pcRegParams->SetProcessStudyCDRs(m_BProcessStudyCDRs);
	//m_pcRegParams->SetProcessInvalidCDRs(m_BProcessInvalidCDRs);
	//m_pcRegParams->SetProcessCDRsFlag(m_dwProcessCDRsFlag);

	m_pcRegParams->SetParameters();
	return CPropertyPage::OnApply();
}



void CPCDRs::OnBnClickedAdd()
{
	// TODO: Add your control notification handler code here
	// Remover item da lista Origem e adicionar na lista Destino
	int nItem=0;
	nItem=m_cListOrigem.GetCurSel();

	if (nItem>=0)
	{
		CString strCDR=_T("");
		DWORD dwCDR=0;
		dwCDR=(DWORD)m_cListOrigem.GetItemData(nItem);
		m_cListOrigem.GetText(nItem,strCDR);

		//Remover da lista
		m_cListOrigem.DeleteString(nItem);

		int nIndex;
		nIndex=m_cListDestino.AddString(strCDR);
		m_cListDestino.SetItemData(nIndex,(DWORD)dwCDR);

		OnUpdateParams();	// Set Enable do "Apply"
	}
}

void CPCDRs::OnBnClickedAddAll()
{
	// TODO: Add your control notification handler code here
	DeleteLists();

	int nIndex=0;

	//nIndex=m_cListDestino.AddString(CDR_STRING_LocationUpdate);
	//m_cListDestino.SetItemData(nIndex,(DWORD)CDR_LocationUpdate);

	nIndex=m_cListDestino.AddString(CDR_STRING_MobileOriginated);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_MobileOriginated);

	nIndex=m_cListDestino.AddString(CDR_STRING_MobileTerminated);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_MobileTerminated);

	nIndex=m_cListDestino.AddString(CDR_STRING_SMSMobileOriginated);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_SMSMobileOriginated);

	nIndex=m_cListDestino.AddString(CDR_STRING_SMSMobileTerminated);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_SMSMobileTerminated);

	nIndex=m_cListDestino.AddString(CDR_STRING_SupplementaryServiceAction);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_SupplementaryServiceAction);

	nIndex=m_cListDestino.AddString(CDR_STRING_IncomingGateway);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_IncomingGateway);

	nIndex=m_cListDestino.AddString(CDR_STRING_OutgoingGateway);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_OutgoingGateway);

	nIndex=m_cListDestino.AddString(CDR_STRING_IncomingIntraPLMNTrunk);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_IncomingIntraPLMNTrunk);

	nIndex=m_cListDestino.AddString(CDR_STRING_OutgoingIntraPLMNTrunk);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_OutgoingIntraPLMNTrunk);

	nIndex=m_cListDestino.AddString(CDR_STRING_Transit);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_Transit);

	nIndex=m_cListDestino.AddString(CDR_STRING_Roaming);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_Roaming);

	nIndex=m_cListDestino.AddString(CDR_STRING_CommonEquipmentUsage);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_CommonEquipmentUsage);

	//nIndex=m_cListDestino.AddString(CDR_STRING_AcknowledgementHighPriorityCall);
	//m_cListDestino.SetItemData(nIndex,(DWORD)CDR_AcknowledgementHighPriorityCall);

	nIndex=m_cListDestino.AddString(CDR_STRING_LocationServices);
	m_cListDestino.SetItemData(nIndex,(DWORD)CDR_LocationServices);

	OnUpdateParams();
}

void CPCDRs::OnBnClickedRem()
{
	// TODO: Add your control notification handler code here
	// Remover item da lista Destino e adicionar na lista Origem
	int nItem=0;
	nItem=m_cListDestino.GetCurSel();

	if (nItem>=0)
	{
		CString strCDR=_T("");
		DWORD dwCDR=0;
		dwCDR=(DWORD)m_cListDestino.GetItemData(nItem);
		m_cListDestino.GetText(nItem,strCDR);

		//Remover da lista
		m_cListDestino.DeleteString(nItem);

		int nIndex;
		nIndex=m_cListOrigem.AddString(strCDR);
		m_cListOrigem.SetItemData(nIndex,(DWORD)dwCDR);

		OnUpdateParams();	// Set Enable do "Apply"
	}
}

void CPCDRs::OnBnClickedRemAll()
{
	// TODO: Add your control notification handler code here
	DeleteLists();

	int nIndex=0;

	//nIndex=m_cListOrigem.AddString(CDR_STRING_LocationUpdate);
	//m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_LocationUpdate);

	nIndex=m_cListOrigem.AddString(CDR_STRING_MobileOriginated);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_MobileOriginated);

	nIndex=m_cListOrigem.AddString(CDR_STRING_MobileTerminated);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_MobileTerminated);

	nIndex=m_cListOrigem.AddString(CDR_STRING_SMSMobileOriginated);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_SMSMobileOriginated);

	nIndex=m_cListOrigem.AddString(CDR_STRING_SMSMobileTerminated);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_SMSMobileTerminated);

	nIndex=m_cListOrigem.AddString(CDR_STRING_SupplementaryServiceAction);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_SupplementaryServiceAction);

	nIndex=m_cListOrigem.AddString(CDR_STRING_IncomingGateway);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_IncomingGateway);

	nIndex=m_cListOrigem.AddString(CDR_STRING_OutgoingGateway);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_OutgoingGateway);

	nIndex=m_cListOrigem.AddString(CDR_STRING_IncomingIntraPLMNTrunk);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_IncomingIntraPLMNTrunk);

	nIndex=m_cListOrigem.AddString(CDR_STRING_OutgoingIntraPLMNTrunk);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_OutgoingIntraPLMNTrunk);

	nIndex=m_cListOrigem.AddString(CDR_STRING_Transit);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_Transit);

	nIndex=m_cListOrigem.AddString(CDR_STRING_Roaming);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_Roaming);

	nIndex=m_cListOrigem.AddString(CDR_STRING_CommonEquipmentUsage);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_CommonEquipmentUsage);

	//nIndex=m_cListOrigem.AddString(CDR_STRING_AcknowledgementHighPriorityCall);
	//m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_AcknowledgementHighPriorityCall);

	nIndex=m_cListOrigem.AddString(CDR_STRING_LocationServices);
	m_cListOrigem.SetItemData(nIndex,(DWORD)CDR_LocationServices);

	OnUpdateParams();
}


void CPCDRs::ListBoxToFlag()
{
	DWORD dwFlagValue=0;
	int nTam=m_cListDestino.GetCount();
	int nItem=0;
	for(nItem;nItem<nTam;nItem++)
	{
		DWORD dwCDR;
		dwCDR=(DWORD)m_cListDestino.GetItemData(nItem);
		dwFlagValue = dwFlagValue | (1 << (dwCDR-1) );
	}

	m_dwProcessCDRsFlag=dwFlagValue;
}


void CPCDRs::FlagToListBox_ByItem(DWORD dw_value,CString str_valor)
{
	int nIndexListOrigem=0;
	int nIndexListDestino=0;

	DWORD dwFlagValue(0);
	dwFlagValue = (1<< (dw_value-1) );
	bool bTemFlag = (m_dwProcessCDRsFlag&dwFlagValue)>0;
	if (bTemFlag)
	{
		nIndexListDestino=m_cListDestino.AddString(str_valor);
		m_cListDestino.SetItemData(nIndexListDestino,(DWORD)dw_value);
	}
	else
	{
		nIndexListOrigem=m_cListOrigem.AddString(str_valor);
		m_cListOrigem.SetItemData(nIndexListOrigem,(DWORD)dw_value);
	}

}

void CPCDRs::FlagToListBox()
{
	// Mask: m_dwProcessCDRsFlag	// m_cListOrigem	// m_cListDestino

	//FlagToListBox_ByItem(CDR_LocationUpdate						,CDR_STRING_LocationUpdate);
	FlagToListBox_ByItem(CDR_MobileOriginated					,CDR_STRING_MobileOriginated);
	FlagToListBox_ByItem(CDR_MobileTerminated					,CDR_STRING_MobileTerminated);
	FlagToListBox_ByItem(CDR_SMSMobileOriginated				,CDR_STRING_SMSMobileOriginated);
	FlagToListBox_ByItem(CDR_SMSMobileTerminated				,CDR_STRING_SMSMobileTerminated);
	FlagToListBox_ByItem(CDR_SupplementaryServiceAction			,CDR_STRING_SupplementaryServiceAction);
	FlagToListBox_ByItem(CDR_IncomingGateway					,CDR_STRING_IncomingGateway);
	FlagToListBox_ByItem(CDR_OutgoingGateway					,CDR_STRING_OutgoingGateway);
	FlagToListBox_ByItem(CDR_IncomingIntraPLMNTrunk				,CDR_STRING_IncomingIntraPLMNTrunk);
	FlagToListBox_ByItem(CDR_OutgoingIntraPLMNTrunk				,CDR_STRING_OutgoingIntraPLMNTrunk);
	FlagToListBox_ByItem(CDR_Transit							,CDR_STRING_Transit);
	FlagToListBox_ByItem(CDR_Roaming							,CDR_STRING_Roaming);
	FlagToListBox_ByItem(CDR_CommonEquipmentUsage				,CDR_STRING_CommonEquipmentUsage);
	//FlagToListBox_ByItem(CDR_AcknowledgementHighPriorityCall	,CDR_STRING_AcknowledgementHighPriorityCall);
	FlagToListBox_ByItem(CDR_LocationServices					,CDR_STRING_LocationServices);
}


void CPCDRs::OnBnClickedCheckProcessstudycdrs()
{
	// TODO: Add your control notification handler code here
	OnUpdateParams();
}

void CPCDRs::OnBnClickedCheckProcessinvalidcdrs()
{
	// TODO: Add your control notification handler code here
	OnUpdateParams();
}

void CPCDRs::DeleteLists()
{
	int nTam=m_cListOrigem.GetCount();
	while (nTam)
	{
		m_cListOrigem.DeleteString(nTam-1);
		nTam=m_cListOrigem.GetCount();
	}

	nTam=m_cListDestino.GetCount();
	while (nTam)
	{
		m_cListDestino.DeleteString(nTam-1);
		nTam=m_cListDestino.GetCount();
	}
}

void CPCDRs::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	// Tooltips
	m_toolTip.AddTool( GetDlgItem(IDC_LIST_ORIGEM), IDS_IDC_LIST_ORIGEM);
	m_toolTip.AddTool( GetDlgItem(IDC_LIST_DESTINO), IDS_IDC_LIST_DESTINO);
	m_toolTip.AddTool( GetDlgItem(IDC_ADD), IDS_IDC_ADD);
	m_toolTip.AddTool( GetDlgItem(IDC_ADD_ALL), IDS_IDC_ADD_ALL);
	m_toolTip.AddTool( GetDlgItem(IDC_REM), IDS_IDC_REM);
	m_toolTip.AddTool( GetDlgItem(IDC_REM_ALL), IDS_IDC_REM_ALL);
	

}

