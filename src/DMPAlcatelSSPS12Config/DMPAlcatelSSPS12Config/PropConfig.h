#pragma once

#include ".\Shared\Source\FileEditCtrl.h"					// Para efectuar o browse de ficheiros
#include ".\Registry\Source\ReadParametersGlobalFileIDManager.h"
#include ".\Registry\Source\ReadParametersLogService.h"
#include "Resource.h"

//////////////////////////////////////////////////////////////////////////
// CPropConfig dialog
class CPropConfig : public CPropertyPage
{
	DECLARE_DYNAMIC(CPropConfig)

public:
	CPropConfig();
	virtual ~CPropConfig();

// Dialog Data
	enum { IDD = IDD_PROP_CONFIG };

protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnApply();
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	// Instância
	CComboBox m_ctrlComboListaTipoInstancia;	// Lista de Tipos de Instancia

	CComboBox m_ctrlComboListaInstancia;		// Lista de Instâncias
	CButton m_BTAlterar;
	CButton m_BTRemover;
	CButton m_BTConf;

	CFileEditCtrl			m_fileeditctrlLogDir;			// LogDir
	int						m_nLogNDays;					// LogNDays

	// Variaveis da General "Page"
	CReadParametersLogService	m_cRegParamsLogService;	// Contem os Dados do Registry sobre o Log


	//////////////////////////////////////////////////////////////////////////
	// All Settings
	afx_msg void OnCbnSelchangeComboListaTipoinstancia();

	// Instância
	afx_msg void OnBnClickedAdd();
	afx_msg void OnBnClickedAlterar();
	afx_msg void OnBnClickedRemove();
	afx_msg void OnBnClickedConfig();

	afx_msg void OnUpdateParams();
	//////////////////////////////////////////////////////////////////////////

private:
	mapCString2setCString m_mapA_Instancias;
	mapCString2setCString m_mapB_Instancias;

	void PreencherMapasRegistry();
	void PreencherComboBoxTipoInstancia();
	void PreencherComboBoxCentrais();
	void PopularCombox(mapCString2setCString mapTipo);

	void AddInstancia(CString str_Hkey_Location, CString str_New_Central);
	void AlterarInstancia(CString str_Hkey_Location,CString str_Old_Central,int n_Index_Old_Central,CString str_New_Central);
	void RemoveInstancia(CString str_Hkey_Location,CString str_Old_Central,int n_Index_Old_Central);

	void PageConfig(CString strTipoInstancia,CString strInstancia,CString str_SubPage_BD,CString str_SubPage_Files,vecSTRUCTCAPKEYVALUE vet_Cap_Key_Value);

	void PreencherPageGeneral();

	void PreencherToolTips();

protected:
	COXToolTipCtrl m_toolTip;
};
