// PropGeneral.cpp : implementation file
//

#include "stdafx.h"
#include "PropConfig.h"

// Para "Configurar"
#include ".\Shared\Source\BannerPSheet.h"
#include "PBD.h"						// BD
#include "PPerformance.h"				// Performance
#include "PFiles.h"						// Files
#include "PCDRs.h"						// CDRs (vem da propria instancia)

//Para "Adicionar" e "Alterar"
#include "AddAltCentralDlg.h"



////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------
// Page: Base de Dados
//Detailed_Billing
#define REG_KEY_BD_UPLOADTABLENAME_DB							_T("UploadTableName_DB")
#define REG_KEY_BD_UPLOADTABLENAME_DBIN							_T("UploadTableName_DBIN")
//Toll_Ticketing
#define REG_KEY_BD_UPLOADTABLENAME_TTK							_T("UploadTableName_TTK")




//////////////////////////////////////////////////////////////////////////
// CPropConfig dialog
//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC(CPropConfig, CPropertyPage)
CPropConfig::CPropConfig()
	: CPropertyPage(CPropConfig::IDD)
{
}

CPropConfig::~CPropConfig()
{
}

void CPropConfig::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//Page "General"
	DDX_FileEditCtrl(pDX, IDC_LOG_DIR, m_fileeditctrlLogDir, FEC_FILEOPEN);
	DDX_Text(pDX, IDC_LOGNDAYS, m_nLogNDays);

	// Settings
	DDX_Control(pDX, IDC_COMBO_LISTA_TIPOINSTANCIA, m_ctrlComboListaTipoInstancia);
	DDX_Control(pDX, IDC_COMBO_LISTACENTRAIS, m_ctrlComboListaInstancia);
	DDX_Control(pDX, IDC_ALTERAR, m_BTAlterar);
	DDX_Control(pDX, IDC_REMOVE, m_BTRemover);
	DDX_Control(pDX, IDC_CONFIG, m_BTConf);
}


BEGIN_MESSAGE_MAP(CPropConfig, CPropertyPage)
	// Log
	ON_EN_CHANGE(IDC_LOG_DIR, OnUpdateParams)
	ON_EN_CHANGE(IDC_LOGNDAYS, OnUpdateParams)

	// Settings
	ON_BN_CLICKED(IDC_ADD, OnBnClickedAdd)
	ON_BN_CLICKED(IDC_ALTERAR, OnBnClickedAlterar)
	ON_BN_CLICKED(IDC_REMOVE, OnBnClickedRemove)
	ON_BN_CLICKED(IDC_CONFIG, OnBnClickedConfig)

	// Outros
	ON_CBN_SELCHANGE(IDC_COMBO_LISTA_TIPOINSTANCIA, OnCbnSelchangeComboListaTipoinstancia)
END_MESSAGE_MAP()


//////////////////////////////////////////////////////////////////////////
// CPropConfig message handlers
BOOL CPropConfig::PreTranslateMessage( MSG *pMsg )
{
	m_toolTip.RelayEvent(pMsg);

	return CPropertyPage::PreTranslateMessage(pMsg);
}


BOOL CPropConfig::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Ler do registry
	m_cRegParamsLogService.LoadParameters();

	m_fileeditctrlLogDir.SetButtonImage(NULL, 0);
	m_fileeditctrlLogDir.ModifyFlags(FEC_FILEOPEN, FEC_FOLDER);

	//////////////////////////////////////////////////////////////////////////
	// Tooltips
	PreencherToolTips();

	// Preencher mapas do Registry (TipoIntancia/Instancias)
	PreencherMapasRegistry();

	// Preencher a ComboBox com as Centrais
	PreencherComboBoxTipoInstancia();

	// Preencher a ComboBox com as Centrais
	PreencherComboBoxCentrais();

	// Preencher a "Page" General
	PreencherPageGeneral();

	// Update dos Dados
	UpdateData(FALSE);

	return TRUE;  // return TRUE  unless you set the focus to a control
}


//////////////////////////////////////////////////////////////////////////
void CPropConfig::PreencherPageGeneral()
{
	m_fileeditctrlLogDir.SetWindowText(m_cRegParamsLogService.GetLogDir());
	m_nLogNDays	= m_cRegParamsLogService.GetLogNDays();
}



