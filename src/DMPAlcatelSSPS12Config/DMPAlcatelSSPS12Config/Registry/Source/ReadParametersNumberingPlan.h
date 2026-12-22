#pragma once


////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------
// Page: NumberingPlan
#define REG_KEY_NUMBERINGPLAN_COUNTRY				_T("NumberingPlan_Country")
#define REG_KEY_NUMBERINGPLAN_LOCAL_SIZE			_T("NumberingPlan_Local_Size")
#define REG_KEY_NUMBERINGPLAN_OPERATOR				_T("NumberingPlan_Operator")
#define REG_KEY_SWITCH_MIN_SIZE						_T("Switch_MIN_Size")


//--------------------------------------------------------
//default values
#define DEFAULT_REG_KEY_NUMBERINGPLAN_COUNTRY		_T("")
#define DEFAULT_REG_KEY_NUMBERINGPLAN_LOCAL_SIZE	0
#define DEFAULT_REG_KEY_NUMBERINGPLAN_OPERATOR		_T("")
#define DEFAULT_REG_KEY_SWITCH_MIN_SIZE				0

////////////////////////////////////////////////////////////////////////////////
// Include file
////////////////////////////////////////////////////////////////////////////////
#include ".\..\..\Shared\Source\RegistryValues.h"

////////////////////////////////////////////////////////////////////////////////
// Class CReadParametersNumberingPlan
////////////////////////////////////////////////////////////////////////////////
class CReadParametersNumberingPlan : protected CRegistryValues
{
public:
	CReadParametersNumberingPlan();
	~CReadParametersNumberingPlan(void);

	bool LoadParameters();
    bool SetParameters();
    
    //-------	get
	CString GetNumberingPlan_Country() const;
	DWORD GetNumberingPlan_Local_Size()const;
	CString GetNumberingPlan_Operator() const;
	DWORD GetSwitch_MIN_Size()const;

	//-------	set
	void SetNumberingPlan_Country(const CString& rstr_value);
	void SetNumberingPlan_Local_Size(const DWORD dw_value);
	void SetNumberingPlan_Operator(const CString& rstr_value);
	void SetSwitch_MIN_Size(const DWORD dw_value);

private:
	CString m_strNumberingPlan_Country;
	DWORD m_dwNumberingPlan_Local_Size;
	CString m_strNumberingPlan_Operator;
	DWORD m_dwSwitch_MIN_Size;
};

