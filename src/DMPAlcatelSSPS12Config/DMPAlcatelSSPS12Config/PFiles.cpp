// PFiles.cpp : implementation file
//

#include "stdafx.h"
#include "DMPAlcatelSSPS12Config.h"
#include "PFiles.h"
#include ".\PFiles.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPFiles property page

IMPLEMENT_DYNCREATE(CPFiles, CPropertyPage)

CPFiles::CPFiles() : CPropertyPage(CPFiles::IDD), m_pcRegParams(NULL)
{
	//{{AFX_DATA_INIT(CPFiles)
	m_dwNumberOfFilesToProcess = 0;
	m_strFileMask = _T("");
	m_strSwitchSourceDir = _T("");
	m_strAtributoSourceDir = _T("");
	m_dwWriteStatus = 0;
	//}}AFX_DATA_INIT
}

CPFiles::~CPFiles()
{
}

void CPFiles::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPFiles)
	DDX_Text(pDX, IDC_FILESTOPROCESS, m_dwNumberOfFilesToProcess);
	DDX_Text(pDX, IDC_FILEMASK, m_strFileMask);
	DDX_FileEditCtrl(pDX, IDC_SOURCEDIR, m_fileeditctrlSourceDir, FEC_FILEOPEN);
	DDX_Text(pDX, IDC_SWITCHID_SOURCEDIR, m_strSwitchSourceDir);
	DDX_Text(pDX, IDC_ATRIBUTO_SOURCEDIR, m_strAtributoSourceDir);
	DDX_Control(pDX, IDC_LIST_SOURCEDIR, m_cListSourceDirs);
	DDX_FileEditCtrl(pDX, IDC_DESTINATIONDIR, m_fileeditctrlDestinationDir, FEC_FILEOPEN);
	DDX_FileEditCtrl(pDX, IDC_ERRORDIR, m_fileeditctrlErrorDir, FEC_FILEOPEN);
	DDX_Text(pDX, IDC_WRITESTATUS, m_dwWriteStatus);
	//}}AFX_DATA_MAP
}



BEGIN_MESSAGE_MAP(CPFiles, CPropertyPage)
	//{{AFX_MSG_MAP(CPFiles)
	ON_EN_CHANGE(IDC_FILESTOPROCESS, OnUpdateParams)
	ON_EN_CHANGE(IDC_FILEMASK, OnUpdateParams)
	// List
	ON_EN_CHANGE(IDC_DESTINATIONDIR, OnUpdateParams)
	ON_EN_CHANGE(IDC_ERRORDIR, OnUpdateParams)
	ON_EN_CHANGE(IDC_WRITESTATUS, OnUpdateParams)
	ON_BN_CLICKED(IDC_RADIO_BD_ERROR_DIR, OnUpdateParams)
	ON_BN_CLICKED(IDC_RADIO_BD_ORIGEM_DIR, OnUpdateParams)

	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BT_ADD_SOURCE_DIR, &CPFiles::OnBnClickedBtAddSourceDir)
	ON_BN_CLICKED(IDC_BT_REM_SOURCE_DIR, &CPFiles::OnBnClickedBtRemSourceDir)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPFiles message handlers
BOOL CPFiles::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);

	return CPropertyPage::PreTranslateMessage(pMsg);
}