void CPropConfig::PageConfig(CString strTipoInstancia,CString strInstancia,CString str_SubPage_BD,CString str_SubPage_Files,vecSTRUCTCAPKEYVALUE vet_Cap_Key_Value)
{
	CReadParametersGlobalFileIDManager cRegGlobalFileIDManager;
	cRegGlobalFileIDManager.LoadParameters();

	CReadParametersBD cRegParamsBD;
	CString strCentralLocationBD=_T("");
	strCentralLocationBD=_T("\\")+strTipoInstancia+_T("\\")+strInstancia+_T("\\")+str_SubPage_BD;
	cRegParamsBD.SetCentralLocation(strCentralLocationBD);
	bool bResBD=cRegParamsBD.CreateRegistryValues();
	cRegParamsBD.SetUploadTables(vet_Cap_Key_Value);

	CReadParametersFiles cRegParamsFiles;
	CString strCentralLocationFiles=_T("");
	strCentralLocationFiles=_T("\\")+strTipoInstancia+_T("\\")+strInstancia+_T("\\")+str_SubPage_Files;
	cRegParamsFiles.SetCentralLocation(strCentralLocationFiles);
	bool bResFiles=cRegParamsFiles.CreateRegistryValues();

	CReadParametersInstanceGeneral cRegParametersInstanciaGeneral;						// For Schedule(BD) and for Other Parameters
	CString strCentralLocation=_T("");
	strCentralLocation=_T("\\")+strTipoInstancia+_T("\\")+strInstancia;
	cRegParametersInstanciaGeneral.SetCentralLocation(strCentralLocation);
	bool bResInstanciaGeneral=cRegParametersInstanciaGeneral.CreateRegistryValues();

	if ((bResFiles ) && (bResBD) && (bResInstanciaGeneral))
	{
		cRegParamsBD.LoadParameters();
		cRegParamsFiles.LoadParameters();
		cRegParametersInstanciaGeneral.LoadParameters();

		CString strTitulo=TITLEBANNER;
		strTitulo=strTitulo+_T(": ")+strTipoInstancia+_T(" - ")+strInstancia;
		CBannerPSheet cPSheet(strTitulo, NULL);
		CPBD cPageBD;
		CPPerformance cPagePerformance;
		CPFiles cPageFiles;
		CPCDRs cPageCDRs;

		// Tirar o botão de Help
		cPSheet.m_psh.dwFlags &= ~PSH_HASHELP;
		cPageBD.m_psp.dwFlags &= ~PSP_HASHELP;
		cPagePerformance.m_psp.dwFlags &= ~PSP_HASHELP;
		cPageFiles.m_psp.dwFlags &= ~PSP_HASHELP;
		cPageCDRs.m_psp.dwFlags &= ~PSP_HASHELP;

		cPageBD.m_pcRegGlobalFileIDManager= &cRegGlobalFileIDManager;
		cPageBD.m_pcRegParams = &cRegParamsBD;
		cPageBD.m_pcRegParamsInstancia = &cRegParametersInstanciaGeneral;				// Para o Schedule
		cPagePerformance.m_pcRegParamsInstancia = &cRegParametersInstanciaGeneral;		// Para os restantes
		cPageFiles.m_pcRegParams = &cRegParamsFiles;
		cPageFiles.m_pcReadParametersInstanceGeneral = &cRegParametersInstanciaGeneral;	// Para os restantes
		cPageCDRs.m_pcRegParams = &cRegParametersInstanciaGeneral;						// For Other Parameters

		// Init pages:
		cPageBD.Init(strTipoInstancia);
		//cPagePerformance
		//cPageFiles
		//cPageCDRs

		cPSheet.AddPage(&cPageBD);					// Base de Dados
		cPSheet.AddPage(&cPagePerformance);			// Performance
		cPSheet.AddPage(&cPageFiles);				// Files
		cPSheet.AddPage(&cPageCDRs);				// CDRs
		cPSheet.DoModal();
	}
}

