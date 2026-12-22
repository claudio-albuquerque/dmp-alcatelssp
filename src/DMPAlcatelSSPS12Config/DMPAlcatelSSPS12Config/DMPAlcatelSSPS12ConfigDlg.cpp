// DMPAlcatelSSPS12ConfigDlg.cpp : implementation file
//

#include "stdafx.h"
#include "DMPAlcatelSSPS12Config.h"
#include "DMPAlcatelSSPS12ConfigDlg.h"

// Para "Configurar"
#include ".\Shared\Source\BannerPSheet.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CDMPAlcatelSSPS12ConfigDlg dialog




CDMPAlcatelSSPS12ConfigDlg::CDMPAlcatelSSPS12ConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDMPAlcatelSSPS12ConfigDlg::IDD, pParent)
	, m_nLangFlag(0)
	,m_bLangeChange(false)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDMPAlcatelSSPS12ConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	// Settings
	DDX_Control(pDX, IDC_CTRL_GENERALTAB, m_GeneralTabCtrl);
	DDX_CBIndex(pDX, IDC_COMBO_FLAG, m_nLangFlag);
	DDX_Control(pDX, IDC_COMBO_FLAG, m_ctrlCombo_Flag);
	DDX_Control(pDX, IDAPPLY, m_BtCtrlApply);
}

BEGIN_MESSAGE_MAP(CDMPAlcatelSSPS12ConfigDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	// Settings
	ON_NOTIFY(TCN_SELCHANGE, IDC_CTRL_GENERALTAB, OnTcnSelchangeCtrlGeneraltab)
	ON_CBN_SELCHANGE(IDC_COMBO_FLAG, OnCbnSelchangeComboFlag)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDAPPLY, OnBnClickedApply)
END_MESSAGE_MAP()


//////////////////////////////////////////////////////////////////////////
// CDMPAlcatelSSPS12ConfigDlg message handlers
/*
BOOL CDMPAlcatelSSPS12ConfigDlg::PreTranslateMessage( MSG *pMsg )
{
m_toolTip.RelayEvent(pMsg);

return CDialog::PreTranslateMessage(pMsg);
}
*/

BOOL CDMPAlcatelSSPS12ConfigDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	m_banner.Attach(this, KCSB_ATTACH_LEFT);

	m_banner.SetColBkg( GetSysColor( COLOR_3DFACE ) );
	m_banner.SetColBkg2( RGB(101,141,190) );
	m_banner.SetColEdge( RGB(0,0,0) );
	m_banner.SetIcon( AfxGetApp()->LoadIcon(IDR_MAINFRAME), KCSB_ICON_LEFT | KCSB_ICON_VCENTER );
	m_banner.SetTitle(TITLEBANNER);
	m_banner.SetCaption(CAPTIONBANNER);

	// Preencher ComboBox com as Flags
	m_ctrlCombo_Flag.AddIcon(IDI_PT);
	m_ctrlCombo_Flag.AddIcon(IDI_EN);


	// Mostrar os "Tabs" do General
	CString strTitle;
	strTitle.LoadString(IDS_STR_TITLE_CONFIG);
	m_GeneralTabCtrl.InsertItem(0,strTitle);

	strTitle.LoadString(IDS_STR_TITLE_GLOBALFILEIDMANAGER);		
	m_GeneralTabCtrl.InsertItem(1,strTitle);

	strTitle.LoadString(IDS_STR_TITLE_CACHE);
	m_GeneralTabCtrl.InsertItem(2,strTitle);

	strTitle.LoadString(IDS_STR_TITLE_NUMBERINGPLAN);
	m_GeneralTabCtrl.InsertItem(3,strTitle);

	strTitle.LoadString(IDS_STR_TITLE_PERFMON);
	m_GeneralTabCtrl.InsertItem(4,strTitle);

	m_GeneralTabCtrl.Init();
	m_GeneralTabCtrl.ActivateTabDialogs();

	// Tooltips
	//PreencherToolTips();

	// Preencher a "Page" General
	PreencherPageGeneral();

	// Update dos Dados
	UpdateData(FALSE);
	m_BtCtrlApply.EnableWindow(false);		// "UnEnablar" o Apply
	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CDMPAlcatelSSPS12ConfigDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CDMPAlcatelSSPS12ConfigDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CDMPAlcatelSSPS12ConfigDlg::OnTcnSelchangeCtrlGeneraltab(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	m_GeneralTabCtrl.OnTcnSelchangeTab1(pNMHDR,pResult);
	*pResult = 0;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
void CDMPAlcatelSSPS12ConfigDlg::PreencherPageGeneral()
{
	// Flag (Lang)
	m_nLangFlag=((m_pcLangControl->GetLanguage())-1);
	return;
}

void CDMPAlcatelSSPS12ConfigDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	OnBnClickedApply();
	OnOK();
}

void CDMPAlcatelSSPS12ConfigDlg::OnBnClickedApply()
{
	// TODO: Add your control notification handler code here
	UpdateData();

	m_GeneralTabCtrl.ApplyToAll();			// Apply to all

	m_BtCtrlApply.EnableWindow(false);		// "UnEnablar" o Apply
}

void CDMPAlcatelSSPS12ConfigDlg::OnUpdateParams()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	// "Enablar" o Apply
	m_BtCtrlApply.EnableWindow(true);

}

void CDMPAlcatelSSPS12ConfigDlg::OnCbnSelchangeComboFlag()
{
	// TODO: Add your control notification handler code here
	// Lang
	UpdateData();
	m_pcLangControl->SetLanguage((LANGUAGES)(m_nLangFlag+1));
	m_pcLangControl->FinalizeLanguage();
	m_bLangeChange=true;
	OnBnClickedOk();
}

/*
void CDMPAlcatelSSPS12ConfigDlg::PreencherToolTips()
{
//////////////////////////////////////////////////////////////////////////
// initialize the tooltip
m_toolTip.Create(this);

// Tooltips
}
*/
