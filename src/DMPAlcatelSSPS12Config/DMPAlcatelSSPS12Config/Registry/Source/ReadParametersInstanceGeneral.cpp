#include "StdAfx.h"
#include "readparametersinstancegeneral.h"
//

CReadParametersInstanceGeneral::CReadParametersInstanceGeneral():
		// Page: GeneralEquipamento
		m_dwSchedule(						DEFAULT_REG_KEY_SCHEDULE					),
		m_dwNumThreads_Interpreter(			DEFAULT_REG_KEY_NUMTHREADS_INTERPRETER		),
		m_dwThreadsPerProc_Interpreter(		DEFAULT_REG_KEY_THREADSPERPROC_INTERPRETER	),
		m_dwNumThreads_BD(					DEFAULT_REG_KEY_NUMTHREADS_BD				),
		m_dwThreadsPerProc_BD(				DEFAULT_REG_KEY_THREADSPERPROC_BD			),
		//m_dwProcessCDRsFlag(				DEFAULT_REG_KEY_PROCESSCDRSFLAG				),
		//m_dwProcessStudyCDRs(				DEFAULT_REG_KEY_PROCESSSTUDYCDRS			),
		m_dwNumberOfFilesToProcess(			DEFAULT_REG_KEY_NUMBEROFFILESTOPROCESS		),
		//m_dwProcessInvalidCDRs(			DEFAULT_REG_KEY_PROCESSINVALIDCDRS			),

		// Settings
		m_strCentralLocation(_T("")),
		m_pregValues(NULL)
{
}


CReadParametersInstanceGeneral::~CReadParametersInstanceGeneral(void)
{
	delete m_pregValues;
}

bool CReadParametersInstanceGeneral::LoadParameters()
{
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_SCHEDULE,m_dwSchedule,DEFAULT_REG_KEY_SCHEDULE);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_NUMTHREADS_INTERPRETER,m_dwNumThreads_Interpreter,DEFAULT_REG_KEY_NUMTHREADS_INTERPRETER);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_THREADSPERPROC_INTERPRETER,m_dwThreadsPerProc_Interpreter,DEFAULT_REG_KEY_THREADSPERPROC_INTERPRETER);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_NUMTHREADS_BD,m_dwNumThreads_BD,DEFAULT_REG_KEY_NUMTHREADS_BD);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_THREADSPERPROC_BD,m_dwThreadsPerProc_BD,DEFAULT_REG_KEY_THREADSPERPROC_BD);
	//m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_PROCESSCDRSFLAG,m_dwProcessCDRsFlag,DEFAULT_REG_KEY_PROCESSCDRSFLAG);
	//m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_PROCESSSTUDYCDRS,m_dwProcessStudyCDRs,DEFAULT_REG_KEY_PROCESSSTUDYCDRS);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_NUMBEROFFILESTOPROCESS,m_dwNumberOfFilesToProcess,DEFAULT_REG_KEY_NUMBEROFFILESTOPROCESS);
	//m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_PROCESSINVALIDCDRS,m_dwProcessInvalidCDRs,DEFAULT_REG_KEY_PROCESSINVALIDCDRS);

    return true;
}

bool CReadParametersInstanceGeneral::SetParameters()
{
	m_pregValues->SetValueNotSync(REG_KEY_SCHEDULE						,m_dwSchedule						);
	m_pregValues->SetValueNotSync(REG_KEY_NUMTHREADS_INTERPRETER		,m_dwNumThreads_Interpreter			);
	m_pregValues->SetValueNotSync(REG_KEY_THREADSPERPROC_INTERPRETER	,m_dwThreadsPerProc_Interpreter		);
	m_pregValues->SetValueNotSync(REG_KEY_NUMTHREADS_BD					,m_dwNumThreads_BD					);
	m_pregValues->SetValueNotSync(REG_KEY_THREADSPERPROC_BD				,m_dwThreadsPerProc_BD				);
	//m_pregValues->SetValueNotSync(REG_KEY_PROCESSCDRSFLAG				,m_dwProcessCDRsFlag				);
	//m_pregValues->SetValueNotSync(REG_KEY_PROCESSSTUDYCDRS			,m_dwProcessStudyCDRs				);
	m_pregValues->SetValueNotSync(REG_KEY_NUMBEROFFILESTOPROCESS		,m_dwNumberOfFilesToProcess			);
	//m_pregValues->SetValueNotSync(REG_KEY_PROCESSINVALIDCDRS			,m_dwProcessInvalidCDRs				);

    return true;
}


