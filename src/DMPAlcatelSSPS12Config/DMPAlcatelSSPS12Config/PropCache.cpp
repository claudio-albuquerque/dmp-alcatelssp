// PropCache.cpp : implementation file
//

#include "stdafx.h"
#include "PropCache.h"

#include ".\Shared\Source\MyDBControl.h"					// Para StringConnection
#include ".\Shared\Source\EncryptDecrypt.h"					// Para Encriptação


// CPropCache dialog

IMPLEMENT_DYNAMIC(CPropCache, CPropertyPage)
CPropCache::CPropCache()
	: CPropertyPage(CPropCache::IDD)
	, m_bPhoneNumberCacheSP(FALSE)
	, m_bDateCacheSP(FALSE)
	, m_bPlanoNumeracaoCacheSP(FALSE)
	, m_bLocalAndWorldNumberingPlanSP(FALSE)
	, m_nRenewCacheSchedule(0)
	, m_cTimeCacheStartTime(0)
	, m_strDBConnectionHidePassword(_T(""))
	, m_strDBConnectionViewPassword(_T(""))
{
}

CPropCache::~CPropCache()
{
}

void CPropCache::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//Page "General"
	DDX_Check(pDX, IDC_CHECK_PHONENUMBER_CACHESP, m_bPhoneNumberCacheSP);
	DDX_Check(pDX, IDC_CHECK_DATE_CACHESP, m_bDateCacheSP);
	DDX_Check(pDX, IDC_CHECK_NUMBERINGPLAN_CACHESP, m_bPlanoNumeracaoCacheSP);
	DDX_Check(pDX, IDC_CHECK_LOCALANDWORLDNUMBERINGPLAN_SP, m_bLocalAndWorldNumberingPlanSP);
	DDX_Text(pDX, IDC_PHONENUMBER_CACHESP, m_strPhoneNumberCacheSP);
	DDX_Text(pDX, IDC_DATE_CACHESP, m_strDateCacheSP);
	DDX_Text(pDX, IDC_NUMBERINGPLAN_CACHESP, m_strPlanoNumeracaoCacheSP);
	DDX_Text(pDX, IDC_LOCALNUMBERINGPLAN_SP, m_strLocalNumberingPlanSP);
	DDX_Text(pDX, IDC_WORLDNUMBERINGPLAN_SP, m_strWorldNumberingPlanSP);
	DDX_Text(pDX, IDC_GENERAL_DBSTRING, m_strDBConnectionHidePassword);
	DDX_CBIndex(pDX, IDC_COMBO_RENEWCACHESCHEDULE, m_nRenewCacheSchedule);	// m_dwRenewCacheSCHEDULE
	// m_dwRenewCacheStartTime

	// Settings
	DDX_Control(pDX, IDC_PHONENUMBER_CACHESP, m_editPhoneNumberCacheSP);
	DDX_Control(pDX, IDC_DATE_CACHESP, m_editDateCacheSP);
	DDX_Control(pDX, IDC_NUMBERINGPLAN_CACHESP, m_editPlanoNumeracaoCacheSP);
	DDX_Control(pDX, IDC_LOCALNUMBERINGPLAN_SP, m_editLocalNumberingPlanSP);
	DDX_Control(pDX, IDC_WORLDNUMBERINGPLAN_SP, m_editWorldNumberingPlanSP);
	DDX_Control(pDX, IDC_SET, m_BTSet);
	DDX_Control(pDX, IDC_COMBO_RENEWCACHESCHEDULE, m_CtrlComboRenewCacheSchedule);
	DDX_Control(pDX, IDC_DATETIMEPICKER_RENEWCACHE_STARTTIME, m_CtrlDtPkRenewCacheStartTime);
	DDX_DateTimeCtrl(pDX, IDC_DATETIMEPICKER_RENEWCACHE_STARTTIME, m_cTimeCacheStartTime);
}


