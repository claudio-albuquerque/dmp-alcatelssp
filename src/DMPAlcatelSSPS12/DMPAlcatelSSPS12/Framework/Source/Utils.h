#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif



#undef MsgWaitForMultipleObjects
#define MsgWaitForMultipleObjects(A,B,C,D,E) MsgWaitForMultipleObjectsEx(A,B,D,E,C|MWMO_INPUTAVAILABLE)

namespace FrameworkUtils {

//
// Functions
//

inline BOOL PostThreadMessageEx(IN DWORD idThread,IN UINT Msg,IN WPARAM wParam,IN LPARAM lParam,IN DWORD RetryTimes=3, IN DWORD WaitTime=500)
{
    for (;RetryTimes>0; --RetryTimes ) {
        if (PostThreadMessage(idThread,Msg,wParam,lParam)!=FALSE)
        { 
            return TRUE;
        }
        if (GetLastError()==ERROR_INVALID_THREAD_ID) {
            return FALSE;
        } else {
            Sleep(WaitTime);
            continue;
        }

    }

    return FALSE;
}

/*
 ResolveServiceDirectory() - Returns the binary installation directory for a specific service.

 ARGS: IN ref_service_name : Service Name in SCM.

 Returns the Directory or "" in case of failure
*/
static CString ResolveServiceDirectory(const CString& ref_service_name)
{
    if (ref_service_name.IsEmpty()==true) {
        return _T("");
    }

    SC_HANDLE schSCManager=OpenSCManager(NULL,NULL,SC_MANAGER_CONNECT|GENERIC_READ);

    if (schSCManager==NULL) {
        return _T("");
    }

    SC_HANDLE schSCService=OpenService(schSCManager,ref_service_name,SERVICE_QUERY_CONFIG);

    if (schSCService==NULL) {
        CloseServiceHandle(schSCManager);
        return _T("");
    }

    DWORD   dwBytesNeeded=0;
    BOOL bRetVal=QueryServiceConfig(schSCService,NULL,0,&dwBytesNeeded);
    if (bRetVal!=FALSE && GetLastError()!=ERROR_INSUFFICIENT_BUFFER) {
        CloseServiceHandle(schSCManager);
        CloseServiceHandle(schSCService);
        return _T("");
    }


    LPQUERY_SERVICE_CONFIG pServiceConfig=reinterpret_cast<LPQUERY_SERVICE_CONFIG> (new BYTE[dwBytesNeeded]);
    DWORD dwBufferSize=dwBytesNeeded;

    bRetVal=QueryServiceConfig(schSCService,pServiceConfig,dwBufferSize,&dwBytesNeeded);

    CloseServiceHandle(schSCManager);
    CloseServiceHandle(schSCService);

    if (bRetVal==FALSE) {
        delete [] pServiceConfig;
        return _T("");
    }

    CString strPathName(pServiceConfig->lpBinaryPathName);

    delete [] pServiceConfig;

    CString strRetVal(strPathName,strPathName.ReverseFind(_T('\\')));
    strRetVal.Delete(0,1);
    return strRetVal;
}


/*
ResolveServiceDirectory() - Returns the name of the service associated with a specific PID.

ARGS: IN dwPID : PID of service.

Returns the Name of the Service or "" in case of failure
*/
static CString ResolveServiceName(unsigned long dwPID)
{
    if (dwPID==0) {
        return _T("");
    }

    SC_HANDLE scHangle=OpenSCManager(NULL,NULL,SC_MANAGER_CONNECT|SC_MANAGER_ENUMERATE_SERVICE);

    if (scHangle==NULL) {
        return _T("");
    }

    BYTE   *lpServiceList=NULL;
    DWORD   dwBufferSize=0;
    DWORD   dwBytesNeeded=0;
    DWORD   dwServicesReturned=0;
    DWORD   dwResumeHandle=0;
    BOOL bRetVal=EnumServicesStatusEx(scHangle, SC_ENUM_PROCESS_INFO,SERVICE_WIN32,SERVICE_ACTIVE,
        lpServiceList,dwBufferSize,&dwBytesNeeded,&dwServicesReturned,&dwResumeHandle,NULL);

    if (bRetVal!=FALSE && GetLastError()!=ERROR_MORE_DATA) {
        CloseServiceHandle(scHangle);
        return _T("");
    }


    lpServiceList=new BYTE[dwBytesNeeded];
    dwBufferSize=dwBytesNeeded;

    bRetVal=EnumServicesStatusEx(scHangle, SC_ENUM_PROCESS_INFO,SERVICE_WIN32,SERVICE_ACTIVE,
        lpServiceList,dwBufferSize,&dwBytesNeeded,&dwServicesReturned,&dwResumeHandle,NULL);

    CloseServiceHandle(scHangle);

    if (bRetVal==FALSE) {
        delete [] lpServiceList;
    }

    ENUM_SERVICE_STATUS_PROCESS* lpEnumServiceList=reinterpret_cast<ENUM_SERVICE_STATUS_PROCESS*> (lpServiceList);


    CString strRetVal;        
    for (DWORD n=0;n<dwServicesReturned;n++)
    {
        ENUM_SERVICE_STATUS_PROCESS* lpEnum=&(lpEnumServiceList[n]);


        if (lpEnum->ServiceStatusProcess.dwProcessId==dwPID)
        {
            strRetVal=lpEnum->lpServiceName;

            break;
        }
    }


    delete [] lpServiceList;


    return strRetVal;
}


} //END NAMESPACE