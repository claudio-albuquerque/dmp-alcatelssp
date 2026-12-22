#pragma once


////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------
// Page: Base de Dados
#define REG_KEY_BD_DBCONNECTIONSP							_T("DBConnectionSP")
#define REG_KEY_BD_USEGLOBALFILEIDMANAGER					_T("UseGlobalFileIDManager")
#define REG_KEY_BD_RETRYSLEEPTIME							_T("RetrySleepTime")
#define REG_KEY_BD_NUMBEROFRETRIES							_T("NumberOfRetries")
#define REG_KEY_BD_CALLFINALIZERSP							_T("CallFinalizerSP")
#define REG_KEY_BD_COMMITLIMIT								_T("CommitLimit")
#define REG_KEY_BD_FINALIZERSP								_T("FinalizerSP")
#define REG_KEY_BD_DBCONNECTIONUPLOADTABLES					_T("DBConnectionUploadTables")
#define REG_KEY_BD_GETMAXIDSP								_T("GetMaxIDSP")


//--------------------------------------------------------
//default values
#define DEFAULT_REG_KEY_BD_DBCONNECTIONSP					_T("")
#define DEFAULT_REG_KEY_BD_USEGLOBALFILEIDMANAGER			0
#define DEFAULT_REG_KEY_BD_RETRYSLEEPTIME					0
#define DEFAULT_REG_KEY_BD_NUMBEROFRETRIES					0
#define DEFAULT_REG_KEY_BD_CALLFINALIZERSP					0
#define DEFAULT_REG_KEY_BD_COMMITLIMIT						0
#define DEFAULT_REG_KEY_BD_FINALIZERSP						_T("")
#define DEFAULT_REG_KEY_BD_DBCONNECTIONUPLOADTABLES			_T("")
#define DEFAULT_REG_KEY_BD_GETMAXIDSP						_T("dbo.DMP_SP_GetLastFileID")



////////////////////////////////////////////////////////////////////////////////
// Include file
////////////////////////////////////////////////////////////////////////////////
#include ".\..\..\Shared\Source\RegistryValues.h"

////////////////////////////////////////////////////////////////////////////////
// Class CReadParametersBD
////////////////////////////////////////////////////////////////////////////////
class CReadParametersBD
	//: protected CRegistryValues
{
public:
	CReadParametersBD();
	~CReadParametersBD(void);

	bool LoadParameters();
    bool SetParameters();
    
    //-------	Get
	CString GetDBConnectionSP() const;
	DWORD GetUseGlobalFileIDManager() const;
	DWORD GetRetrySleepTime() const;
	DWORD GetNumberOfRetries() const;
	DWORD GetCallFinalizerSP() const;
	DWORD GetCommitLimit() const;
	CString GetFinalizerSP() const;
	CString GetDBConnectionUploadTables() const;
	CString GetGetMaxIDSP() const;
	vecSTRUCTCAPKEYVALUE GetUploadTables() const;


	//-------	Set
	void SetDBConnectionSP(const CString& rstr_value);
	void SetUseGlobalFileIDManager(const DWORD dw_value);
	void SetRetrySleepTime(const DWORD dw_value);
	void SetNumberOfRetries(const DWORD dw_value);
	void SetCallFinalizerSP(const DWORD dw_value);
	void SetCommitLimit(const DWORD dw_value);
	void SetFinalizerSP(const CString& rstr_value);
	void SetDBConnectionUploadTables(const CString& rstr_value);
	void SetGetMaxIDSP(const CString& rstr_value);
	void SetUploadTables(const vecSTRUCTCAPKEYVALUE& rstr_value);


	// Settings
	CRegistryValues* m_pregValues;
	bool CreateRegistryValues();
	CString GetCentralLocation() const;
	void SetCentralLocation(const CString& rstr_value);
	

private:
	CString		m_strDBConnectionSP;
	DWORD		m_dwUseGlobalFileIDManager;
	DWORD		m_dwRetrySleepTime;
	DWORD		m_dwNumberOfRetries;
	DWORD		m_dwCallFinalizerSP;
	DWORD		m_dwCommitLimit;
	CString		m_strFinalizerSP;
	CString		m_strDBConnectionUploadTables;
	CString		m_strGetMaxIDSP;
	vecSTRUCTCAPKEYVALUE m_vetUploadTables;

	//Settings
	CString m_strCentralLocation;
};