BEGIN_MESSAGE_MAP(CPropCache, CPropertyPage)
	// Page "General"
	// Cache
	ON_BN_CLICKED(IDC_CHECK_PHONENUMBER_CACHESP, OnBnClickedCheckPhonenumberCachesp)
	ON_BN_CLICKED(IDC_CHECK_DATE_CACHESP, OnBnClickedCheckDateCachesp)
	ON_BN_CLICKED(IDC_CHECK_NUMBERINGPLAN_CACHESP, OnBnClickedCheckNumberingplanCachesp)
	ON_EN_CHANGE(IDC_PHONENUMBER_CACHESP, OnUpdateParams)
	ON_EN_CHANGE(IDC_DATE_CACHESP, OnUpdateParams)
	ON_EN_CHANGE(IDC_NUMBERINGPLAN_CACHESP, OnUpdateParams)
	// DBConnectionString
	ON_CBN_SELCHANGE(IDC_COMBO_RENEWCACHESCHEDULE, OnUpdateParams)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DATETIMEPICKER_RENEWCACHE_STARTTIME, OnDtnDatetimechangeDatetimepickerRenewcacheStarttime)
	ON_EN_CHANGE(IDC_LOCALNUMBERINGPLAN_SP, OnUpdateParams)
	ON_EN_CHANGE(IDC_WORLDNUMBERINGPLAN_SP, OnUpdateParams)
	// Settings
	ON_BN_CLICKED(IDC_SET, OnBnClickedSet)

	ON_BN_CLICKED(IDC_CHECK_LOCALANDWORLDNUMBERINGPLAN_SP, &CPropCache::OnBnClickedCheckLocalandworldnumberingplanSp)
END_MESSAGE_MAP()


//////////////////////////////////////////////////////////////////////////
// CPropCache message handlers
BOOL CPropCache::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);
	return CPropertyPage::PreTranslateMessage(pMsg);
}


BOOL CPropCache::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Ler do registry
	m_cRegParamsGeneralCache.LoadParameters();

	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	// Preencher a "Page" General
	PreencherPageGeneral();

	// Update dos Dados
	UpdateData(FALSE);

	UpdateControlos();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

//////////////////////////////////////////////////////////////////////////
void CPropCache::SetCacheFlagRegistry2Ctrls()
{
	m_bPhoneNumberCacheSP				= (m_dwCacheFlag & DEF_PhoneNumberCacheSP)				? TRUE : FALSE ;
	m_bDateCacheSP						= (m_dwCacheFlag & DEF_DateCacheSP)						? TRUE : FALSE ;
	m_bPlanoNumeracaoCacheSP			= (m_dwCacheFlag & DEF_PlanoNumeracaoCacheSP)			? TRUE : FALSE ; 
	m_bLocalAndWorldNumberingPlanSP		= (m_dwCacheFlag & DEF_LocalAndWorldNumberingPlanSP)	? TRUE : FALSE ;
}

void CPropCache::PreencherPageGeneral()
{
	//////////////////////////////////////////////////////////////////////////
	// Cache
	//////////////////////////////////////////////////////////////////////////
	for(int nAux=0; nAux<NUM_RENEWCACHESCHEDULE; nAux++)
	{
		((CComboBox*)GetDlgItem(IDC_COMBO_RENEWCACHESCHEDULE))->AddString(pchRenewCacheSCHEDULEDesc[nAux]);
	}

	m_dwCacheFlag=m_cRegParamsGeneralCache.GetCacheFlag();
	SetCacheFlagRegistry2Ctrls();
	m_strPhoneNumberCacheSP=m_cRegParamsGeneralCache.GetPhoneNumberCacheSP();
	m_strDateCacheSP=m_cRegParamsGeneralCache.GetDateCacheSP();
	m_strPlanoNumeracaoCacheSP=m_cRegParamsGeneralCache.GetPlanoNumeracaoCacheSP();
	m_strLocalNumberingPlanSP=m_cRegParamsGeneralCache.GetLocalNumberingPlanSP();
	m_strWorldNumberingPlanSP=m_cRegParamsGeneralCache.GetWorldNumberingPlanSP();
	// ConnectionString
	CString strDBConnectionStringEncrypt=m_cRegParamsGeneralCache.GetDBConnection();
	CEncryptDecrypt cEncryptDecrypt;
	m_strDBConnectionViewPassword=cEncryptDecrypt.DecryptPass(strDBConnectionStringEncrypt);
	m_strDBConnectionHidePassword=GetDBConnectionHidePassword(m_strDBConnectionViewPassword);

	m_nRenewCacheSchedule=GetIndexComboRenewCacheSCHEDULE(m_cRegParamsGeneralCache.GetRenewCacheSCHEDULE());
	m_cTimeCacheStartTime=m_cRegParamsGeneralCache.GetRenewCacheStartTime();
}

void CPropCache::GetCacheFlagCtrls2Registry()
{
	(m_bPhoneNumberCacheSP) ? m_dwCacheFlag|=DEF_PhoneNumberCacheSP : m_dwCacheFlag&=~DEF_PhoneNumberCacheSP ;
	(m_bDateCacheSP) ? m_dwCacheFlag|=DEF_DateCacheSP : m_dwCacheFlag&=~DEF_DateCacheSP ;
	(m_bPlanoNumeracaoCacheSP) ? m_dwCacheFlag|=DEF_PlanoNumeracaoCacheSP : m_dwCacheFlag&=~DEF_PlanoNumeracaoCacheSP ;
	(m_bLocalAndWorldNumberingPlanSP) ? m_dwCacheFlag|=DEF_LocalAndWorldNumberingPlanSP : m_dwCacheFlag&=~DEF_LocalAndWorldNumberingPlanSP ;
}

