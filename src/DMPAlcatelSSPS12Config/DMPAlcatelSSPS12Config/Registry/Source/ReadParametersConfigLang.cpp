#include "StdAfx.h"
#include "readparametersconfiglang.h"
//

CReadParametersConfigLang::CReadParametersConfigLang():
    CRegistryValues(HKEY_MY_CURRENT_USER,REGISTRY_LOCAL_CONFIG),

		m_dwLang(	DEFAULT_REG_KEY_CONFIG_LANG			)
{
}


CReadParametersConfigLang::~CReadParametersConfigLang(void)
{
}

bool CReadParametersConfigLang::LoadParameters()
{
	ReadDefaultValueNOTSYNC(REG_KEY_CONFIG_LANG,m_dwLang,DEFAULT_REG_KEY_CONFIG_LANG);
    
    return true;
}

bool CReadParametersConfigLang::SetParameters()
{
	SetValueNotSync(REG_KEY_CONFIG_LANG		,m_dwLang		);
    return true;
}


// ------------------------------------------- Get
DWORD CReadParametersConfigLang::GetLang() const {return m_dwLang;}

// ---------------------------------------------------- set
void CReadParametersConfigLang::SetLang(const DWORD dw_value){m_dwLang = dw_value;}

