#pragma once


////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------
#define REG_KEY_SCHEDULE								_T("SCHEDULE")
#define REG_KEY_NUMTHREADS_INTERPRETER					_T("NumThreads_Interpreter")
#define REG_KEY_THREADSPERPROC_INTERPRETER				_T("ThreadsPerProc_Interpreter")
#define REG_KEY_NUMTHREADS_BD							_T("NumThreads_BD")
#define REG_KEY_THREADSPERPROC_BD						_T("ThreadsPerProc_BD")
#define REG_KEY_PROCESSCDRSFLAG							_T("ProcessCDRsFlag")
#define REG_KEY_PROCESSSTUDYCDRS						_T("ProcessStudyCDRs")
#define REG_KEY_NUMBEROFFILESTOPROCESS					_T("NumberOfFilesToProcess")
#define REG_KEY_PROCESSINVALIDCDRS						_T("ProcessInvalidCDRs")

//--------------------------------------------------------

//default values
#define DEFAULT_REG_KEY_SCHEDULE							60
#define DEFAULT_REG_KEY_NUMTHREADS_INTERPRETER				2
#define DEFAULT_REG_KEY_THREADSPERPROC_INTERPRETER			1
#define DEFAULT_REG_KEY_NUMTHREADS_BD						1
#define DEFAULT_REG_KEY_THREADSPERPROC_BD					0
#define DEFAULT_REG_KEY_PROCESSCDRSFLAG						0
#define DEFAULT_REG_KEY_PROCESSSTUDYCDRS					0
#define DEFAULT_REG_KEY_NUMBEROFFILESTOPROCESS				0
#define DEFAULT_REG_KEY_PROCESSINVALIDCDRS					0


////////////////////////////////////////////////////////////////////////////////
// Include file
////////////////////////////////////////////////////////////////////////////////
#include ".\..\..\Shared\Source\RegistryValues.h"

////////////////////////////////////////////////////////////////////////////////
// Class CReadParametersInstanceGeneral
////////////////////////////////////////////////////////////////////////////////
class CReadParametersInstanceGeneral
	// : protected CRegistryValues
{
public:
	CReadParametersInstanceGeneral();
	~CReadParametersInstanceGeneral(void);

	bool LoadParameters();
    bool SetParameters();
    
    //-------	get
	DWORD GetSchedule()const;
	DWORD GetNumThreads_Interpreter()const;
	DWORD GetThreadsPerProc_Interpreter()const;
	DWORD GetNumThreads_BD()const;
	DWORD GetThreadsPerProc_BD()const;
	//DWORD GetProcessCDRsFlag()const;
	//DWORD GetProcessStudyCDRs()const;
	DWORD GetNumberOfFilesToProcess()const;
	//DWORD GetProcessInvalidCDRs()const;
	
	
	//-------	set
	void SetSchedule(const DWORD dw_value);
	void SetNumThreads_Interpreter(const DWORD dw_value);
	void SetThreadsPerProc_Interpreter(const DWORD dw_value);
	void SetNumThreads_BD(const DWORD dw_value);
	void SetThreadsPerProc_BD(const DWORD dw_value);
	//void SetProcessCDRsFlag(const DWORD dw_value);
	//void SetProcessStudyCDRs(const DWORD dw_value);
	void SetNumberOfFilesToProcess(const DWORD dw_value);
	//void SetProcessInvalidCDRs(const DWORD dw_value);

	// Settings
	CRegistryValues* m_pregValues;
	bool CreateRegistryValues();
	CString GetCentralLocation() const;
	void SetCentralLocation(const CString& rstr_value);

private:
	DWORD m_dwSchedule;						// SCHEDULE
	DWORD m_dwNumThreads_Interpreter;		// Numero de threads para o descodificador de CDRs
	DWORD m_dwThreadsPerProc_Interpreter;	// (true ou false) se o numero especificado deve ser global ou por processador
	DWORD m_dwNumThreads_BD;				// Numero de threads para o acesso à base de dados
	DWORD m_dwThreadsPerProc_BD;			// (true ou false) se o numero especificado deve ser global ou por processador
	//DWORD m_dwProcessCDRsFlag;
	//DWORD m_dwProcessStudyCDRs;
	DWORD m_dwNumberOfFilesToProcess;
	//DWORD m_dwProcessInvalidCDRs;


	//Settings
	CString m_strCentralLocation;

};
