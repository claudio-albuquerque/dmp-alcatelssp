#include "StdAfx.h"
#include "readparametersbd.h"
//

CReadParametersBD::CReadParametersBD():
		m_strDBConnectionSP(			DEFAULT_REG_KEY_BD_DBCONNECTIONSP				),
		m_dwUseGlobalFileIDManager(		DEFAULT_REG_KEY_BD_USEGLOBALFILEIDMANAGER		),
		m_dwRetrySleepTime(				DEFAULT_REG_KEY_BD_RETRYSLEEPTIME				),
		m_dwNumberOfRetries(			DEFAULT_REG_KEY_BD_NUMBEROFRETRIES				),
		m_dwCallFinalizerSP(			DEFAULT_REG_KEY_BD_CALLFINALIZERSP				),
		m_dwCommitLimit(				DEFAULT_REG_KEY_BD_COMMITLIMIT					),
		m_strFinalizerSP(				DEFAULT_REG_KEY_BD_FINALIZERSP					),
		m_strDBConnectionUploadTables(	DEFAULT_REG_KEY_BD_DBCONNECTIONUPLOADTABLES		),
		m_strGetMaxIDSP(				DEFAULT_REG_KEY_BD_GETMAXIDSP					),

		// Settings
		m_strCentralLocation(_T("")),
		m_pregValues(NULL)
{
}


CReadParametersBD::~CReadParametersBD(void)
{
	delete m_pregValues;
}

bool CReadParametersBD::LoadParameters()
{	
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_DBCONNECTIONSP,m_strDBConnectionSP,DEFAULT_REG_KEY_BD_DBCONNECTIONSP);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_USEGLOBALFILEIDMANAGER,m_dwUseGlobalFileIDManager,DEFAULT_REG_KEY_BD_USEGLOBALFILEIDMANAGER);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_RETRYSLEEPTIME,m_dwRetrySleepTime,DEFAULT_REG_KEY_BD_RETRYSLEEPTIME);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_NUMBEROFRETRIES,m_dwNumberOfRetries,DEFAULT_REG_KEY_BD_NUMBEROFRETRIES);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_CALLFINALIZERSP,m_dwCallFinalizerSP,DEFAULT_REG_KEY_BD_CALLFINALIZERSP);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_COMMITLIMIT,m_dwCommitLimit,DEFAULT_REG_KEY_BD_COMMITLIMIT);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_FINALIZERSP,m_strFinalizerSP,DEFAULT_REG_KEY_BD_FINALIZERSP);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_DBCONNECTIONUPLOADTABLES,m_strDBConnectionUploadTables,DEFAULT_REG_KEY_BD_DBCONNECTIONUPLOADTABLES);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_BD_GETMAXIDSP,m_strGetMaxIDSP,DEFAULT_REG_KEY_BD_GETMAXIDSP);

	for (int nIndex=0;nIndex<m_vetUploadTables.size();++nIndex)
	{
		m_pregValues->ReadDefaultValueNOTSYNC(m_vetUploadTables[nIndex].strRegKey,m_vetUploadTables[nIndex].strRegValue,_T(""));
	}

    return true;
}

