// PBD.cpp : implementation file
//

#include "stdafx.h"
#include "DMPAlcatelSSPS12Config.h"
#include "PPerformance.h"
#include ".\pperformance.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPPerformance property page

IMPLEMENT_DYNCREATE(CPPerformance, CPropertyPage)

CPPerformance::CPPerformance() : CPropertyPage(CPPerformance::IDD)
	,m_pcRegParamsInstancia(NULL)
{
	//{{AFX_DATA_INIT(CPPerformance)
	m_dwNumThreads_Interpreter = 0 ;
	m_dwNumThreads_BD = 0 ;
    //}}AFX_DATA_INIT
}

CPPerformance::~CPPerformance()
{
}

void CPPerformance::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPPerformance)
	DDX_Text(pDX, IDC_NUMTHREADS_INTERPRETER, m_dwNumThreads_Interpreter);
	DDX_Text(pDX, IDC_NUMTHREADS_BD, m_dwNumThreads_BD);
	DDX_Control(pDX, IDC_GRAFICO, m_ctrlGrafico);
	//}}AFX_DATA_MAP
	
}


BEGIN_MESSAGE_MAP(CPPerformance, CPropertyPage)
	//{{AFX_MSG_MAP(CPPerformance)
	ON_EN_CHANGE(IDC_NUMTHREADS_INTERPRETER, OnUpdateParams)
	ON_BN_CLICKED(IDC_RADIO_CDR_GLOBAL, OnBnClickedRadioCdrGlobal)
	ON_BN_CLICKED(IDC_RADIO_CDR_PROCESSADOR, OnBnClickedRadioCdrProcessador)
	ON_EN_CHANGE(IDC_NUMTHREADS_BD, OnUpdateParams)
	ON_BN_CLICKED(IDC_RADIO_BD_GLOBAL, OnBnClickedRadioBdGlobal)
	ON_BN_CLICKED(IDC_RADIO_BD_PROCESSADOR, OnBnClickedRadioBdProcessador)
    //}}AFX_MSG_MAP
	// Setting
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPPerformance message handlers
BOOL CPPerformance::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);

	return CPropertyPage::PreTranslateMessage(pMsg);
}

