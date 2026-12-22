// PBD.cpp : implementation file
//

#include "stdafx.h"
#include "DMPAlcatelSSPS12Config.h"
#include "PBD.h"
#include ".\pbd.h"


#include ".\Shared\Source\MyDBControl.h"					// Para StringConnection
#include ".\Shared\Source\EncryptDecrypt.h"					// Para Encriptação

#include ".\Shared\ListCtrl\DemoEditBox.h"					// Para a ListCtrl

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPBD property page
IMPLEMENT_DYNCREATE(CPBD, CPropertyPage)

CPBD::CPBD() : CPropertyPage(CPBD::IDD)
	,m_pcRegParams(NULL)
	,m_pcRegParamsInstancia(NULL)

	,m_dwSchedule(0)
	,m_strDBConnectionHidePasswordSP(_T(""))
	,m_strDBConnectionViewPasswordSP(_T(""))
	,m_strDBConnectionHidePasswordTABLES(_T(""))
	,m_strDBConnectionViewPasswordTABLES(_T(""))
	,m_strGetLastIDSP(_T(""))
	,m_BFinalizerSP(FALSE)
	,m_strFinalizerSP(_T(""))
	,m_dwCommitLimit(0)
	,m_dwRetrySleepTime(0)
	,m_dwNumberOfRetries(0)
	,m_strTipoInstancia(_T(""))
{
	CString strFirstColumn;
	CString strSecondColumn;
	strFirstColumn.LoadString(IDS_LISTOPTIONS_ATTRIBUTE_TEXT_UPLOADTABLES);
	strSecondColumn.LoadString(IDS_LISTOPTIONS_ATTRIBUTE_VALUE_UPLOADTABLES);
	m_cListUploadTables.SetColumnTitles(strFirstColumn,strSecondColumn);
}

CPBD::~CPBD()
{
}


bool CPBD::Init(CString str_Tipo_Instancia)
{
	m_strTipoInstancia=str_Tipo_Instancia;
	m_vetUploadTables=m_pcRegParams->GetUploadTables();

	for (int nIndex=0;nIndex<m_vetUploadTables.size();++nIndex)
	{
		m_vetstrArray.push_back(_T(""));
		m_vetnArray.push_back(0);
	}

	return true;
}

void CPBD::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SCHEDULE, m_dwSchedule);
	DDX_Control(pDX, IDC_CHECK_SCHEDULE, m_CtrlChkSchedule);
	DDX_Control(pDX, IDC_SCHEDULE, m_CtrlEditSchedule);
	DDX_Text(pDX, IDC_DBSTRING_SPS, m_strDBConnectionHidePasswordSP);
	DDX_Text(pDX, IDC_DBSTRING_TABLES, m_strDBConnectionHidePasswordTABLES);
	DDX_CBIndex(pDX, IDC_COMBO_FILEIDMANAGERTYPE, m_nFileIDManagerType);
	DDX_Text(pDX, IDC_DB_GET_MAXIDSP, m_strGetLastIDSP);
	DDX_Control(pDX, IDC_DB_GET_MAXIDSP, m_CtrlEditGetLastIDSP);
	DDX_Check(pDX, IDC_CHECK_FINALIZERSP, m_BFinalizerSP);
	DDX_Text(pDX, IDC_DB_FINALIZERSP, m_strFinalizerSP);
	DDX_Control(pDX, IDC_DB_FINALIZERSP, m_CtrlEditFinalizerSP);
	DDX_Text(pDX, IDC_DB_COMMIT_LIMIT, m_dwCommitLimit);
	DDX_Text(pDX, IDC_RETRYSLEEPTIME, m_dwRetrySleepTime);
	DDX_Text(pDX, IDC_NUMBEROFRETRIES, m_dwNumberOfRetries);

	DDX_Control(pDX, IDC_LIST_UPLOAD_TABLES, m_cListUploadTables);
	if (!pDX->m_bSaveAndValidate)
	{
		//Remove any items which may be in the control already
		m_cListUploadTables.DeleteAllItems();

		//Add an edit box to the control
		for (int nIndex=0;nIndex<m_vetUploadTables.size();++nIndex)
		{
			m_vetnArray[nIndex] = m_cListUploadTables.InsertItem(nIndex, (m_vetUploadTables[nIndex]).strCaption, 1);
			m_cListUploadTables.AddEditBox(m_vetnArray[nIndex], RUNTIME_CLASS(CDemoEdit));
		}

	}
	//Try out the DDX functions
	for (int nIndex=0;nIndex<m_vetUploadTables.size();++nIndex)
	{
		DDX_ListEdit (pDX, IDC_LIST_UPLOAD_TABLES, nIndex, m_vetstrArray[nIndex]);
	}
	
}


