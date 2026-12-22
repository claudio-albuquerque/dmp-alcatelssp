#pragma once


// Log - Através do Componente de Log


// InstanceGeneral: para as Instâncias
#define REG_KEY_SCHEDULE							_T("SCHEDULE")
#define REG_KEY_NUMTHREADS_INTERPRETER              _T("NUMTHREADS_INTERPRETER")
#define REG_KEY_NUMTHREADS_BD                       _T("NUMTHREADS_BD")
#define REG_KEY_THREADSPERPROC_INTERPRETER          _T("THREADSPERPROC_INTERPRETER")
#define REG_KEY_THREADSPERPROC_BD                   _T("THREADSPERPROC_BD")

#define REG_KEY_BD_NUMBEROFFILESTOPROCESS           _T("NumberOfFilesToProcess")
#define REG_KEY_BD_PROCESSCDRSFLAG                  _T("ProcessCDRsFlag")


//Base->Tipo de Instancia->Instancia->BD
#define REG_KEY_BD_SP_CONNECTION_STRING			    _T("DBConnectionSP")
#define REG_KEY_BD_UPLOADTABLES_CONNECTION_STRING	_T("DBConnectionUploadTables")
#define REG_KEY_BD_CALLSPFINALIZERCDR			    _T("CallFinalizerSP")
#define REG_KEY_BD_SPFINALIZERCDR				    _T("FinalizerSP")
#define REG_KEY_BD_NUMBEROFRETRIES                  _T("NumberOfRetries")
#define REG_KEY_BD_RETRYSLEEPTIME                   _T("RetrySleepTime")
#define REG_KEY_BD_ONFAILUREMOVETOERROR             _T("OnFailureMoveToError")
#define REG_KEY_BD_COMMITLIMIT                      _T("CommitLimit")
#define REG_KEY_BD_GETMAXIDSP                       _T("GetMaxIDSP")
#define REG_KEY_BD_USEGLOBALFILEIDMANAGER           _T("UseGlobalFileIDManager")

//Base->Tipo de Instancia->Instancia->FILES
#define REG_KEY_FILEMASK					        _T("FileMask")
#define REG_KEY_DESTINATIONDIR						_T("DestinationDir")
#define REG_KEY_SOURCEDIR						    _T("SourceDir")
#define REG_KEY_ERRORDIR						    _T("ErrorDir")

//
// Specific for Detailed_Billing Instance
//
#define REG_KEY_BD_UPLOADTABLENAME_DB               _T("UploadTableName_DB")
#define REG_KEY_BD_UPLOADTABLENAME_DBIN             _T("UploadTableName_DBIN")

//
// Specific for Tool_Ticketing Instance
//
#define REG_KEY_BD_UPLOADTABLENAME_TTK               _T("UploadTableName_TTK")




class CRegistryInstanceGeneral : public Registry::TRegistryMapper<RegistryConfig>
{
public:
    BEGIN_REG_MAP_KEYS(_T(""))
        REG_VALUE(REG_KEY_SCHEDULE);        
        REG_VALUE(REG_KEY_NUMTHREADS_INTERPRETER);
        REG_VALUE(REG_KEY_NUMTHREADS_BD);
        REG_VALUE(REG_KEY_THREADSPERPROC_INTERPRETER);
        REG_VALUE(REG_KEY_THREADSPERPROC_BD);

        REG_VALUE(REG_KEY_BD_NUMBEROFFILESTOPROCESS);
        REG_VALUE(REG_KEY_BD_PROCESSCDRSFLAG);

    END_REG_MAP_KEYS


public:
    CRegistryInstanceGeneral ();
    virtual ~CRegistryInstanceGeneral(void);
};


class CRegistryCache : public Registry::TRegistryMapper<RegistryConfig>
{
public:
	

    BEGIN_REG_MAP_KEYS(_T("Cache"))
        REG_VALUE(REG_KEY_CACHE_RENEW_SCHEDULE) 
        ENCRYPTED_REG_VALUE(REG_KEY_CACHE_DBCONNECTION)
        REG_VALUE(REG_KEY_DATE_CACHE_SP)
        REG_VALUE(REG_KEY_PHONENUMBER_CACHE_SP)
        REG_VALUE(REG_KEY_CACHE_RENEW_STARTTIME)
        REG_VALUE(REG_KEY_CACHE_FLAG)
        REG_VALUE(REG_KEY_NUMBERINGPLAN_CACHE_SP)
    END_REG_MAP_KEYS

public:
    CRegistryCache ();
    virtual ~CRegistryCache(void);
};


class CRegistryBDConfig : public Registry::TRegistryMapper< RegistryConfig >
{
public:
    BEGIN_REG_MAP_KEYS(_T("BD"))
        ENCRYPTED_REG_VALUE( REG_KEY_BD_SP_CONNECTION_STRING)
        ENCRYPTED_REG_VALUE( REG_KEY_BD_UPLOADTABLES_CONNECTION_STRING)
        REG_VALUE( REG_KEY_BD_SPFINALIZERCDR)
        REG_VALUE( REG_KEY_BD_CALLSPFINALIZERCDR)
        REG_VALUE( REG_KEY_BD_GETMAXIDSP)
        REG_VALUE( REG_KEY_BD_COMMITLIMIT)
        REG_VALUE( REG_KEY_BD_NUMBEROFRETRIES)
        REG_VALUE( REG_KEY_BD_RETRYSLEEPTIME)
        REG_VALUE( REG_KEY_BD_ONFAILUREMOVETOERROR)
        REG_VALUE( REG_KEY_BD_USEGLOBALFILEIDMANAGER)
    END_REG_MAP_KEYS

public:
    CRegistryBDConfig (const CString& ref_subkey);
    CRegistryBDConfig();
    virtual ~CRegistryBDConfig (void);
};


class CRegistryFilesConfig : public Registry::TRegistryMapper< RegistryConfig >
{
public:
	BEGIN_REG_MAP_KEYS(_T("FILES"))
        REG_VALUE( REG_KEY_FILEMASK)
        REG_VALUE( REG_KEY_DESTINATIONDIR)
        REG_VALUE( REG_KEY_SOURCEDIR)	
        REG_VALUE( REG_KEY_ERRORDIR)
	END_REG_MAP_KEYS

public:
	CRegistryFilesConfig (const CString& ref_subkey);
	CRegistryFilesConfig();
	virtual ~CRegistryFilesConfig (void);
};


//
// Specific for Detailed_Billing Instance
//
class CRegistryBDDetailedBillingConfig : public Registry::TRegistryMapper< RegistryConfig >
{
public:
    BEGIN_REG_MAP_KEYS(_T("BD"))
        REG_VALUE( REG_KEY_BD_UPLOADTABLENAME_DB)
        REG_VALUE( REG_KEY_BD_UPLOADTABLENAME_DBIN)
    END_REG_MAP_KEYS

public:
    CRegistryBDDetailedBillingConfig (const CString& ref_subkey);
    CRegistryBDDetailedBillingConfig();
    virtual ~CRegistryBDDetailedBillingConfig (void);
};


//
// Specific for Toll_Ticketing Instance
//
class CRegistryBDTollTicketingConfig : public Registry::TRegistryMapper< RegistryConfig >
{
public:
    BEGIN_REG_MAP_KEYS(_T("BD"))
        REG_VALUE( REG_KEY_BD_UPLOADTABLENAME_TTK)
    END_REG_MAP_KEYS

public:
    CRegistryBDTollTicketingConfig (const CString& ref_subkey);
    CRegistryBDTollTicketingConfig();
    virtual ~CRegistryBDTollTicketingConfig (void);
};