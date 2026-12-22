// PropPerfMon.cpp : implementation file
//

#include "stdafx.h"
#include "DMPAlcatelSSPS12Config.h"
#include "PropNumberingPlan.h"

#include ".\Shared\Source\Comuns\NumberingPlan_Country.h"


// CPropNumberingPlan dialog

IMPLEMENT_DYNAMIC(CPropNumberingPlan, CPropertyPage)

CPropNumberingPlan::CPropNumberingPlan()
	: CPropertyPage(CPropNumberingPlan::IDD)
	, m_nNumberingPlan_Country(0)
	, m_strNumberingPlan_Operator(_T(""))
	, m_strNumberingPlan_Local_Size(_T(""))
	, m_strNumberingPlan_Example(_T(""))
	, m_strSwitch_MIN_Size(_T(""))
{

}

CPropNumberingPlan::~CPropNumberingPlan()
{
}

void CPropNumberingPlan::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//
	DDX_CBIndex(pDX, IDC_COMBO_NUMBERINGPLAN_COUNTRY, m_nNumberingPlan_Country);
	DDX_Text(pDX, IDC_NUMBERINGPLAN_OPERATOR, m_strNumberingPlan_Operator);
	DDX_Text(pDX, IDC_NUMBERINGPLAN_LOCALSIZE, m_strNumberingPlan_Local_Size);
	DDX_Text(pDX, IDC_NUMBERINGPLAN_EXAMPLE, m_strNumberingPlan_Example);
	DDX_Text(pDX, IDC_SWITCH_MIN_SIZE, m_strSwitch_MIN_Size);

	//
	DDX_Control(pDX, IDC_COMBO_NUMBERINGPLAN_COUNTRY, m_ctrlNumberingPlan_Country);
	DDX_Control(pDX, IDC_NUMBERINGPLAN_OPERATOR, m_ctrlNumberingPlan_Operator);
}


BEGIN_MESSAGE_MAP(CPropNumberingPlan, CPropertyPage)
	ON_CBN_SELCHANGE(IDC_COMBO_NUMBERINGPLAN_COUNTRY, OnNumberingPlanCountry)
	ON_EN_CHANGE(IDC_NUMBERINGPLAN_OPERATOR, OnNumberingPlanOperator)
	ON_EN_CHANGE(IDC_NUMBERINGPLAN_LOCALSIZE, OnNumberingPlanLocalSize)
	ON_EN_CHANGE(IDC_SWITCH_MIN_SIZE, OnSwitch_MIN_Size)
	ON_EN_KILLFOCUS(IDC_NUMBERINGPLAN_LOCALSIZE, &CPropNumberingPlan::OnEnKillfocusNumberingplanLocalsize)
END_MESSAGE_MAP()


// CPropNumberingPlan message handlers
BOOL CPropNumberingPlan::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);

	return CPropertyPage::PreTranslateMessage(pMsg);
}


BOOL CPropNumberingPlan::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Ler do registry
	m_cRegParamsNumberingPlan.LoadParameters();

	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	// Popular a combo: "NumberingPlan_Country"
	for (int i=0; i<sizeof(sCodeCombo)/sizeof(sComboCCodeInfo); i++)
		CBAddStringAndData(this, IDC_COMBO_NUMBERINGPLAN_COUNTRY, sCodeCombo[i].pszFriendlyName, i);


	//////////////////////////////////////////////////////////////////////////
	// Mapear a strMISC_Encoding em m_nMISC_Encoding
	CString strNumberingPlan_Country;
	strNumberingPlan_Country= m_cRegParamsNumberingPlan.GetNumberingPlan_Country();
	
	for (int i=0; i<sizeof(sCodeCombo)/sizeof(sComboCCodeInfo); i++)
	{

		if (strNumberingPlan_Country.Compare(sCodeCombo[i].pszCountryCode)==0)
		{
			m_nNumberingPlan_Country=i;
			break;
		}
	}

	m_strNumberingPlan_Operator=m_cRegParamsNumberingPlan.GetNumberingPlan_Operator();
	m_strNumberingPlan_Local_Size.Format(_T("%d"),m_cRegParamsNumberingPlan.GetNumberingPlan_Local_Size());
	m_strSwitch_MIN_Size.Format(_T("%d"),m_cRegParamsNumberingPlan.GetSwitch_MIN_Size());
	//////////////////////////////////////////////////////////////////////////

	UpdateData(FALSE);		// Update dos Dados
	UpdateExample();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

