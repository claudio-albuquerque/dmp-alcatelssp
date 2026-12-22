//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Implementation of SQL Rowset Fast Load
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
    <vector>
    ..\bins\_ServiceManagment.tlb
*/


#pragma warning (push)
#pragma warning (disable:4192) //automatically excluding '....' while importing type library '..\bins\_ServiceManagment.tlb'

#import "..\bins\_ServiceManagment.tlb" raw_interfaces_only named_guids no_namespace

#pragma warning (pop)

#include <vector>

//TraceLog Message Definition
//#include "ServiceRegistration.h.tmh" 


namespace FrameworkService { namespace WMI {


class CMonitoringHelpers
{
public:
	struct SRegistrationInfo {
		CString strModule;
		CString strDescription;
		CLSID	guidClsid;
		CLSID	guidIID;
	};

	typedef std::vector<SRegistrationInfo>	vecRegistrationInfo;

private:
    CMonitoringHelpers(void)
    {
    }
    CMonitoringHelpers(const CMonitoringHelpers&)
    {
    }
    ~CMonitoringHelpers(void)
    {
    }

public:
    //////////////////////////////////////////////////////////////////////////
    // ServiceManagmentRegistration
    // 
    //  - Register the all services passed on vecRegistrationInfo
    //
    //////////////////////////////////////////////////////////////////////////
    static HRESULT ServiceManagmentRegistration(vecRegistrationInfo& ref_registration)
    {
        HRESULT hr;

        for (vecRegistrationInfo::iterator it=ref_registration.begin();it!=ref_registration.end();it++)
        {
            hr=RegisterService((*it).guidIID,(*it).guidClsid,(*it).strModule,(*it).strDescription);
            if (hr!=S_OK)
            {
                return hr;
            }
        }

        return S_OK;

    };

    static HRESULT RegisterService(UUID uuidInterface, UUID uuidCoClass, CString strService, CString strDescription)
    {

        CComPtr<IServiceRegistrations> piServiceRegs;


        CComBSTR bstrService(strService);
        CComBSTR bstrDescription(strDescription);


        TCHAR *ptch=new TCHAR [MAX_PATH];
        DWORD dwSize=MAX_PATH;
        if (GetComputerNameEx(ComputerNameDnsFullyQualified,ptch,&dwSize)==0)
        {
            DWORD dwGetLastError=GetLastError();

            if (dwGetLastError==ERROR_MORE_DATA) {
                delete [] ptch;
                ptch=new TCHAR [dwSize+1];
                if (GetComputerNameEx(ComputerNameDnsFullyQualified,ptch,&dwSize)==0)
                {
                    delete [] ptch;
                    return HRESULT_FROM_WIN32(GetLastError());
                }
            }

            delete [] ptch;
            return HRESULT_FROM_WIN32(GetLastError());
        }


        CComBSTR bstrMachine;
        bstrMachine.Attach(CString(ptch).AllocSysString());
        delete [] ptch;

        LPOLESTR lpoleInterface,lpoleCoClass;
        HRESULT hr=StringFromIID(uuidInterface,&lpoleInterface);

        if (hr!=S_OK) {

            return hr;
        }

        hr=StringFromIID(uuidCoClass,&lpoleCoClass);

        if (hr!=S_OK) {

            CoTaskMemFree(lpoleInterface);
            return hr;
        }

        CComBSTR bstrCoClass(lpoleCoClass);
        CComBSTR bstrIID(lpoleInterface);

        CoTaskMemFree(lpoleInterface);
        CoTaskMemFree(lpoleCoClass);

        hr=piServiceRegs.CoCreateInstance(CLSID_CServiceRegistrations);

        if (hr!=S_OK) {
            return hr;
        }

        hr=piServiceRegs->RegisterService(bstrIID,bstrCoClass,bstrMachine,bstrService,bstrDescription);


        return hr;
    }
}; // CMonitoringHelpers

}}; //END Namespace