// ------------------------------------------- Get
DWORD CReadParametersInstanceGeneral::GetSchedule() const {return m_dwSchedule;}
DWORD CReadParametersInstanceGeneral::GetNumThreads_Interpreter() const {return m_dwNumThreads_Interpreter;}
DWORD CReadParametersInstanceGeneral::GetThreadsPerProc_Interpreter() const {return m_dwThreadsPerProc_Interpreter;}
DWORD CReadParametersInstanceGeneral::GetNumThreads_BD() const {return m_dwNumThreads_BD;}
DWORD CReadParametersInstanceGeneral::GetThreadsPerProc_BD() const {return m_dwThreadsPerProc_BD;}
//DWORD CReadParametersInstanceGeneral::GetProcessCDRsFlag() const {return m_dwProcessCDRsFlag;}
//DWORD CReadParametersInstanceGeneral::GetProcessStudyCDRs() const {return m_dwProcessStudyCDRs;}
DWORD CReadParametersInstanceGeneral::GetNumberOfFilesToProcess() const {return m_dwNumberOfFilesToProcess;}
//DWORD CReadParametersInstanceGeneral::GetProcessInvalidCDRs() const {return m_dwProcessInvalidCDRs;}

// ---------------------------------------------------- set
void CReadParametersInstanceGeneral::SetSchedule(const DWORD dw_value){m_dwSchedule = dw_value;}
void CReadParametersInstanceGeneral::SetNumThreads_Interpreter(const DWORD dw_value){m_dwNumThreads_Interpreter = dw_value;}
void CReadParametersInstanceGeneral::SetThreadsPerProc_Interpreter(const DWORD dw_value){m_dwThreadsPerProc_Interpreter = dw_value;}
void CReadParametersInstanceGeneral::SetNumThreads_BD(const DWORD dw_value){m_dwNumThreads_BD = dw_value;}
void CReadParametersInstanceGeneral::SetThreadsPerProc_BD(const DWORD dw_value){m_dwThreadsPerProc_BD = dw_value;}
//void CReadParametersInstanceGeneral::SetProcessCDRsFlag(const DWORD dw_value){m_dwProcessCDRsFlag = dw_value;}
//void CReadParametersInstanceGeneral::SetProcessStudyCDRs(const DWORD dw_value){m_dwProcessStudyCDRs = dw_value;}
void CReadParametersInstanceGeneral::SetNumberOfFilesToProcess(const DWORD dw_value){m_dwNumberOfFilesToProcess = dw_value;}
//void CReadParametersInstanceGeneral::SetProcessInvalidCDRs(const DWORD dw_value){m_dwProcessInvalidCDRs = dw_value;}


// Settings
bool CReadParametersInstanceGeneral::CreateRegistryValues()
{
	CString strHkeyLocation=BASE_REGISTRY_KEY;
	CString strLocation=_T("");strLocation=strHkeyLocation+m_strCentralLocation;
	m_pregValues = new CRegistryValues(HKEY_LOCAL_MACHINE,strLocation);

	if (m_pregValues==NULL) return false;
	return true;
}
CString CReadParametersInstanceGeneral::GetCentralLocation() const {return m_strCentralLocation;}
void CReadParametersInstanceGeneral::SetCentralLocation(const CString& rstr_value){m_strCentralLocation = rstr_value;}
