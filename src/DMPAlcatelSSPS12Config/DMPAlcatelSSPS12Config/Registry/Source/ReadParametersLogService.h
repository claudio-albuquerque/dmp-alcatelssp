#pragma once


////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------
// Page: General
#define REG_KEY_LOG_DIR								_T("LOG_DIRECTORY")
#define REG_KEY_LOG_N_DAYS							_T("LOG_N_DAYS")

//--------------------------------------------------------
//default values
// Page: General
#define DEFAULT_REG_KEY_LOG_DIR						_T("")
#define DEFAULT_REG_KEY_LOG_N_DAYS					30

////////////////////////////////////////////////////////////////////////////////
// Include file
////////////////////////////////////////////////////////////////////////////////
#include ".\..\..\Shared\Source\RegistryValues.h"

////////////////////////////////////////////////////////////////////////////////
// Class CReadParametersLogService
////////////////////////////////////////////////////////////////////////////////
class CReadParametersLogService : protected CRegistryValues
{
public:
	CReadParametersLogService();
	~CReadParametersLogService(void);

	bool LoadParameters();
    bool SetParameters();
    
    //-------	get
	// page: General
	CString GetLogDir() const;
	DWORD GetLogNDays()const;

	//-------	set
	// page: General
	void SetLogDir(const CString& rstr_value);
	void SetLogNDays(const DWORD dw_value);


private:
	// page: General
	CString m_strLogDir;
	DWORD m_dwLogNDays;

};

