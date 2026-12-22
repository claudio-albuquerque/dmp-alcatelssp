#pragma once

#include ".\Registry\Source\ReadParametersCache.h"
#include "Resource.h"


//#define DEF_None											0x0			// 0000 0000		0
#define DEF_PhoneNumberCacheSP								0x1			// 0000 0001		1
#define DEF_DateCacheSP										0x2			// 0000 0010		2
//#define CDR_												0x3			// 0000 0011		3
#define DEF_PlanoNumeracaoCacheSP							0x4			// 0000 0100		4
//#define DEF_												0x5			// 0000 0101		5
//#define DEF_												0x6			// 0000 0110		6
//#define DEF_												0x7			// 0000 0111		7
#define DEF_LocalAndWorldNumberingPlanSP					0x8			// 0000 1000		8		// *mesma flag
	//#define DEF_LocalNumberingPlanSP						0x8			// 0000 1000		8		// *mesma flag
	//#define DEF_WorldNumberingPlanSP						0x8			// 0000 1000		8		// *mesma flag

// ...
//#define DEF_												0x13		// 0001 0011		13
//#define DEF_												0x14		// 0001 0100		14



// CPropCache dialog

class CPropCache : public CPropertyPage
{
	DECLARE_DYNAMIC(CPropCache)

public:
	CPropCache();
	virtual ~CPropCache();

// Dialog Data
	enum { IDD = IDD_PROP_CACHE };

protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnApply();
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	// Variaveis da "Page" Cache
	CReadParametersCache				m_cRegParamsGeneralCache;		// Contem os Dados do Registry sobre a Cache

	// Settings
	CEdit m_editPhoneNumberCacheSP;
	CEdit m_editDateCacheSP;
	CEdit m_editPlanoNumeracaoCacheSP;
	CEdit m_editLocalNumberingPlanSP;
	CEdit m_editWorldNumberingPlanSP;


	CButton m_BTSet;
	CComboBox m_CtrlComboRenewCacheSchedule;
	CDateTimeCtrl m_CtrlDtPkRenewCacheStartTime;


	// Page: Cache
	BOOL m_bPhoneNumberCacheSP;
	BOOL m_bDateCacheSP;
	BOOL m_bPlanoNumeracaoCacheSP;
	BOOL m_bLocalAndWorldNumberingPlanSP;	// //BOOL m_bLocalNumberingPlanSP; + //BOOL m_bWorldNumberingPlanSP;

	CString m_strPhoneNumberCacheSP;		// classificação de telefone - SP para ir buscar dados
	CString m_strDateCacheSP;				// tipo de dia - SP para ir buscar os dados
	CString m_strPlanoNumeracaoCacheSP;		// SP do plano de numeração
	CString m_strLocalNumberingPlanSP;		// SP do Plano de numeração local
	CString m_strWorldNumberingPlanSP;		// SP do Plano de numeração mundial


	CString m_strDBConnectionHidePassword;	//
	int m_nRenewCacheSchedule;				// DWORD m_dwRenewCacheSCHEDULE;			// Schedule de renovação da cache - 10m 30m 1h, 2h ,5h 6h, 8h, 12,24,48 (milisegundos)
	CTime m_cTimeCacheStartTime;			// DWORD m_dwRenewCacheStartTime;			// Hora de renovação (onde 0 representa 00h e 23*60*60 representa as 23h)
	


	//////////////////////////////////////////////////////////////////////////
	// All Settings
	afx_msg void OnBnClickedCheckPhonenumberCachesp();
	afx_msg void OnBnClickedCheckDateCachesp();
	afx_msg void OnBnClickedCheckNumberingplanCachesp();
	afx_msg void OnBnClickedCheckLocalandworldnumberingplanSp();
	afx_msg void OnDtnDatetimechangeDatetimepickerRenewcacheStarttime(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedSet();

	afx_msg void OnUpdateParams();
	//////////////////////////////////////////////////////////////////////////

private:
	DWORD m_dwCacheFlag;

	void PreencherPageGeneral();
	void SetCacheFlagRegistry2Ctrls();
	void GetCacheFlagCtrls2Registry();
	void UpdateControlos();

	int GetIndexComboRenewCacheSCHEDULE(DWORD dw_time);
	DWORD SetIndexComboRenewCacheSCHEDULE(int n_combo_nivel);

	CString GetDBConnectionHidePassword(CString str_DBConnection_View_Password);
	CString m_strDBConnectionViewPassword;

	void PreencherToolTips();


protected:
	COXToolTipCtrl m_toolTip;
	
};