bool CReadParametersBD::SetParameters()
{
	m_pregValues->SetValueNotSync(REG_KEY_BD_DBCONNECTIONSP,m_strDBConnectionSP);
	m_pregValues->SetValueNotSync(REG_KEY_BD_USEGLOBALFILEIDMANAGER,m_dwUseGlobalFileIDManager);
	m_pregValues->SetValueNotSync(REG_KEY_BD_RETRYSLEEPTIME,m_dwRetrySleepTime);
	m_pregValues->SetValueNotSync(REG_KEY_BD_NUMBEROFRETRIES,m_dwNumberOfRetries);
	m_pregValues->SetValueNotSync(REG_KEY_BD_CALLFINALIZERSP,m_dwCallFinalizerSP);
	m_pregValues->SetValueNotSync(REG_KEY_BD_COMMITLIMIT,m_dwCommitLimit);
	m_pregValues->SetValueNotSync(REG_KEY_BD_FINALIZERSP,m_strFinalizerSP);
	m_pregValues->SetValueNotSync(REG_KEY_BD_DBCONNECTIONUPLOADTABLES,m_strDBConnectionUploadTables);
	m_pregValues->SetValueNotSync(REG_KEY_BD_GETMAXIDSP,m_strGetMaxIDSP);

	for (int nIndex=0;nIndex<m_vetUploadTables.size();++nIndex)
	{
		m_pregValues->SetValueNotSync(m_vetUploadTables[nIndex].strRegKey,m_vetUploadTables[nIndex].strRegValue);
	}

    return true;
}


// ------------------------------------------- Get
CString CReadParametersBD::GetDBConnectionSP() const {return m_strDBConnectionSP;}
DWORD CReadParametersBD::GetUseGlobalFileIDManager() const {return m_dwUseGlobalFileIDManager;}
DWORD CReadParametersBD::GetRetrySleepTime() const {return m_dwRetrySleepTime;}
DWORD CReadParametersBD::GetNumberOfRetries() const {return m_dwNumberOfRetries;}
DWORD CReadParametersBD::GetCallFinalizerSP() const {return m_dwCallFinalizerSP;}
DWORD CReadParametersBD::GetCommitLimit() const {return m_dwCommitLimit;}
CString CReadParametersBD::GetFinalizerSP() const {return m_strFinalizerSP;}
CString CReadParametersBD::GetDBConnectionUploadTables() const {return m_strDBConnectionUploadTables;}
CString CReadParametersBD::GetGetMaxIDSP() const {return m_strGetMaxIDSP;}
vecSTRUCTCAPKEYVALUE CReadParametersBD::GetUploadTables() const {return m_vetUploadTables;}

// ------------------------------------------- Set
void CReadParametersBD::SetDBConnectionSP(const CString& rstr_value){m_strDBConnectionSP = rstr_value;}
void CReadParametersBD::SetUseGlobalFileIDManager(const DWORD dw_value){m_dwUseGlobalFileIDManager = dw_value;}
void CReadParametersBD::SetRetrySleepTime(const DWORD dw_value){m_dwRetrySleepTime = dw_value;}
void CReadParametersBD::SetNumberOfRetries(const DWORD dw_value){m_dwNumberOfRetries = dw_value;}
void CReadParametersBD::SetCallFinalizerSP(const DWORD dw_value){m_dwCallFinalizerSP = dw_value;}
void CReadParametersBD::SetCommitLimit(const DWORD dw_value){m_dwCommitLimit = dw_value;}
void CReadParametersBD::SetFinalizerSP(const CString& rstr_value){m_strFinalizerSP = rstr_value;}
void CReadParametersBD::SetDBConnectionUploadTables(const CString& rstr_value){m_strDBConnectionUploadTables = rstr_value;}
void CReadParametersBD::SetGetMaxIDSP(const CString& rstr_value){m_strGetMaxIDSP = rstr_value;}
void CReadParametersBD::SetUploadTables(const vecSTRUCTCAPKEYVALUE& rstr_value){m_vetUploadTables=rstr_value;}


// Settings
bool CReadParametersBD::CreateRegistryValues()
{
	CString strHkeyLocation=BASE_REGISTRY_KEY;
	CString strLocation=_T("");strLocation=strHkeyLocation+m_strCentralLocation;
	m_pregValues = new CRegistryValues(HKEY_LOCAL_MACHINE,strLocation);

	if (m_pregValues==NULL) return false;
	return true;
}
CString CReadParametersBD::GetCentralLocation() const {return m_strCentralLocation;}
void CReadParametersBD::SetCentralLocation(const CString& rstr_value){m_strCentralLocation = rstr_value;}