BOOL CPFiles::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	if(m_pcReadParametersInstanceGeneral==NULL) return FALSE;
    if(m_pcRegParams==NULL) return FALSE;

	m_fileeditctrlSourceDir.SetButtonImage(NULL, 0);
	m_fileeditctrlSourceDir.ModifyFlags(FEC_FILEOPEN, FEC_FOLDER);

	CString strTitle;
	strTitle.LoadString(IDS_STR_TITLE_SOURCEDIR_PATH);
	m_cListSourceDirs.InsertColumn(0, strTitle, LVCFMT_LEFT, 200);

	strTitle.LoadString(IDS_STR_TITLE_SOURCEDIR_SWITCHID);
	m_cListSourceDirs.InsertColumn(1, strTitle, LVCFMT_CENTER, 75);

	strTitle.LoadString(IDS_STR_TITLE_SOURCEDIR_ATRIBUTO);
	m_cListSourceDirs.InsertColumn(2, strTitle, LVCFMT_CENTER, 75);


	m_fileeditctrlDestinationDir.SetButtonImage(NULL, 0);
	m_fileeditctrlDestinationDir.ModifyFlags(FEC_FILEOPEN, FEC_FOLDER);

	m_fileeditctrlErrorDir.SetButtonImage(NULL, 0);
	m_fileeditctrlErrorDir.ModifyFlags(FEC_FILEOPEN, FEC_FOLDER);
	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	m_dwNumberOfFilesToProcess		= m_pcReadParametersInstanceGeneral->GetNumberOfFilesToProcess();

    m_strFileMask					= m_pcRegParams->GetFileMask();

	// Preencher a lista
	PreencherSourceList();
	
	
	m_fileeditctrlDestinationDir.SetWindowText(m_pcRegParams->GetDestinationDir());
	m_fileeditctrlErrorDir.SetWindowText(m_pcRegParams->GetErrorDir());
	m_dwWriteStatus					= m_pcRegParams->GetWriteStatus();

	DWORD dwEBDErrorType=m_pcRegParams->GetOnFailureMoveToError();
	CButton* pRadioErrorDir = (CButton*)GetDlgItem(IDC_RADIO_BD_ERROR_DIR);
	CButton* pRadioOrigemDir = (CButton*)GetDlgItem(IDC_RADIO_BD_ORIGEM_DIR);
	if (dwEBDErrorType==eBDErrorType_ErrorDir)
	{
		pRadioErrorDir->SetCheck(TRUE);
	}
	else if (dwEBDErrorType==eBDErrorType_OrigemDir)
	{
		pRadioOrigemDir->SetCheck(TRUE);
	}
	else
	{
		pRadioErrorDir->SetCheck(FALSE);
		pRadioOrigemDir->SetCheck(FALSE);
	}


    UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPFiles::OnApply() 
{
    if(m_pcRegParams==NULL) return FALSE;

    UpdateData();
	CString strAux;

	m_pcReadParametersInstanceGeneral->SetNumberOfFilesToProcess(m_dwNumberOfFilesToProcess);
	m_pcRegParams->SetFileMask(m_strFileMask);

	RetrieveSourceList();
	m_fileeditctrlDestinationDir.GetWindowText(strAux);
	m_pcRegParams->SetDestinationDir(strAux);
	m_fileeditctrlErrorDir.GetWindowText(strAux);
	m_pcRegParams->SetErrorDir(strAux);

	m_pcRegParams->SetWriteStatus(m_dwWriteStatus);
	
	CButton* pRadioErrorDir = (CButton*)GetDlgItem(IDC_RADIO_BD_ERROR_DIR);
	CButton* pRadioOrigemDir = (CButton*)GetDlgItem(IDC_RADIO_BD_ORIGEM_DIR);
	if (pRadioErrorDir->GetCheck())
	{
		// Armazenar na directoria de erro
		m_pcRegParams->SetOnFailureMoveToError(eBDErrorType_ErrorDir);
	}
	if (pRadioOrigemDir->GetCheck())
	{
		// Apenas renomear o ficheiro na directoria de origem
		m_pcRegParams->SetOnFailureMoveToError(eBDErrorType_OrigemDir);
	}

	m_pcReadParametersInstanceGeneral->SetParameters();
	m_pcRegParams->SetParameters();

	return CPropertyPage::OnApply();
}

void CPFiles::OnUpdateParams() 
{
    SetModified();
}


void CPFiles::PreencherSourceList()
{
	vecCString	vetSourceDir;
	vetSourceDir=m_pcRegParams->GetSourceDir();

	int nTam=0;
	nTam=vetSourceDir.size();
	if (nTam==0)
	{
		return;
	}

	CString strPath;
	CString strSwitchID;
	CString strAtrib;

	CString strAuxItem;
	CString strAuxParcial;
	for (int nItem=0;nItem<nTam;++nItem)
	{
		strAuxItem=vetSourceDir[nItem];

		int Index=0;
		int curPos= 0;
		strPath=_T("");
		strSwitchID=_T("");
		strAtrib=_T("");
		strAuxParcial= strAuxItem.Tokenize(PARAMETER_SEPARATOR,curPos);
		while (strAuxParcial != "")
		{
			if (Index==0) strPath = strAuxParcial;
			if (Index==1) strSwitchID = strAuxParcial;
			if (Index==2) strAtrib = strAuxParcial;

			++Index;
			strAuxParcial= strAuxItem.Tokenize(PARAMETER_SEPARATOR,curPos);

		}
		// Insere na Lista
		m_cListSourceDirs.InsertItem(nItem,strPath);
		m_cListSourceDirs.SetItemText(nItem,1,strSwitchID);
		m_cListSourceDirs.SetItemText(nItem,2,strAtrib);
	}

}



