#include "StdAfx.h"
#include "readparameterscache.h"
//

CReadParametersCache::CReadParametersCache():
    CRegistryValues(HKEY_LOCATION_MACHINE,HKEY_LOCATION_STR_CACHE),

		// Page: General-Cache
		m_dwCacheFlag(				DEFAULT_REG_KEY_CACHE_FLAG					),
		m_strPhoneNumberCacheSP(	DEFAULT_REG_KEY_CACHE_PHONENUMBERSP			),
		m_strDateCacheSP(			DEFAULT_REG_KEY_CACHE_DATESP				),
		m_strDBConnection(			DEFAULT_REG_KEY_CACHE_DBCONNECTION			),
		m_dwRenewCacheSCHEDULE(		DEFAULT_REG_KEY_CACHE_RENEW_CACHE_SCHEDULE	),
		m_dwRenewCacheStartTime(	DEFAULT_REG_KEY_CACHE_RENEW_CACHE_STARTTIME	),
		m_strPlanoNumeracaoCacheSP(	DEFAULT_REG_KEY_CACHE_PLANO_NUMERACAOSP		),
		m_strLocalNumberingPlanSP(	DEFAULT_REG_KEY_LOCAL_NUMBERINGPLAN_SP		),
		m_strWorldNumberingPlanSP(	DEFAULT_REG_KEY_WORLD_NUMBERINGPLAN_SP		)
{
}


CReadParametersCache::~CReadParametersCache(void)
{
}

bool CReadParametersCache::LoadParameters()
{

	// Page: General-Cache
	ReadDefaultValueNOTSYNC(REG_KEY_CACHE_FLAG,m_dwCacheFlag,DEFAULT_REG_KEY_CACHE_FLAG);
	ReadDefaultValueNOTSYNC(REG_KEY_CACHE_PHONENUMBERSP,m_strPhoneNumberCacheSP,DEFAULT_REG_KEY_CACHE_PHONENUMBERSP);    
	ReadDefaultValueNOTSYNC(REG_KEY_CACHE_DATESP,m_strDateCacheSP,DEFAULT_REG_KEY_CACHE_DATESP);
	ReadDefaultValueNOTSYNC(REG_KEY_CACHE_DBCONNECTION,m_strDBConnection,DEFAULT_REG_KEY_CACHE_DBCONNECTION);
	ReadDefaultValueNOTSYNC(REG_KEY_CACHE_RENEW_CACHE_SCHEDULE,m_dwRenewCacheSCHEDULE,DEFAULT_REG_KEY_CACHE_RENEW_CACHE_SCHEDULE);
	ReadDefaultValueNOTSYNC(REG_KEY_CACHE_RENEW_CACHE_STARTTIME,m_dwRenewCacheStartTime,DEFAULT_REG_KEY_CACHE_RENEW_CACHE_STARTTIME);
	ReadDefaultValueNOTSYNC(REG_KEY_CACHE_PLANO_NUMERACAOSP,m_strPlanoNumeracaoCacheSP,DEFAULT_REG_KEY_CACHE_PLANO_NUMERACAOSP);
	ReadDefaultValueNOTSYNC(REG_KEY_LOCAL_NUMBERINGPLAN_SP,m_strLocalNumberingPlanSP,DEFAULT_REG_KEY_LOCAL_NUMBERINGPLAN_SP);
	ReadDefaultValueNOTSYNC(REG_KEY_WORLD_NUMBERINGPLAN_SP,m_strWorldNumberingPlanSP,DEFAULT_REG_KEY_WORLD_NUMBERINGPLAN_SP);
    return true;
}

bool CReadParametersCache::SetParameters()
{
	// page: General-Cache
	SetValueNotSync(REG_KEY_CACHE_FLAG					,m_dwCacheFlag				);
	SetValueNotSync(REG_KEY_CACHE_PHONENUMBERSP			,m_strPhoneNumberCacheSP	);
	SetValueNotSync(REG_KEY_CACHE_DATESP				,m_strDateCacheSP			);
	SetValueNotSync(REG_KEY_CACHE_DBCONNECTION			,m_strDBConnection			);
	SetValueNotSync(REG_KEY_CACHE_RENEW_CACHE_SCHEDULE	,m_dwRenewCacheSCHEDULE		);
	SetValueNotSync(REG_KEY_CACHE_RENEW_CACHE_STARTTIME	,m_dwRenewCacheStartTime	);
	SetValueNotSync(REG_KEY_CACHE_PLANO_NUMERACAOSP		,m_strPlanoNumeracaoCacheSP	);
	SetValueNotSync(REG_KEY_LOCAL_NUMBERINGPLAN_SP		,m_strLocalNumberingPlanSP	);
	SetValueNotSync(REG_KEY_WORLD_NUMBERINGPLAN_SP		,m_strWorldNumberingPlanSP	);
    return true;
}


// ------------------------------------------- Get
// Page: General-Cache
DWORD CReadParametersCache::GetCacheFlag() const {return m_dwCacheFlag;}
CString CReadParametersCache::GetPhoneNumberCacheSP() const{return m_strPhoneNumberCacheSP;}
CString CReadParametersCache::GetDateCacheSP() const{return m_strDateCacheSP;}
CString CReadParametersCache::GetDBConnection() const{return m_strDBConnection;}
DWORD CReadParametersCache::GetRenewCacheSCHEDULE() const {return m_dwRenewCacheSCHEDULE;}
DWORD CReadParametersCache::GetRenewCacheStartTime() const {return m_dwRenewCacheStartTime;}
CString CReadParametersCache::GetPlanoNumeracaoCacheSP() const{return m_strPlanoNumeracaoCacheSP;}
CString CReadParametersCache::GetLocalNumberingPlanSP() const{return m_strLocalNumberingPlanSP;}
CString CReadParametersCache::GetWorldNumberingPlanSP() const{return m_strWorldNumberingPlanSP;}

// ---------------------------------------------------- set
// Page: General-Cache
void CReadParametersCache::SetCacheFlag(const DWORD dw_value){m_dwCacheFlag = dw_value;}
void CReadParametersCache::SetPhoneNumberCacheSP(const CString& rstr_value){m_strPhoneNumberCacheSP = rstr_value;}
void CReadParametersCache::SetDateCacheSP(const CString& rstr_value){m_strDateCacheSP = rstr_value;}
void CReadParametersCache::SetDBConnection(const CString& rstr_value){m_strDBConnection = rstr_value;}
void CReadParametersCache::SetRenewCacheSCHEDULE(const DWORD dw_value){m_dwRenewCacheSCHEDULE = dw_value;}
void CReadParametersCache::SetRenewCacheStartTime(const DWORD dw_value){m_dwRenewCacheStartTime = dw_value;}
void CReadParametersCache::SetPlanoNumeracaoCacheSP(const CString& rstr_value){m_strPlanoNumeracaoCacheSP = rstr_value;}
void CReadParametersCache::SetLocalNumberingPlanSP(const CString& rstr_value){m_strLocalNumberingPlanSP = rstr_value;}
void CReadParametersCache::SetWorldNumberingPlanSP(const CString& rstr_value){m_strWorldNumberingPlanSP = rstr_value;}

