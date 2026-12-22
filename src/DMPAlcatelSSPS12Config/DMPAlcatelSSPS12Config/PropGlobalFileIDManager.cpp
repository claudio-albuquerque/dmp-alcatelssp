// PropGlobalFileIDManager.cpp : implementation file
//

#include "stdafx.h"
#include "PropGlobalFileIDManager.h"

#include ".\Shared\Source\MyDBControl.h"					// Para StringConnection
#include ".\Shared\Source\EncryptDecrypt.h"					// Para Encriptação

#include ".\Shared\ListCtrl\DemoEditBox.h"					// Para a ListCtrl


//////////////////////////////////////////////////////////////////////////
// CPropGlobalFileIDManager dialog
IMPLEMENT_DYNAMIC(CPropGlobalFileIDManager, CPropertyPage)

CPropGlobalFileIDManager::CPropGlobalFileIDManager()
	: CPropertyPage(CPropGlobalFileIDManager::IDD),
	m_strGlobalLastIDSP(_T("")),
	m_strDBConnectionHidePassword(_T("")),
	m_strDBConnectionViewPassword(_T(""))
{
	CString strFirstColumn;
	CString strSecondColumn;
	strFirstColumn.LoadString(IDS_LISTOPTIONS_ATTRIBUTE_TEXT_TYPEINSTANCESP);
	strSecondColumn.LoadString(IDS_LISTOPTIONS_ATTRIBUTE_VALUE_TYPEINSTANCESP);
	m_cListTypeInstanceLastIDSP.SetColumnTitles(strFirstColumn,strSecondColumn);
}

CPropGlobalFileIDManager::~CPropGlobalFileIDManager()
{
}

void CPropGlobalFileIDManager::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_GLOBAL_LASTID_SP, m_strGlobalLastIDSP);

	DDX_Control(pDX, IDC_LIST_TYPEINSTANCE_LASTID_SP, m_cListTypeInstanceLastIDSP);
	if (!pDX->m_bSaveAndValidate)
	{
		//Remove any items which may be in the control already
		m_cListTypeInstanceLastIDSP.DeleteAllItems();

		//Add an edit box to the control
		m_nArray[INDEX_A] = m_cListTypeInstanceLastIDSP.InsertItem(INDEX_A, HKEY_STR_CENTRAL_TYPE_A, 1);
		m_cListTypeInstanceLastIDSP.AddEditBox(m_nArray[INDEX_A], RUNTIME_CLASS(CDemoEdit));

		m_nArray[INDEX_B] = m_cListTypeInstanceLastIDSP.InsertItem(INDEX_B, HKEY_STR_CENTRAL_TYPE_B, 1);
		m_cListTypeInstanceLastIDSP.AddEditBox(m_nArray[INDEX_B], RUNTIME_CLASS(CDemoEdit));
	}
	//Try out the DDX functions
	DDX_ListEdit (pDX, IDC_LIST_TYPEINSTANCE_LASTID_SP, INDEX_A, m_strArray[INDEX_A]);
	DDX_ListEdit (pDX, IDC_LIST_TYPEINSTANCE_LASTID_SP, INDEX_B, m_strArray[INDEX_B]);

	DDX_Text(pDX, IDC_LASTID_SP_DBSTRING, m_strDBConnectionHidePassword);
}



BEGIN_MESSAGE_MAP(CPropGlobalFileIDManager, CPropertyPage)
	ON_EN_CHANGE(IDC_GLOBAL_LASTID_SP, OnUpdateParams)
	ON_NOTIFY(LVN_ITEMCHANGING, IDC_LIST_TYPEINSTANCE_LASTID_SP, &CPropGlobalFileIDManager::OnLvnItemchangingListTypeinstanceLastidSp)
	ON_BN_CLICKED(IDC_SET, OnBnClickedSet)
	
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPropGlobalFileIDManager message handlers
BOOL CPropGlobalFileIDManager::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);
	return CPropertyPage::PreTranslateMessage(pMsg);
}