BEGIN_MESSAGE_MAP(CPBD, CPropertyPage)

	ON_BN_CLICKED(IDC_CHECK_SCHEDULE, OnBnClickedCheckSchedule)
	ON_EN_CHANGE(IDC_SCHEDULE, OnUpdateParams)
	ON_EN_KILLFOCUS(IDC_SCHEDULE, OnEnKillfocusSchedule)
	
	ON_BN_CLICKED(IDC_SET_SPS, OnBnClickedSetSPs)
	ON_CBN_SELCHANGE(IDC_COMBO_FILEIDMANAGERTYPE, OnUpdateIDC_COMBO_FILEIDMANAGERTYPE)
	ON_EN_CHANGE(IDC_DB_GET_MAXIDSP, OnUpdateParams)
	ON_BN_CLICKED(IDC_CHECK_FINALIZERSP, &CPBD::OnBnClickedCheckFinalizersp)
	ON_EN_CHANGE(IDC_DB_FINALIZERSP, OnUpdateParams)
	ON_EN_KILLFOCUS(IDC_DB_FINALIZERSP, &CPBD::OnEnKillfocusDbFinalizersp)
	ON_EN_CHANGE(IDC_DB_COMMIT_LIMIT, OnUpdateParams)
	ON_EN_CHANGE(IDC_RETRYSLEEPTIME, OnUpdateParams)
	ON_EN_CHANGE(IDC_NUMBEROFRETRIES, OnUpdateParams)

	ON_BN_CLICKED(IDC_SET_TABLES, OnBnClickedSetTables)
	ON_NOTIFY(LVN_ITEMCHANGING, IDC_LIST_UPLOAD_TABLES, &CPBD::OnLvnItemchangingListUploadTables)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPBD message handlers
BOOL CPBD::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);

	return CPropertyPage::PreTranslateMessage(pMsg);
}