int CPropNumberingPlan::CBAddStringAndData(CWnd* pDlg, int nIDC, LPCTSTR pszString, DWORD_PTR dwItemData)
{
	ASSERT(pDlg);

	CComboBox* pComboBox = static_cast<CComboBox*>(pDlg->GetDlgItem(nIDC));
	ASSERT(pComboBox);

	int nInserted = pComboBox->AddString(pszString);
	if (nInserted != CB_ERR)
		nInserted = pComboBox->SetItemData(nInserted, dwItemData);

	return nInserted;
}

BOOL CPropNumberingPlan::OnApply()
{
	// TODO: Add your control notification handler code here

	UpdateData();

	int nIndex=-1;
	CString strAux(_T(""));
	// MISC_Encoding
	nIndex=m_ctrlNumberingPlan_Country.GetCurSel();
	if (nIndex>-1)
	{
		m_cRegParamsNumberingPlan.SetNumberingPlan_Country(sCodeCombo[nIndex].pszCountryCode);
	}

	m_cRegParamsNumberingPlan.SetNumberingPlan_Operator(m_strNumberingPlan_Operator);

	m_strNumberingPlan_Local_Size;

	DWORD dAux;
	if (_stscanf_s(m_strNumberingPlan_Local_Size,_T("%d"),&dAux)!=0)
	{
		m_cRegParamsNumberingPlan.SetNumberingPlan_Local_Size(dAux);
	}

	if (_stscanf_s(m_strSwitch_MIN_Size,_T("%d"),&dAux)!=0)
	{
		m_cRegParamsNumberingPlan.SetSwitch_MIN_Size(dAux);
	}

	m_cRegParamsNumberingPlan.SetParameters();

	GetParent()->GetDlgItem(IDAPPLY)->EnableWindow(FALSE);	// "UnEnablar" o Apply
	return CPropertyPage::OnApply();
}


void CPropNumberingPlan::OnNumberingPlanCountry()
{
	UpdateData();
	UpdateExample();
	OnUpdateParams();
}
void CPropNumberingPlan::OnNumberingPlanOperator()
{
	UpdateData();

	//////////////////////////////////////////////////////////////////////////
	int nNumberingPlan_Operator;
	nNumberingPlan_Operator=-1;
	if (_stscanf_s(m_strNumberingPlan_Operator,_T("%d"),&nNumberingPlan_Operator)==0)
	{
		CString strMsg;
		strMsg.LoadString(IDS_STR_INVALID_VALUE);
		AfxMessageBox(strMsg,MB_OK|MB_ICONSTOP);
		m_strNumberingPlan_Operator=_T("");
		UpdateData(FALSE);
		return;
	}
	//////////////////////////////////////////////////////////////////////////

	UpdateExample();
	OnUpdateParams();
}
void CPropNumberingPlan::OnNumberingPlanLocalSize()
{
	UpdateData();

	//////////////////////////////////////////////////////////////////////////
	int nNumberingPlan_Local_Size;
	nNumberingPlan_Local_Size=-1;
	if (_stscanf_s(m_strNumberingPlan_Local_Size,_T("%d"),&nNumberingPlan_Local_Size)==0)
	{
		CString strMsg;
		strMsg.LoadString(IDS_STR_INVALID_VALUE);
		AfxMessageBox(strMsg,MB_OK|MB_ICONSTOP);
		m_strNumberingPlan_Local_Size=_T("");
		m_ctrlNumberingPlan_Operator.SetLimitText(0);
		UpdateData(FALSE);
	}
	//////////////////////////////////////////////////////////////////////////

	m_ctrlNumberingPlan_Operator.SetLimitText(nNumberingPlan_Local_Size);
	UpdateExample();
	OnUpdateParams();
}
void CPropNumberingPlan::OnEnKillfocusNumberingplanLocalsize()
{

	// TODO: Add your control notification handler code here
	UpdateData();

	//////////////////////////////////////////////////////////////////////////
	DWORD nNumberingPlan_Local_Size;
	nNumberingPlan_Local_Size=-1;
	_stscanf_s(m_strNumberingPlan_Local_Size,_T("%d"),&nNumberingPlan_Local_Size);

	if (nNumberingPlan_Local_Size<m_strNumberingPlan_Operator.GetLength())
	{
		CString strMsg;
		strMsg.LoadString(IDS_STR_INVALID_VALUE);
		AfxMessageBox(strMsg,MB_OK|MB_ICONSTOP);
		m_strNumberingPlan_Local_Size.Format(_T("%d"),m_strNumberingPlan_Operator.GetLength());
		m_ctrlNumberingPlan_Operator.SetLimitText(m_strNumberingPlan_Operator.GetLength());
		UpdateData(FALSE);
	}
	//////////////////////////////////////////////////////////////////////////
	m_ctrlNumberingPlan_Operator.SetLimitText(nNumberingPlan_Local_Size);
}


