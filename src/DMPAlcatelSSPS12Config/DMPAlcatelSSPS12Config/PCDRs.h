#pragma once

#include ".\Registry\Source\ReadParametersInstanceGeneral.h"
#include "Resource.h"


//#define CDR_STRING_LocationUpdate						_T("LocationUpdate")
#define CDR_STRING_MobileOriginated						_T("MobileOriginated")
#define CDR_STRING_MobileTerminated						_T("MobileTerminated")
#define CDR_STRING_SMSMobileOriginated					_T("SMSMobileOriginated")
#define CDR_STRING_SMSMobileTerminated					_T("SMSMobileTerminated")
#define CDR_STRING_SupplementaryServiceAction			_T("SupplementaryServiceAction")
#define CDR_STRING_IncomingGateway						_T("IncomingGateway")
#define CDR_STRING_OutgoingGateway						_T("OutgoingGateway")
#define CDR_STRING_IncomingIntraPLMNTrunk				_T("IncomingIntraPLMNTrunk")
#define CDR_STRING_OutgoingIntraPLMNTrunk				_T("OutgoingIntraPLMNTrunk")
#define CDR_STRING_Transit								_T("Transit")
#define CDR_STRING_Roaming								_T("Roaming")
#define CDR_STRING_CommonEquipmentUsage					_T("CommonEquipmentUsage")
//#define CDR_STRING_AcknowledgementHighPriorityCall		_T("AcknowledgementHighPriorityCall")
#define CDR_STRING_LocationServices						_T("LocationServices")

//#define CDR_LocationUpdate								0x1					// 0000 0001
#define CDR_MobileOriginated							0x2					// 0000 0010
#define CDR_MobileTerminated							0x3					// 0000 0011
#define CDR_SMSMobileOriginated							0x4					// 0000 0100
#define CDR_SMSMobileTerminated							0x5					// 0000 0101
#define CDR_SupplementaryServiceAction					0x6					// 0000 0110
#define CDR_IncomingGateway								0x13				// 0001 0011
#define CDR_OutgoingGateway								0x14				// 0001 0100
#define CDR_IncomingIntraPLMNTrunk						0x15				// 0001 0101
#define CDR_OutgoingIntraPLMNTrunk						0x16				// 0001 0110
#define CDR_Transit										0x17				// 0001 0111
#define CDR_Roaming										0x18				// 0001 1000
#define CDR_CommonEquipmentUsage						0x19				// 0001 1001
//#define CDR_AcknowledgementHighPriorityCall				0x20				// 0010 0000
#define CDR_LocationServices							0x21				// 0010 0001



#define CDR_STRING_Billing_AMA							_T("BillingAMA")


// CPCDRs dialog

class CPCDRs : public CPropertyPage
{
	DECLARE_DYNAMIC(CPCDRs)

public:
	CPCDRs();
	virtual ~CPCDRs();

// Dialog Data
	enum { IDD = IDD_PROPCDRS };

protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnApply();
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()


public:
	// Page CDRs
	//BOOL m_BProcessStudyCDRs;			// Boleano, que indica se os CDRs do tipo STUDY devem ser processados.
	//BOOL m_BProcessInvalidCDRs;		// Boleano, que indica se os CDRs inválidos devem ser processados.
	DWORD m_dwProcessCDRsFlag;			// Interpretado como uma mascara de bits, onde cada bit indica se um CDR especifico deve ser processado ou não.



	// Variaveis da Page XML (TypeInstance)
	CReadParametersInstanceGeneral *m_pcRegParams;

	// Settings
	CListBox m_cListOrigem;						// Lista Origem
	CListBox m_cListDestino;					// Lista Destino


	afx_msg void OnUpdateParams();

	// Buttons
	afx_msg void OnBnClickedAdd();
	afx_msg void OnBnClickedAddAll();
	afx_msg void OnBnClickedRem();
	afx_msg void OnBnClickedRemAll();


	void ListBoxToFlag();

	void FlagToListBox_ByItem(DWORD dw_value,CString str_valor);
	void FlagToListBox();

	void DeleteLists();


private:
	afx_msg void OnBnClickedCheckProcessstudycdrs();
	afx_msg void OnBnClickedCheckProcessinvalidcdrs();


	void PreencherToolTips();

protected:
	COXToolTipCtrl m_toolTip;
	
};