void CPropConfig::OnBnClickedConfig()
{
	// TODO: Add your control notification handler code here
	CString strTipoInstancia=_T("");
	m_ctrlComboListaTipoInstancia.GetLBText(m_ctrlComboListaTipoInstancia.GetCurSel(), strTipoInstancia);

	CString strInstancia=_T("");
	m_ctrlComboListaInstancia.GetLBText(m_ctrlComboListaInstancia.GetCurSel(), strInstancia);

	if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_A)==0)
	{
		CString strSubPageBD(HKEY_LOCATION_SUBPAGE_A_BD);
		CString strSubPageFiles(HKEY_LOCATION_SUBPAGE_A_FILES);

		CString strAuxDescription;
		STRUCTCAPKEYVALUE strucUploadTable;
		vecSTRUCTCAPKEYVALUE	vetUploadTables;

		// Elemento: 0
		strAuxDescription.LoadString(IDS_STR_TITLE_UPLOADTABLENAME_DB);
		strucUploadTable.strCaption=strAuxDescription;
		strucUploadTable.strRegKey=REG_KEY_BD_UPLOADTABLENAME_DB;
		vetUploadTables.push_back(strucUploadTable);

		// Elemento: 1
		strAuxDescription.LoadString(IDS_STR_TITLE_UPLOADTABLENAME_DBIN);
		strucUploadTable.strCaption=strAuxDescription;
		strucUploadTable.strRegKey=REG_KEY_BD_UPLOADTABLENAME_DBIN;
		vetUploadTables.push_back(strucUploadTable);

		PageConfig(strTipoInstancia,strInstancia,strSubPageBD,strSubPageFiles,vetUploadTables);
	}
	if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_B)==0)
	{
		CString strSubPageBD(HKEY_LOCATION_SUBPAGE_B_BD);
		CString strSubPageFiles(HKEY_LOCATION_SUBPAGE_B_FILES);

		CString strAuxDescription;
		STRUCTCAPKEYVALUE strucUploadTable;
		vecSTRUCTCAPKEYVALUE	vetUploadTables;

		// Elemento: 0
		strAuxDescription.LoadString(IDS_STR_TITLE_UPLOADTABLENAME_TTK);
		strucUploadTable.strCaption=strAuxDescription;
		strucUploadTable.strRegKey=REG_KEY_BD_UPLOADTABLENAME_TTK;
		vetUploadTables.push_back(strucUploadTable);

		PageConfig(strTipoInstancia,strInstancia,strSubPageBD,strSubPageFiles,vetUploadTables);
	}
}


void CPropConfig::AddInstancia(CString str_Hkey_Location, CString str_New_Central)
{
	CString strLocation=_T("");strLocation=str_Hkey_Location+str_New_Central;

	CRegKey cRegKey;
	if (cRegKey.Create(HKEY_LOCATION_MACHINE,strLocation,REG_NONE,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,NULL,NULL)==ERROR_SUCCESS)
	{
		// Se sucesso, então deve actualizar a ComboBox
		m_ctrlComboListaInstancia.AddString(str_New_Central);
		// Se sucesso, então deve actualizar o mapa (Vamos fazer a todos à bruta)
		PreencherMapasRegistry();
		m_ctrlComboListaInstancia.SetCurSel(0);
		AfxMessageBox(IDS_STR_INS_ADD_SUCESS,MB_OK|MB_ICONINFORMATION);
		m_BTAlterar.EnableWindow(TRUE);
		m_BTRemover.EnableWindow(TRUE);
		m_BTConf.EnableWindow(TRUE);
	}
}


void CPropConfig::OnBnClickedAdd()
{
	// TODO: Add your control notification handler code here
	CAddAltCentralDlg cDlgAdd;
	INT_PTR nResponse = cDlgAdd.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK

		CString strNewCentral=_T("");
		strNewCentral=cDlgAdd.m_strCentral;
		if (strNewCentral!=_T(""))
		{
			// Deve actualizar o registry
			CString strTipoInstancia=_T("");
			m_ctrlComboListaTipoInstancia.GetLBText(m_ctrlComboListaTipoInstancia.GetCurSel(), strTipoInstancia);

			if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_A)==0)
			{
				CString strHkeyLocation(HKEY_LOCATION_STR_A);
				AddInstancia(strHkeyLocation,strNewCentral);
			}
			if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_B)==0)
			{
				CString strHkeyLocation(HKEY_LOCATION_STR_B);
				AddInstancia(strHkeyLocation,strNewCentral);
			}
		}
	}
}


void CPropConfig::AlterarInstancia(CString str_Hkey_Location,CString str_Old_Central,int n_Index_Old_Central,CString str_New_Central)
{
	CString strLocationAntiga=_T("");strLocationAntiga=str_Hkey_Location+str_Old_Central;
	CString strLocationNova=_T("");strLocationNova=str_Hkey_Location+str_New_Central;

	CRegKey aNewKey;
	aNewKey.Create(HKEY_LOCATION_MACHINE,strLocationNova,REG_NONE,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,NULL,NULL);
	if (SHCopyKey(HKEY_LOCATION_MACHINE,strLocationAntiga,aNewKey,NULL)==ERROR_SUCCESS)
	{
		if (SHDeleteKey(HKEY_LOCATION_MACHINE,strLocationAntiga)==ERROR_SUCCESS)
		{
			// Se sucesso, então deve actualizar a ComboBox
			m_ctrlComboListaInstancia.DeleteString(n_Index_Old_Central);
			m_ctrlComboListaInstancia.AddString(str_New_Central);
			m_ctrlComboListaInstancia.SetCurSel(0);
			// Se sucesso, então deve actualizar o mapa (Vamos fazer a todos à bruta)
			PreencherMapasRegistry();
			AfxMessageBox(IDS_STR_INS_MOD_SUCESS,MB_OK|MB_ICONINFORMATION);
		}
	}
}


