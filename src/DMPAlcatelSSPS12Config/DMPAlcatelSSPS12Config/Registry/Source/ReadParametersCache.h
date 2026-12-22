#pragma once


////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------
// Page: General-Cache
#define REG_KEY_CACHE_FLAG									_T("CacheFlag")
#define REG_KEY_CACHE_PHONENUMBERSP							_T("PhoneNumberCacheSP")
#define REG_KEY_CACHE_DATESP								_T("DateCacheSP")
#define REG_KEY_CACHE_DBCONNECTION							_T("DBConnection")
#define REG_KEY_CACHE_RENEW_CACHE_SCHEDULE					_T("RenewCacheSCHEDULE")
#define REG_KEY_CACHE_RENEW_CACHE_STARTTIME					_T("RenewCacheStartTime")
#define REG_KEY_CACHE_PLANO_NUMERACAOSP						_T("PlanoNumeracaoCacheSP")
#define REG_KEY_LOCAL_NUMBERINGPLAN_SP						_T("LocalNumberingPlanSP")
#define REG_KEY_WORLD_NUMBERINGPLAN_SP						_T("WorldNumberingPlanSP")

//--------------------------------------------------------

//default values
// Page: General-Cache
#define DEFAULT_REG_KEY_CACHE_FLAG									0
#define DEFAULT_REG_KEY_CACHE_PHONENUMBERSP							_T("")
#define DEFAULT_REG_KEY_CACHE_DATESP								_T("")
#define DEFAULT_REG_KEY_CACHE_DBCONNECTION							_T("")
#define DEFAULT_REG_KEY_CACHE_RENEW_CACHE_SCHEDULE					0
#define DEFAULT_REG_KEY_CACHE_RENEW_CACHE_STARTTIME					0
#define DEFAULT_REG_KEY_CACHE_PLANO_NUMERACAOSP						_T("")
#define DEFAULT_REG_KEY_LOCAL_NUMBERINGPLAN_SP						_T("")
#define DEFAULT_REG_KEY_WORLD_NUMBERINGPLAN_SP						_T("")

////////////////////////////////////////////////////////////////////////////////
// Include file
////////////////////////////////////////////////////////////////////////////////
#include ".\..\..\Shared\Source\RegistryValues.h"

////////////////////////////////////////////////////////////////////////////////
// Class CReadParametersCache
////////////////////////////////////////////////////////////////////////////////
class CReadParametersCache : protected CRegistryValues
{
public:
	CReadParametersCache();
	~CReadParametersCache(void);

	bool LoadParameters();
    bool SetParameters();
    
    //-------	get
	// page: General-Cache
	DWORD GetCacheFlag() const;
	CString GetPhoneNumberCacheSP() const;
	CString GetDateCacheSP() const;
	CString GetDBConnection() const;
	DWORD GetRenewCacheSCHEDULE() const;
	DWORD GetRenewCacheStartTime() const;
	CString GetPlanoNumeracaoCacheSP() const;
	CString GetLocalNumberingPlanSP() const;
	CString GetWorldNumberingPlanSP() const;

	
	//-------	set
	// page: General-Cache
	void SetCacheFlag(const DWORD dw_value);
	void SetPhoneNumberCacheSP(const CString& rstr_value);
	void SetDateCacheSP(const CString& rstr_value);
	void SetDBConnection(const CString& rstr_value);
	void SetRenewCacheSCHEDULE(const DWORD dw_value);
	void SetRenewCacheStartTime(const DWORD dw_value);
	void SetPlanoNumeracaoCacheSP(const CString& rstr_value);
	void SetLocalNumberingPlanSP(const CString& rstr_value);
	void SetWorldNumberingPlanSP(const CString& rstr_value);

private:

	// page: General-Cache
	DWORD m_dwCacheFlag;
	CString m_strPhoneNumberCacheSP;
	CString m_strDateCacheSP;
	CString m_strDBConnection;
	DWORD m_dwRenewCacheSCHEDULE;
	DWORD m_dwRenewCacheStartTime;
	CString m_strPlanoNumeracaoCacheSP;
	CString m_strLocalNumberingPlanSP;
	CString m_strWorldNumberingPlanSP;

};