BOOL CPBD::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	if(m_pcRegParamsInstancia==NULL) return FALSE;
	if(m_pcRegParams==NULL) return FALSE;

	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	// Parametros gerais da instancia
	m_dwSchedule				= m_pcRegParamsInstancia->GetSchedule();
	if (m_dwSchedule!=0)
	{
		m_CtrlChkSchedule.SetCheck(1);
	}
	else
	{
		m_CtrlChkSchedule.SetCheck(0);
		m_CtrlEditSchedule.EnableWindow(FALSE);
	}

	// Parametros da BD
	CString strDBConnectionStringEncrypt;
	CEncryptDecrypt cEncryptDecrypt;
	// DBConnectionSP
	strDBConnectionStringEncrypt=m_pcRegParams->GetDBConnectionSP();
	m_strDBConnectionViewPasswordSP=cEncryptDecrypt.DecryptPass(strDBConnectionStringEncrypt);
	m_strDBConnectionHidePasswordSP=GetDBConnectionHidePassword(m_strDBConnectionViewPasswordSP);

	// DBConnectionUploadTables
	strDBConnectionStringEncrypt=m_pcRegParams->GetDBConnectionUploadTables();
	m_strDBConnectionViewPasswordTABLES=cEncryptDecrypt.DecryptPass(strDBConnectionStringEncrypt);
	m_strDBConnectionHidePasswordTABLES=GetDBConnectionHidePassword(m_strDBConnectionViewPasswordTABLES);


	CString strAux;
	strAux.LoadString(IDS_STR_FILEIDMANAGERTYPE_LOCAL);
	((CComboBox*)GetDlgItem(IDC_COMBO_FILEIDMANAGERTYPE))->AddString(strAux);
	strAux.LoadString(IDS_STR_FILEIDMANAGERTYPE_INSTANCETYPE);
	((CComboBox*)GetDlgItem(IDC_COMBO_FILEIDMANAGERTYPE))->AddString(strAux);
	strAux.LoadString(IDS_STR_FILEIDMANAGERTYPE_GLOBAL);
	((CComboBox*)GetDlgItem(IDC_COMBO_FILEIDMANAGERTYPE))->AddString(strAux);

	m_nFileIDManagerType = m_pcRegParams->GetUseGlobalFileIDManager();

	m_strGetLastIDSP=m_pcRegParams->GetGetMaxIDSP();

	m_BFinalizerSP=m_pcRegParams->GetCallFinalizerSP();
	if (m_BFinalizerSP)
	{
		m_CtrlEditFinalizerSP.EnableWindow(TRUE);
	}
	else
	{
		m_CtrlEditFinalizerSP.EnableWindow(FALSE);
	}
	m_strFinalizerSP=m_pcRegParams->GetFinalizerSP();
	m_dwCommitLimit=m_pcRegParams->GetCommitLimit();

	m_dwRetrySleepTime=m_pcRegParams->GetRetrySleepTime();
	m_dwNumberOfRetries=m_pcRegParams->GetNumberOfRetries();


	// Preencher a lista
	PreencherSourceList();

	UpdateData(FALSE);

	OnUpdateIDC_COMBO_FILEIDMANAGERTYPE();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPBD::OnApply() 
{
    
	if(m_pcRegParamsInstancia==NULL) return FALSE;
	if(m_pcRegParams==NULL) return FALSE;

	UpdateData();

	// parametros gerais da instancia
	m_pcRegParamsInstancia->SetSchedule(m_dwSchedule );


	// parametros da BD
	CString strDBConnectionStringEncrypt;
	CEncryptDecrypt cEncryptDecrypt;
	// DBConnectionSP
	strDBConnectionStringEncrypt=cEncryptDecrypt.EncryptPass(m_strDBConnectionViewPasswordSP);
	m_pcRegParams->SetDBConnectionSP(strDBConnectionStringEncrypt);
	// DBConnectionUploadTables
	strDBConnectionStringEncrypt=cEncryptDecrypt.EncryptPass(m_strDBConnectionViewPasswordTABLES);
	m_pcRegParams->SetDBConnectionUploadTables(strDBConnectionStringEncrypt);

	m_pcRegParams->SetUseGlobalFileIDManager(m_nFileIDManagerType);

	if (m_nFileIDManagerType==eGlobalFileIDManagerLocal)
	{
		m_pcRegParams->SetGetMaxIDSP(m_strGetLastIDSP);
	}
	
	m_pcRegParams->SetCallFinalizerSP(m_BFinalizerSP);
	m_pcRegParams->SetFinalizerSP(m_strFinalizerSP);
	m_pcRegParams->SetCommitLimit(m_dwCommitLimit);
	m_pcRegParams->SetRetrySleepTime(m_dwRetrySleepTime);
	m_pcRegParams->SetNumberOfRetries(m_dwNumberOfRetries);

	RetrieveSourceList();

	m_pcRegParamsInstancia->SetParameters();
    m_pcRegParams->SetParameters();

	return CPropertyPage::OnApply();
}

void CPBD::OnUpdateParams() 
{
	SetModified();
}


void CPBD::OnBnClickedCheckSchedule()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_CtrlChkSchedule.GetCheck())
	{
		m_CtrlEditSchedule.EnableWindow(TRUE);
		m_CtrlEditSchedule.SetFocus();
		m_CtrlEditSchedule.SetSel(0,-1);
	}
	else
	{
		m_dwSchedule=0;
		m_CtrlEditSchedule.EnableWindow(FALSE);
	}
	UpdateData(FALSE);
	OnUpdateParams();
}

void CPBD::OnEnKillfocusSchedule()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_dwSchedule==0)
	{
		m_CtrlChkSchedule.SetCheck(0);
		m_CtrlEditSchedule.EnableWindow(FALSE);
	}
}