void CPropConfig::OnBnClickedAlterar()
{
	// TODO: Add your control notification handler code here
	CString strOldCentral=_T("");
	int nIndexOldCentral=m_ctrlComboListaInstancia.GetCurSel();
	m_ctrlComboListaInstancia.GetLBText(nIndexOldCentral, strOldCentral);

	CAddAltCentralDlg cDlgAlt;
	cDlgAlt.m_strCentral=strOldCentral;
	INT_PTR nResponse = cDlgAlt.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
		CString strNewCentral=_T("");
		strNewCentral=cDlgAlt.m_strCentral;
		if (strOldCentral!=strNewCentral)
		{
			// Deve actualizar o registry
			CString strTipoInstancia=_T("");
			m_ctrlComboListaTipoInstancia.GetLBText(m_ctrlComboListaTipoInstancia.GetCurSel(), strTipoInstancia);

			if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_A)==0)
			{
				CString strHkeyLocation(HKEY_LOCATION_STR_A);
				AlterarInstancia(strHkeyLocation,strOldCentral,nIndexOldCentral,strNewCentral);
			}
			if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_B)==0)
			{
				CString strHkeyLocation(HKEY_LOCATION_STR_B);
				AlterarInstancia(strHkeyLocation,strOldCentral,nIndexOldCentral,strNewCentral);
			}
		}
	}
}


void CPropConfig::RemoveInstancia(CString str_Hkey_Location,CString str_Old_Central,int n_Index_Old_Central)
{
	CString strLocation=_T("");strLocation=str_Hkey_Location+str_Old_Central;
	if (SHDeleteKey(HKEY_LOCATION_MACHINE,strLocation)==ERROR_SUCCESS)
	{
		// Se sucesso, então deve actualizar a ComboBox
		m_ctrlComboListaInstancia.DeleteString(n_Index_Old_Central);
		m_ctrlComboListaInstancia.SetCurSel(0);
		// Se sucesso, então deve actualizar o mapa (Vamos fazer a todos à bruta)
		PreencherMapasRegistry();
		AfxMessageBox(IDS_STR_INS_REM_SUCESS,MB_OK|MB_ICONINFORMATION);
	}
}


void CPropConfig::OnBnClickedRemove()
{
	// TODO: Add your control notification handler code here
	if (m_ctrlComboListaInstancia.GetCount()==1)
	{
		AfxMessageBox(IDS_STR_INS_REM_IMPOSSIBLE,MB_OK|MB_ICONSTOP);
		return;
	}

	CString strOldCentral=_T("");
	int nIndexOldCentral=m_ctrlComboListaInstancia.GetCurSel();
	m_ctrlComboListaInstancia.GetLBText(nIndexOldCentral, strOldCentral);

	//CString strMsg=_T("Deseja remover a instância ");
	CString strMsg;
	strMsg.LoadString(IDS_STR_INS_REM_QUESTION);

	strMsg=strMsg+strOldCentral+_T(" ?");
	INT_PTR nResponse=AfxMessageBox(strMsg,MB_OKCANCEL|MB_ICONQUESTION);
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK

		// Deve actualizar o registry
		CString strTipoInstancia=_T("");
		m_ctrlComboListaTipoInstancia.GetLBText(m_ctrlComboListaTipoInstancia.GetCurSel(), strTipoInstancia);

		if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_A)==0)
		{
			CString strHkeyLocation(HKEY_LOCATION_STR_A);
			RemoveInstancia(strHkeyLocation,strOldCentral,nIndexOldCentral);
		}
		if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_B)==0)
		{
			CString strHkeyLocation(HKEY_LOCATION_STR_B);
			RemoveInstancia(strHkeyLocation,strOldCentral,nIndexOldCentral);
		}
	}
}


void CPropConfig::PreencherMapasRegistry()
{
	ServiceFramework::TRegistryEnumerator<RegistryConfig> cEnyum;

	//HKEY_STR_CENTRAL_TYPE_A
	setCString setCString_A;
	setCString_A.insert(HKEY_STR_CENTRAL_TYPE_A);
	m_mapA_Instancias=cEnyum.BuildKeyList(setCString_A);

	//HKEY_LOCATION_STR_B
	setCString setCString_B;
	setCString_B.insert(HKEY_STR_CENTRAL_TYPE_B);
	m_mapB_Instancias=cEnyum.BuildKeyList(setCString_B);

}