BOOL CPropCache::OnApply()
{
	// TODO: Add your control notification handler code here
	UpdateData();

	//////////////////////////////////////////////////////////////////////////
	// Cache
	//////////////////////////////////////////////////////////////////////////
	GetCacheFlagCtrls2Registry();
	m_cRegParamsGeneralCache.SetCacheFlag(m_dwCacheFlag);					//CacheFlag
	m_cRegParamsGeneralCache.SetPhoneNumberCacheSP(m_strPhoneNumberCacheSP);
	m_cRegParamsGeneralCache.SetDateCacheSP(m_strDateCacheSP);
	m_cRegParamsGeneralCache.SetPlanoNumeracaoCacheSP(m_strPlanoNumeracaoCacheSP);
	m_cRegParamsGeneralCache.SetLocalNumberingPlanSP(m_strLocalNumberingPlanSP);
	m_cRegParamsGeneralCache.SetWorldNumberingPlanSP(m_strWorldNumberingPlanSP);
	// ConnectionString
	CEncryptDecrypt cEncryptDecrypt;
	CString strDBConnectionStringEncrypt(cEncryptDecrypt.EncryptPass(m_strDBConnectionViewPassword));
	m_cRegParamsGeneralCache.SetDBConnection(strDBConnectionStringEncrypt);

	m_cRegParamsGeneralCache.SetRenewCacheSCHEDULE(SetIndexComboRenewCacheSCHEDULE(m_nRenewCacheSchedule));
	m_cRegParamsGeneralCache.SetRenewCacheStartTime(m_cTimeCacheStartTime.GetTime());


	m_cRegParamsGeneralCache.SetParameters();

	GetParent()->GetDlgItem(IDAPPLY)->EnableWindow(FALSE);	// "UnEnablar" o Apply
	return CPropertyPage::OnApply();
}


void CPropCache::OnBnClickedSet()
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


void CPropCache::OnUpdateParams()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	GetParent()->GetDlgItem(IDAPPLY)->EnableWindow(TRUE);		// "Enablar" o Apply
}

void CPropCache::UpdateControlos()
{
	UpdateData(TRUE);

	//////////////////////////////////////////////////////////////////////////
	// Cache
	//////////////////////////////////////////////////////////////////////////
	if (!( (m_bPhoneNumberCacheSP) || (m_bDateCacheSP) || (m_bPlanoNumeracaoCacheSP) || (m_bLocalAndWorldNumberingPlanSP) ))
	{
		m_BTSet.EnableWindow(FALSE);
		m_CtrlComboRenewCacheSchedule.EnableWindow(FALSE);
		m_CtrlDtPkRenewCacheStartTime.EnableWindow(FALSE);
	}
	else
	{
		m_BTSet.EnableWindow(TRUE);
		m_CtrlComboRenewCacheSchedule.EnableWindow(TRUE);
		m_CtrlDtPkRenewCacheStartTime.EnableWindow(TRUE);
	}


	(m_bPhoneNumberCacheSP) ? m_editPhoneNumberCacheSP.EnableWindow(TRUE) : m_editPhoneNumberCacheSP.EnableWindow(FALSE);
	(m_bDateCacheSP) ? m_editDateCacheSP.EnableWindow(TRUE) : m_editDateCacheSP.EnableWindow(FALSE);
	(m_bPlanoNumeracaoCacheSP) ? m_editPlanoNumeracaoCacheSP.EnableWindow(TRUE) : m_editPlanoNumeracaoCacheSP.EnableWindow(FALSE);
	if (m_bLocalAndWorldNumberingPlanSP)
	{
		m_editLocalNumberingPlanSP.EnableWindow(TRUE);
		m_editWorldNumberingPlanSP.EnableWindow(TRUE);
	}
	else
	{
		m_editLocalNumberingPlanSP.EnableWindow(FALSE);
		m_editWorldNumberingPlanSP.EnableWindow(FALSE);
	}

	UpdateData(FALSE);
}


void CPropCache::OnBnClickedCheckPhonenumberCachesp()
{
	// TODO: Add your control notification handler code here
	UpdateControlos();
	OnUpdateParams();
}