void CPropNumberingPlan::UpdateExample()
{
	int nIndex;
	nIndex=m_ctrlNumberingPlan_Country.GetCurSel();

	int nNumberingPlan_Local_Size;
	nNumberingPlan_Local_Size=-1;
	_stscanf_s(m_strNumberingPlan_Local_Size,_T("%d"),&nNumberingPlan_Local_Size);

	CString strX;
	int nTotalX;
	nTotalX=nNumberingPlan_Local_Size-m_strNumberingPlan_Operator.GetLength();
	for (int i=0;i<nTotalX;++i)
	{
		strX+=_T("x");
	}
	m_strNumberingPlan_Example.Format(_T("+ (%s) %s%s"),sCodeCombo[nIndex].pszCountryCode,m_strNumberingPlan_Operator,strX);

	UpdateData(FALSE);

	m_ctrlNumberingPlan_Operator.SetLimitText(nNumberingPlan_Local_Size);
}

void CPropNumberingPlan::OnSwitch_MIN_Size()
{
	UpdateData();

	//////////////////////////////////////////////////////////////////////////
	int nSwitch_MIN_Size;
	nSwitch_MIN_Size=-1;
	if (_stscanf_s(m_strSwitch_MIN_Size,_T("%d"),&nSwitch_MIN_Size)==0)
	{
		CString strMsg;
		strMsg.LoadString(IDS_STR_INVALID_VALUE);
		AfxMessageBox(strMsg,MB_OK|MB_ICONSTOP);
		m_strSwitch_MIN_Size=_T("");
		UpdateData(FALSE);
	}
	//////////////////////////////////////////////////////////////////////////
	OnUpdateParams();

}

void CPropNumberingPlan::OnUpdateParams()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	GetParent()->GetDlgItem(IDAPPLY)->EnableWindow(TRUE);		// "Enablar" o Apply
}

void CPropNumberingPlan::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	m_toolTip.AddTool( GetDlgItem(IDC_COMBO_NUMBERINGPLAN_COUNTRY), IDS_IDC_COMBO_NUMBERINGPLAN_COUNTRY);
	m_toolTip.AddTool( GetDlgItem(IDC_NUMBERINGPLAN_OPERATOR), IDS_IDC_NUMBERINGPLAN_OPERATOR);
	m_toolTip.AddTool( GetDlgItem(IDC_NUMBERINGPLAN_LOCALSIZE), IDS_IDC_NUMBERINGPLAN_LOCALSIZE);
	m_toolTip.AddTool( GetDlgItem(IDC_SWITCH_MIN_SIZE), IDS_IDC_SWITCH_MIN_SIZE);

}