BOOL CPPerformance::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	if(m_pcRegParamsInstancia==NULL) return FALSE;

	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	m_dwNumThreads_Interpreter = m_pcRegParamsInstancia->GetNumThreads_Interpreter();

	DWORD dwThreadsPerProc_Interpreter = m_pcRegParamsInstancia->GetThreadsPerProc_Interpreter();
	CButton* pRadioCDRGlobal = (CButton*)GetDlgItem(IDC_RADIO_CDR_GLOBAL);
	CButton* pRadioCDRProc = (CButton*)GetDlgItem(IDC_RADIO_CDR_PROCESSADOR);
	if (dwThreadsPerProc_Interpreter==eGlobal)
	{
		pRadioCDRGlobal->SetCheck(1);
		pRadioCDRProc->SetCheck(0);
	}
	else if (dwThreadsPerProc_Interpreter==eProcessador)
	{
		pRadioCDRGlobal->SetCheck(0);
		pRadioCDRProc->SetCheck(1);
	}
	else
	{
		pRadioCDRGlobal->SetCheck(0);
		pRadioCDRProc->SetCheck(0);
	}

	m_dwNumThreads_BD = m_pcRegParamsInstancia->GetNumThreads_BD();
	DWORD dwThreadsPerProc_BD = m_pcRegParamsInstancia->GetThreadsPerProc_BD();
	CButton* pRadioBDGlobal = (CButton*)GetDlgItem(IDC_RADIO_BD_GLOBAL);
	CButton* pRadioBDProc = (CButton*)GetDlgItem(IDC_RADIO_BD_PROCESSADOR);
	if (dwThreadsPerProc_BD==eGlobal)
	{
		pRadioBDGlobal->SetCheck(1);
		pRadioBDProc->SetCheck(0);
	}
	else if (dwThreadsPerProc_BD==eProcessador)
	{
		pRadioBDGlobal->SetCheck(0);
		pRadioBDProc->SetCheck(1);
	}
	else
	{
		pRadioBDGlobal->SetCheck(0);
		pRadioBDProc->SetCheck(0);
	}

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPPerformance::OnApply() 
{
    
	if(m_pcRegParamsInstancia==NULL) return FALSE;

	UpdateData();

	m_pcRegParamsInstancia->SetNumThreads_Interpreter(m_dwNumThreads_Interpreter);
	// EGlobalProcessador
	CButton* pRadioCDRGlobal = (CButton*)GetDlgItem(IDC_RADIO_CDR_GLOBAL);
	CButton* pRadioCDRProc = (CButton*)GetDlgItem(IDC_RADIO_CDR_PROCESSADOR);
	if (pRadioCDRGlobal->GetCheck())
	{
		// Remove
		m_pcRegParamsInstancia->SetThreadsPerProc_Interpreter(eGlobal);
	}
	if (pRadioCDRProc->GetCheck())
	{
		// Archive
		m_pcRegParamsInstancia->SetThreadsPerProc_Interpreter(eProcessador);
	}
	m_pcRegParamsInstancia->SetNumThreads_BD(m_dwNumThreads_BD);
	// EGlobalProcessador
	CButton* pRadioBDGlobal = (CButton*)GetDlgItem(IDC_RADIO_BD_GLOBAL);
	CButton* pRadioBDProc = (CButton*)GetDlgItem(IDC_RADIO_BD_PROCESSADOR);
	if (pRadioBDGlobal->GetCheck())
	{
		// Remove
		m_pcRegParamsInstancia->SetThreadsPerProc_BD(eGlobal);
	}
	if (pRadioBDProc->GetCheck())
	{
		// Archive
		m_pcRegParamsInstancia->SetThreadsPerProc_BD(eProcessador);
	}


	m_pcRegParamsInstancia->SetParameters();
	return CPropertyPage::OnApply();
}

void CPPerformance::OnUpdateParams() 
{
	SetModified();
}

void CPPerformance::OnBnClickedRadioCdrGlobal()
{
	// TODO: Add your control notification handler code here
	OnUpdateParams();
}

void CPPerformance::OnBnClickedRadioCdrProcessador()
{
	// TODO: Add your control notification handler code here
	OnUpdateParams();
}

void CPPerformance::OnBnClickedRadioBdGlobal()
{
	// TODO: Add your control notification handler code here
	OnUpdateParams();
}

void CPPerformance::OnBnClickedRadioBdProcessador()
{
	// TODO: Add your control notification handler code here
	OnUpdateParams();
}

void CPPerformance::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	// Tooltips
	m_toolTip.AddTool( GetDlgItem(IDC_NUMTHREADS_INTERPRETER), IDS_IDC_NUMTHREADS_INTERPRETER);
	m_toolTip.AddTool( GetDlgItem(IDC_RADIO_CDR_GLOBAL), IDS_IDC_RADIO_CDR_GLOBAL);
	m_toolTip.AddTool( GetDlgItem(IDC_RADIO_CDR_PROCESSADOR), IDS_IDC_RADIO_CDR_PROCESSADOR);
	m_toolTip.AddTool( GetDlgItem(IDC_NUMTHREADS_BD), IDS_IDC_NUMTHREADS_BD);
	m_toolTip.AddTool( GetDlgItem(IDC_RADIO_BD_GLOBAL), IDS_IDC_RADIO_BD_GLOBAL);
	m_toolTip.AddTool( GetDlgItem(IDC_RADIO_BD_PROCESSADOR), IDS_IDC_RADIO_BD_PROCESSADOR);
	m_toolTip.AddTool( GetDlgItem(IDC_GRAFICO), IDS_IDC_GRAFICO);

}