void CPropCache::OnBnClickedCheckDateCachesp()
{
	// TODO: Add your control notification handler code here
	UpdateControlos();
	OnUpdateParams();
}

void CPropCache::OnBnClickedCheckNumberingplanCachesp()
{
	// TODO: Add your control notification handler code here
	UpdateControlos();
	OnUpdateParams();
}

void CPropCache::OnBnClickedCheckLocalandworldnumberingplanSp()
{
	// TODO: Add your control notification handler code here
	UpdateControlos();
	OnUpdateParams();
}

int CPropCache::GetIndexComboRenewCacheSCHEDULE(DWORD dw_time)
{
	//
	if (dw_time==600000)
	{
		return 0;
	}
	if (dw_time==1800000)
	{
		return 1;
	}
	if (dw_time==3600000)
	{
		return 2;
	}
	if (dw_time==7200000)
	{
		return 3;
	}
	if (dw_time==18000000)
	{
		return 4;
	}
	if (dw_time==21600000)
	{
		return 5;
	}
	if (dw_time==28800000)
	{
		return 6;
	}
	if (dw_time==43200000)
	{
		return 7;
	}
	if (dw_time==86400000)
	{
		return 8;
	}
	if (dw_time==172800000)
	{
		return 9;
	}

	return -1;
}


DWORD CPropCache::SetIndexComboRenewCacheSCHEDULE(int n_combo_nivel)
{
	//
	if (n_combo_nivel==0)
	{
		return 600000;
	}
	if (n_combo_nivel==1)
	{
		return 1800000;
	}
	if (n_combo_nivel==2)
	{
		return 3600000;
	}
	if (n_combo_nivel==3)
	{
		return 7200000;
	}
	if (n_combo_nivel==4)
	{
		return 18000000;
	}
	if (n_combo_nivel==5)
	{
		return 21600000;
	}
	if (n_combo_nivel==6)
	{
		return 28800000;
	}
	if (n_combo_nivel==7)
	{
		return 43200000;
	}
	if (n_combo_nivel==8)
	{
		return 86400000;
	}
	if (n_combo_nivel==9)
	{
		return 172800000;
	}

	return 0;
}

void CPropCache::OnDtnDatetimechangeDatetimepickerRenewcacheStarttime(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	// TODO: Add your control notification handler code here
	OnUpdateParams();
	*pResult = 0;
}

CString CPropCache::GetDBConnectionHidePassword(CString str_DBConnection_View_Password)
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

void CPropCache::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	// Tooltips
	m_toolTip.AddTool( GetDlgItem(IDC_COMBO_RENEWCACHESCHEDULE), IDS_IDC_COMBO_RENEWCACHESCHEDULE);
	m_toolTip.AddTool( GetDlgItem(IDC_DATETIMEPICKER_RENEWCACHE_STARTTIME), IDS_IDC_DATETIMEPICKER_RENEWCACHE_STARTTIME);
	m_toolTip.AddTool( GetDlgItem(IDC_SET), IDS_IDC_SET_INSTANCE);

	m_toolTip.AddTool( GetDlgItem(IDC_CHECK_PHONENUMBER_CACHESP), IDS_IDC_CHECK_PHONENUMBER_CACHESP);
	m_toolTip.AddTool( GetDlgItem(IDC_PHONENUMBER_CACHESP), IDS_IDC_PHONENUMBER_CACHESP);

	m_toolTip.AddTool( GetDlgItem(IDC_CHECK_DATE_CACHESP), IDS_IDC_CHECK_DATE_CACHESP);
	m_toolTip.AddTool( GetDlgItem(IDC_DATE_CACHESP), IDS_IDC_DATE_CACHESP);

	m_toolTip.AddTool( GetDlgItem(IDC_CHECK_NUMBERINGPLAN_CACHESP), IDS_IDC_CHECK_NUMBERINGPLAN_CACHESP);
	m_toolTip.AddTool( GetDlgItem(IDC_NUMBERINGPLAN_CACHESP), IDS_IDC_NUMBERINGPLAN_CACHESP);
	
	m_toolTip.AddTool( GetDlgItem(IDC_CHECK_LOCALANDWORLDNUMBERINGPLAN_SP), IDS_IDC_CHECK_LOCALANDWORLDNUMBERINGPLAN_SP);
	m_toolTip.AddTool( GetDlgItem(IDC_LOCALNUMBERINGPLAN_SP), IDS_IDC_LOCALNUMBERINGPLAN_SP);
	m_toolTip.AddTool( GetDlgItem(IDC_WORLDNUMBERINGPLAN_SP), IDS_IDC_WORLDNUMBERINGPLAN_SP);
	

}