void CPBD::OnBnClickedSetSPs()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if ( (m_strDBConnectionViewPasswordSP.Compare(_T(""))==0) || (m_strDBConnectionViewPasswordSP.Find(_T("Provider="))==0) )
	{
		// String Valida
		_bstr_t bstrDBString(m_strDBConnectionViewPasswordSP);

		MyDBControl myDBControl;
		if (myDBControl.ShowDataLink(&bstrDBString))
		{
			if (m_strDBConnectionViewPasswordSP.Compare(bstrDBString)!=0)
			{
				CComBSTR Aux(bstrDBString.GetBSTR());
				m_strDBConnectionViewPasswordSP=Aux;
				m_strDBConnectionHidePasswordSP=GetDBConnectionHidePassword(m_strDBConnectionViewPasswordSP);
				UpdateData(FALSE);
				OnUpdateParams();
			}
		}
	}
	else
	{
		// String Invalida
		AfxMessageBox(IDS_STR_DBSTRING_INCONSISTENTE,MB_OK|MB_ICONINFORMATION);
		m_strDBConnectionHidePasswordSP=_T("");
		m_strDBConnectionViewPasswordSP=_T("");
		UpdateData(FALSE);
		OnUpdateParams();
	}
}


void CPBD::OnBnClickedSetTables()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if ( (m_strDBConnectionViewPasswordTABLES.Compare(_T(""))==0) || (m_strDBConnectionViewPasswordTABLES.Find(_T("Provider="))==0) )
	{
		// String Valida
		_bstr_t bstrDBString(m_strDBConnectionViewPasswordTABLES);

		MyDBControl myDBControl;
		if (myDBControl.ShowDataLink(&bstrDBString))
		{
			if (m_strDBConnectionViewPasswordTABLES.Compare(bstrDBString)!=0)
			{
				CComBSTR Aux(bstrDBString.GetBSTR());
				m_strDBConnectionViewPasswordTABLES=Aux;
				m_strDBConnectionHidePasswordTABLES=GetDBConnectionHidePassword(m_strDBConnectionViewPasswordTABLES);
				UpdateData(FALSE);
				OnUpdateParams();
			}
		}
	}
	else
	{
		// String Invalida
		AfxMessageBox(IDS_STR_DBSTRING_INCONSISTENTE,MB_OK|MB_ICONINFORMATION);
		m_strDBConnectionHidePasswordTABLES=_T("");
		m_strDBConnectionViewPasswordTABLES=_T("");
		UpdateData(FALSE);
		OnUpdateParams();
	}
}


CString CPBD::GetDBConnectionHidePassword(CString str_DBConnection_View_Password)
{
	// Obter a DBString com a Passord escondida
	CString strResult;
	int nStart = str_DBConnection_View_Password.Find(_T("Password="));
	if (nStart==-1)
	{
		// Não encontrou limite inferior, devolve a DBConnection tal como veio.
		strResult=str_DBConnection_View_Password;
	}
	else
	{
		// Encontrou limite inferior
		int nEnd  = str_DBConnection_View_Password.Find(_T(";"),nStart);
		if (nEnd==-1)
		{
			// Não encontrou limite superior
			strResult=str_DBConnection_View_Password.Left(nStart) + _T("Password=******");
		}
		else
		{
			// Encontrou limite superior
			strResult=str_DBConnection_View_Password.Left(nStart) + _T("Password=******") + str_DBConnection_View_Password.Right(str_DBConnection_View_Password.GetLength()-nEnd);
		}
	}

	return strResult;
}
void CPBD::OnBnClickedCheckFinalizersp()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_BFinalizerSP)
	{
		m_CtrlEditFinalizerSP.EnableWindow(TRUE);
		m_CtrlEditFinalizerSP.SetFocus();
		m_CtrlEditFinalizerSP.SetSel(0,-1);
	}
	else
	{
		m_CtrlEditFinalizerSP.EnableWindow(FALSE);
	}
	UpdateData(FALSE);
	OnUpdateParams();
}

void CPBD::OnEnKillfocusDbFinalizersp()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_strFinalizerSP.Compare(_T(""))==0)
	{
		m_BFinalizerSP=FALSE;
		m_CtrlEditFinalizerSP.EnableWindow(FALSE);
		UpdateData(FALSE);
	}
}

