#include "StdAfx.h"
#include "ReadParametersNumberingPlan.h"
//

CReadParametersNumberingPlan::CReadParametersNumberingPlan():
    CRegistryValues(HKEY_LOCATION_MACHINE,HKEY_LOCATION_STR_NUMBERINGPLAN),

		// Page: NumberingPlan
		m_strNumberingPlan_Country(		DEFAULT_REG_KEY_NUMBERINGPLAN_COUNTRY		),
		m_dwNumberingPlan_Local_Size(	DEFAULT_REG_KEY_NUMBERINGPLAN_LOCAL_SIZE	),
		m_strNumberingPlan_Operator(	DEFAULT_REG_KEY_NUMBERINGPLAN_OPERATOR		),
		m_dwSwitch_MIN_Size(			DEFAULT_REG_KEY_SWITCH_MIN_SIZE				)
{
}


CReadParametersNumberingPlan::~CReadParametersNumberingPlan(void)
{
}

bool CReadParametersNumberingPlan::LoadParameters()
{
	ReadDefaultValueNOTSYNC(REG_KEY_NUMBERINGPLAN_COUNTRY,m_strNumberingPlan_Country,DEFAULT_REG_KEY_NUMBERINGPLAN_COUNTRY);
	ReadDefaultValueNOTSYNC(REG_KEY_NUMBERINGPLAN_LOCAL_SIZE,m_dwNumberingPlan_Local_Size,DEFAULT_REG_KEY_NUMBERINGPLAN_LOCAL_SIZE);
	ReadDefaultValueNOTSYNC(REG_KEY_NUMBERINGPLAN_OPERATOR,m_strNumberingPlan_Operator,DEFAULT_REG_KEY_NUMBERINGPLAN_OPERATOR);
	ReadDefaultValueNOTSYNC(REG_KEY_SWITCH_MIN_SIZE,m_dwSwitch_MIN_Size,DEFAULT_REG_KEY_SWITCH_MIN_SIZE);
    return true;
}

bool CReadParametersNumberingPlan::SetParameters()
{
	SetValueNotSync(REG_KEY_NUMBERINGPLAN_COUNTRY		,m_strNumberingPlan_Country		);
	SetValueNotSync(REG_KEY_NUMBERINGPLAN_LOCAL_SIZE	,m_dwNumberingPlan_Local_Size	);
	SetValueNotSync(REG_KEY_NUMBERINGPLAN_OPERATOR		,m_strNumberingPlan_Operator	);
	SetValueNotSync(REG_KEY_SWITCH_MIN_SIZE				,m_dwSwitch_MIN_Size			);
    return true;
}


// ------------------------------------------- Get
CString CReadParametersNumberingPlan::GetNumberingPlan_Country() const{return m_strNumberingPlan_Country;}
DWORD CReadParametersNumberingPlan::GetNumberingPlan_Local_Size() const {return m_dwNumberingPlan_Local_Size;}
CString CReadParametersNumberingPlan::GetNumberingPlan_Operator() const{return m_strNumberingPlan_Operator;}
DWORD CReadParametersNumberingPlan::GetSwitch_MIN_Size() const {return m_dwSwitch_MIN_Size;}

// ---------------------------------------------------- set
void CReadParametersNumberingPlan::SetNumberingPlan_Country(const CString& rstr_value){m_strNumberingPlan_Country = rstr_value;}
void CReadParametersNumberingPlan::SetNumberingPlan_Local_Size(const DWORD dw_value){m_dwNumberingPlan_Local_Size = dw_value;}
void CReadParametersNumberingPlan::SetNumberingPlan_Operator(const CString& rstr_value){m_strNumberingPlan_Operator = rstr_value;}
void CReadParametersNumberingPlan::SetSwitch_MIN_Size(const DWORD dw_value){m_dwSwitch_MIN_Size = dw_value;}