void CPFiles::OnBnClickedBtAddSourceDir()
{
	// TODO: Add your control notification handler code here
	UpdateData();
	CString strPath;
	m_fileeditctrlSourceDir.GetWindowText(strPath);

	if (strPath.Compare(_T(""))!=0)
	{
		int nCount;
		nCount=m_cListSourceDirs.GetItemCount();
		m_cListSourceDirs.InsertItem(nCount,strPath);
		m_cListSourceDirs.SetItemText(nCount,1,m_strSwitchSourceDir);
		m_cListSourceDirs.SetItemText(nCount,2,m_strAtributoSourceDir);
		OnUpdateParams();
	}
	else
	{
		AfxMessageBox(IDS_STR_INS_SOURCEDIR_IMPOSSIBLE,MB_OK|MB_ICONSTOP);
	}
}

void CPFiles::OnBnClickedBtRemSourceDir()
{
	// TODO: Add your control notification handler code here
	int nItem;
	nItem = m_cListSourceDirs.GetSelectionMark();
	if (m_cListSourceDirs.DeleteItem(nItem))
	{
		OnUpdateParams();
	}
}


void CPFiles::RetrieveSourceList()
{
	//
	int nCount;
	nCount=m_cListSourceDirs.GetItemCount();

	vecCString	vetSourceDir;
	CString strParcial;

	CString strPath;
	CString strSwitchID;
	CString strAtrib;
	for (int i=0;i<nCount;++i)
	{
		strPath=m_cListSourceDirs.GetItemText(i,0);
		strSwitchID=m_cListSourceDirs.GetItemText(i,1);
		strAtrib=m_cListSourceDirs.GetItemText(i,2);
		strParcial.Format(_T("%s%s%s%s%s"),strPath,PARAMETER_SEPARATOR,strSwitchID,PARAMETER_SEPARATOR,strAtrib);
		vetSourceDir.push_back(strParcial);
	}

	m_pcRegParams->SetSourceDir(vetSourceDir);
}




void CPFiles::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	// Tooltips
	m_toolTip.AddTool( GetDlgItem(IDC_FILESTOPROCESS), IDS_IDC_FILESTOPROCESS);
	m_toolTip.AddTool( GetDlgItem(IDC_FILEMASK), IDS_IDC_FILEMASK);

	m_toolTip.AddTool( GetDlgItem(IDC_SOURCEDIR), IDS_IDC_SOURCEDIR);
	m_toolTip.AddTool( GetDlgItem(IDC_SWITCHID_SOURCEDIR), IDS_IDC_SWITCHID_SOURCEDIR);
	m_toolTip.AddTool( GetDlgItem(IDC_ATRIBUTO_SOURCEDIR), IDS_IDC_ATRIBUTO_SOURCEDIR);
	m_toolTip.AddTool( GetDlgItem(IDC_BT_ADD_SOURCE_DIR), IDS_IDC_BT_ADD_SOURCE_DIR);
	m_toolTip.AddTool( GetDlgItem(IDC_BT_REM_SOURCE_DIR), IDS_IDC_BT_REM_SOURCE_DIR);
	m_toolTip.AddTool( GetDlgItem(IDC_LIST_SOURCEDIR), IDS_IDC_LIST_SOURCEDIR);

	m_toolTip.AddTool( GetDlgItem(IDC_DESTINATIONDIR), IDS_IDC_DESTINATIONDIR);
	m_toolTip.AddTool( GetDlgItem(IDC_ERRORDIR), IDS_IDC_ERRORDIR);
	m_toolTip.AddTool( GetDlgItem(IDC_WRITESTATUS), IDS_IDC_WRITESTATUS);
	m_toolTip.AddTool( GetDlgItem(IDC_RADIO_BD_ERROR_DIR), IDS_RADIO_BD_ERROR_DIR);
	m_toolTip.AddTool( GetDlgItem(IDC_RADIO_BD_ORIGEM_DIR), IDS_RADIO_BD_ORIGEM_DIR);
}