void CPropConfig::PreencherComboBoxTipoInstancia()
{
	m_ctrlComboListaTipoInstancia.AddString(HKEY_STR_CENTRAL_TYPE_A);
	m_ctrlComboListaTipoInstancia.AddString(HKEY_STR_CENTRAL_TYPE_B);
	// Seleccionar o 1º item
	if (m_ctrlComboListaTipoInstancia.GetCount() > 0) 
	{
		m_ctrlComboListaTipoInstancia.SetCurSel(0);
	}
	// Update dos Dados
	UpdateData(FALSE);
}


void CPropConfig::PopularCombox(mapCString2setCString mapTipo)
{
	// limpar a ComboBox
	int Itens=0;
	Itens=m_ctrlComboListaInstancia.GetCount();
	while (Itens)
	{
		m_ctrlComboListaInstancia.DeleteString(--Itens);
	}

	// Popular a lista na combobox
	for (mapCString2setCString::const_iterator it=mapTipo.begin();it!=mapTipo.end();it++)
	{
		for (setCString::const_iterator ity=(*it).second.begin();ity!=(*it).second.end();ity++)
		{
			m_ctrlComboListaInstancia.AddString(*ity);
		}
	}

	// Seleccionar o 1º item
	if (m_ctrlComboListaInstancia.GetCount() > 0) 
	{
		m_ctrlComboListaInstancia.SetCurSel(0);
		m_BTAlterar.EnableWindow(TRUE);
		m_BTRemover.EnableWindow(TRUE);
		m_BTConf.EnableWindow(TRUE);
	}
	else
	{
		m_BTAlterar.EnableWindow(FALSE);
		m_BTRemover.EnableWindow(FALSE);
		m_BTConf.EnableWindow(FALSE);
	}
}


void CPropConfig::PreencherComboBoxCentrais()
{
	UpdateData(TRUE);

	CString strTipoInstancia=_T("");
	m_ctrlComboListaTipoInstancia.GetLBText(m_ctrlComboListaTipoInstancia.GetCurSel(), strTipoInstancia);

	if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_A)==0)
	{
		PopularCombox(m_mapA_Instancias);
	}
	if (strTipoInstancia.Compare(HKEY_STR_CENTRAL_TYPE_B)==0)
	{
		PopularCombox(m_mapB_Instancias);
	}

	UpdateData(FALSE);
}


BOOL CPropConfig::OnApply()
{
	// TODO: Add your control notification handler code here

	UpdateData();

	CString strAux;
	m_fileeditctrlLogDir.GetWindowText(strAux);
	m_cRegParamsLogService.SetLogDir(strAux);
	m_cRegParamsLogService.SetLogNDays(m_nLogNDays);

	m_cRegParamsLogService.SetParameters();

	GetParent()->GetDlgItem(IDAPPLY)->EnableWindow(FALSE);	// "UnEnablar" o Apply
	return CPropertyPage::OnApply();
}


void CPropConfig::OnCbnSelchangeComboListaTipoinstancia()
{
	// TODO: Add your control notification handler code here
	PreencherMapasRegistry();
	PreencherComboBoxCentrais();
}


void CPropConfig::OnUpdateParams()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	GetParent()->GetDlgItem(IDAPPLY)->EnableWindow(TRUE);		// "Enablar" o Apply
}


void CPropConfig::PreencherToolTips()
{
	//////////////////////////////////////////////////////////////////////////
	// initialize the tooltip
	m_toolTip.Create(this);

	m_toolTip.AddTool( GetDlgItem(IDC_COMBO_LISTA_TIPOINSTANCIA), IDS_IDC_COMBO_LISTA_TIPOINSTANCIA);
	m_toolTip.AddTool( GetDlgItem(IDC_COMBO_LISTACENTRAIS), IDS_IDC_COMBO_LISTACENTRAIS);
	m_toolTip.AddTool( GetDlgItem(IDC_ADD), IDS_IDC_ADD_INSTANCE);
	m_toolTip.AddTool( GetDlgItem(IDC_ALTERAR), IDS_IDC_ALTERAR_INSTANCE);
	m_toolTip.AddTool( GetDlgItem(IDC_REMOVE), IDS_IDC_REMOVE_INSTANCE);
	m_toolTip.AddTool( GetDlgItem(IDC_CONFIG), IDS_IDC_CONFIG_INSTANCE);

	m_toolTip.AddTool( GetDlgItem(IDC_LOG_DIR), IDS_IDC_LOG_DIR);
	m_toolTip.AddTool( GetDlgItem(IDC_LOGNDAYS), IDS_IDC_LOGNDAYS);

}