void CPBD::OnUpdateIDC_COMBO_FILEIDMANAGERTYPE()
{
	UpdateData();
	
	switch(m_nFileIDManagerType)
	{
	case eGlobalFileIDManagerLocal:
		{
			m_CtrlEditGetLastIDSP.EnableWindow(TRUE);
			m_strGetLastIDSP=m_pcRegParams->GetGetMaxIDSP();
			break;
		}
	case eGlobalFileIDManagerTypeInstance:
		{
			m_CtrlEditGetLastIDSP.EnableWindow(FALSE);

			vecCString	vetTypeInstanceSP;
			vetTypeInstanceSP=m_pcRegGlobalFileIDManager->GetTypeInstancesManagersIDSPList();

			CString strTypeInstance;
			CString strLastIDSP;
			CString strAux;
			for (int nItem=0;nItem<vetTypeInstanceSP.size();++nItem)
			{
				strAux=vetTypeInstanceSP[nItem];

				int nPosToken=strAux.Find(PARAMETER_SEPARATOR);

				if ( -1 == nPosToken )
				{
					strTypeInstance=strAux;
				}
				else
				{
					strTypeInstance=strAux.Left(nPosToken);        
					strLastIDSP=strAux.Right(strAux.GetLength()-nPosToken-1);
				}

				if (strTypeInstance.Compare(m_strTipoInstancia)==0)
				{
					m_strGetLastIDSP=strLastIDSP;
				}
			}
			break;
		}
	case eGlobalFileIDManagerGlobal:
		{
			m_CtrlEditGetLastIDSP.EnableWindow(FALSE);
			m_strGetLastIDSP = m_pcRegGlobalFileIDManager->GetGlobalManagerIDSP();
			break;
		}
	default:
		break;
	}
	UpdateData(FALSE);
	OnUpdateParams();
}

void CPBD::PreencherSourceList()
{
	for (int nIndex=0;nIndex<m_vetUploadTables.size();++nIndex)
	{
		m_vetstrArray[nIndex]=(m_vetUploadTables[nIndex]).strRegValue;
	}
}

void CPBD::RetrieveSourceList()
{
	for (int nIndex=0;nIndex<m_vetUploadTables.size();++nIndex)
	{
		(m_vetUploadTables[nIndex]).strRegValue=m_vetstrArray[nIndex];
	}

	m_pcRegParams->SetUploadTables(m_vetUploadTables);
}

void CPBD::OnLvnItemchangingListUploadTables(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	// TODO: Add your control notification handler code here
	OnUpdateParams();
	*pResult = 0;
}


void CPBD::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	// Tooltips
	m_toolTip.AddTool( GetDlgItem(IDC_SCHEDULE), IDS_IDC_SCHEDULE);
	m_toolTip.AddTool( GetDlgItem(IDC_SET_SPS), IDS_IDC_SET_SPS);
	m_toolTip.AddTool( GetDlgItem(IDC_DB_GET_MAXIDSP), IDS_IDC_DB_GET_MAXIDSP);
	m_toolTip.AddTool( GetDlgItem(IDC_DB_FINALIZERSP), IDS_IDC_DB_FINALIZERSP);
	m_toolTip.AddTool( GetDlgItem(IDC_SET_TABLES), IDS_IDC_SET_TABLES);
	m_toolTip.AddTool( GetDlgItem(IDC_DB_COMMIT_LIMIT), IDS_IDC_DB_COMMIT_LIMIT);
	m_toolTip.AddTool( GetDlgItem(IDC_NUMBEROFRETRIES), IDS_IDC_NUMBEROFRETRIES);
	m_toolTip.AddTool( GetDlgItem(IDC_RETRYSLEEPTIME), IDS_IDC_RETRYSLEEPTIME);
	m_toolTip.AddTool( GetDlgItem(IDC_COMBO_FILEIDMANAGERTYPE), IDS_IDC_COMBO_FILEIDMANAGERTYPE);
	m_toolTip.AddTool( GetDlgItem(IDC_LIST_UPLOAD_TABLES), IDS_IDC_LIST_UPLOAD_TABLES);
}