BOOL CPropGlobalFileIDManager::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	// Ler do registry
	m_cRegParams.LoadParameters();


	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	m_strGlobalLastIDSP	= m_cRegParams.GetGlobalManagerIDSP();

	// Preencher a lista
	PreencherSourceList();

	// ConnectionString
	CString strDBConnectionStringEncrypt=m_cRegParams.GetDBConnectionSP();
	CEncryptDecrypt cEncryptDecrypt;
	m_strDBConnectionViewPassword=cEncryptDecrypt.DecryptPass(strDBConnectionStringEncrypt);
	m_strDBConnectionHidePassword=GetDBConnectionHidePassword(m_strDBConnectionViewPassword);


    UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPropGlobalFileIDManager::OnApply() 
{
    UpdateData();
	CString strAux;

	m_cRegParams.SetGlobalManagerIDSP(m_strGlobalLastIDSP);

	RetrieveSourceList();

	// ConnectionString
	CEncryptDecrypt cEncryptDecrypt;
	CString strDBConnectionStringEncrypt(cEncryptDecrypt.EncryptPass(m_strDBConnectionViewPassword));
	m_cRegParams.SetDBConnectionSP(strDBConnectionStringEncrypt);


	m_cRegParams.SetParameters();
	return CPropertyPage::OnApply();
}


void CPropGlobalFileIDManager::OnBnClickedSet()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if ( (m_strDBConnectionViewPassword.Compare(_T(""))==0) || (m_strDBConnectionViewPassword.Find(_T("Provider="))==0) )
	{
		// String Valida
		_bstr_t bstrDBString(m_strDBConnectionViewPassword);

		MyDBControl myDBControl;
		if (myDBControl.ShowDataLink(&bstrDBString))
		{
			if (m_strDBConnectionViewPassword.Compare(bstrDBString)!=0)
			{
				CComBSTR Aux(bstrDBString.GetBSTR());
				m_strDBConnectionViewPassword=Aux;
				m_strDBConnectionHidePassword=GetDBConnectionHidePassword(m_strDBConnectionViewPassword);
				UpdateData(FALSE);
				OnUpdateParams();
			}
		}
	}
	else
	{
		// String Invalida
		AfxMessageBox(IDS_STR_DBSTRING_INCONSISTENTE,MB_OK|MB_ICONINFORMATION);
		m_strDBConnectionHidePassword=_T("");
		m_strDBConnectionViewPassword=_T("");
		UpdateData(FALSE);
		OnUpdateParams();
	}
}

void CPropGlobalFileIDManager::OnUpdateParams() 
{
    GetParent()->GetDlgItem(IDAPPLY)->EnableWindow(TRUE);		// "Enablar" o Apply
}


void CPropGlobalFileIDManager::PreencherSourceList()
{
	vecCString	vetTypeInstanceSP;
	vetTypeInstanceSP=m_cRegParams.GetTypeInstancesManagersIDSPList();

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

		// Insere na Lista
		for (int n=0;n<m_cListTypeInstanceLastIDSP.GetItemCount();++n)
		{
			if ( m_cListTypeInstanceLastIDSP.GetItemText(n,0).Compare(strTypeInstance)==0 )
			{
				m_strArray[n]=strLastIDSP;
			}	
		}
	}
}


void CPropGlobalFileIDManager::RetrieveSourceList()
{
	int nCount;
	nCount=m_cListTypeInstanceLastIDSP.GetItemCount();

	CString strParcial;
	vecCString	vetTypeInstanceSP;
	
	CString strTipoInstancia;
	CString strTypeInstanceLastIDSP;
	for (int i=0;i<nCount;++i)
	{
		strTipoInstancia=m_cListTypeInstanceLastIDSP.GetItemText(i,0);
		strTypeInstanceLastIDSP=m_cListTypeInstanceLastIDSP.GetItemText(i,1);
		strParcial.Format(_T("%s%s%s"),strTipoInstancia,PARAMETER_SEPARATOR,strTypeInstanceLastIDSP);
		vetTypeInstanceSP.push_back(strParcial);
	}

	m_cRegParams.SetTypeInstancesManagersIDSPList(vetTypeInstanceSP);
}


CString CPropGlobalFileIDManager::GetDBConnectionHidePassword(CString str_DBConnection_View_Password)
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

void CPropGlobalFileIDManager::OnLvnItemchangingListTypeinstanceLastidSp(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	
	// TODO: Add your control notification handler code here
	OnUpdateParams();
	*pResult = 0;
}


void CPropGlobalFileIDManager::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	// Tooltips
	m_toolTip.AddTool( GetDlgItem(IDC_GLOBAL_LASTID_SP), IDS_IDC_GLOBAL_LASTID_SP);
	m_toolTip.AddTool( GetDlgItem(IDC_LIST_TYPEINSTANCE_LASTID_SP), IDS_IDC_LIST_TYPEINSTANCE_LASTID_SP);
	m_toolTip.AddTool( GetDlgItem(IDC_SET), IDS_IDC_SET_DBSTRING_LASTID_SP);

}
