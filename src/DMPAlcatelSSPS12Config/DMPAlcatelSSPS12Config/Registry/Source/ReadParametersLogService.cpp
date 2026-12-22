#include "StdAfx.h"
#include "readparameterslogservice.h"
//

CReadParametersLogService::CReadParametersLogService():
    CRegistryValues(HKEY_LOCATION_MACHINE,HKEY_LOCATION_STR_LOG_SERVICE),

		// Page: General
		m_strLogDir(			DEFAULT_REG_KEY_LOG_DIR					),
		m_dwLogNDays(			DEFAULT_REG_KEY_LOG_N_DAYS				)
{
}


CReadParametersLogService::~CReadParametersLogService(void)
{
}

bool CReadParametersLogService::LoadParameters()
{
	// Page: General
	ReadDefaultValueNOTSYNC(REG_KEY_LOG_DIR,m_strLogDir,DEFAULT_REG_KEY_LOG_DIR);
	ReadDefaultValueNOTSYNC(REG_KEY_LOG_N_DAYS,m_dwLogNDays,DEFAULT_REG_KEY_LOG_N_DAYS);
    
    return true;
}

bool CReadParametersLogService::SetParameters()
{
	// page: General
	SetValueNotSync(REG_KEY_LOG_DIR					,m_strLogDir			);
	SetValueNotSync(REG_KEY_LOG_N_DAYS				,m_dwLogNDays			);
    return true;
}


// ------------------------------------------- Get
// Page: General
CString CReadParametersLogService::GetLogDir() const{return m_strLogDir;}
DWORD CReadParametersLogService::GetLogNDays() const {return m_dwLogNDays;}

// ---------------------------------------------------- set
// Page: General
void CReadParametersLogService::SetLogDir(const CString& rstr_value){m_strLogDir = rstr_value;}
void CReadParametersLogService::SetLogNDays(const DWORD dw_value){m_dwLogNDays = dw_value;}


