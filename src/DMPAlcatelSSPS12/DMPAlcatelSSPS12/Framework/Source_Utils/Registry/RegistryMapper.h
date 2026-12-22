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
// NOTES:
//  - Macro definitions are at the end of the file
//  - Usage example are also at the end of the file
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
        <map>
        <vector>
        <memory>
        RegistryMonitoring.h
        SyncronizationPrimitives.h
*/


#include <hash_map>
#include <vector>
#include <memory>


#include "RegistryMonitoring.h"

#include "Source_Utils/Syncronization/SyncronizationPrimitives.h" 
#include "Source/CryptoHelpers.h"




/************************************************************************
|*              USAGE EXAMPLE                                           *
|************************************************************************
|* Usage 
|*
|*

#include "Registry.h"

#define     NORTEL_HOST_NAME_KEY					_T("Telnet_HostName")			//String
#define     NORTEL_USERNAME_KEY						_T("Telnet_UserName")			//String
#define     NORTEL_PASSWORD_KEY						_T("Telnet_UserPwd")			//String (com display "*" character)
#define     NORTEL_TIMEOUT_KEY						_T("Telnet_Timeout")			//Dword
#define     NORTEL_TELNET_PROMPT_KEY				_T("Telnet_Prompt")				//String

extern TCHAR const sRegKey[]="SOFTWARE\\To-Be";

class CRegistryMapperDerived: public TRegistryMapper<TRegistryConfigurator<sRegKey> >
{
public:
CRegistryMapperDerived()
{
}


BEGIN_REG_MAP_KEYS(_T("NortelProvisioningServer"))
REG_VALUE(NORTEL_HOST_NAME_KEY)
REG_VALUE(NORTEL_USERNAME_KEY,true)
REG_VALUE(NORTEL_TIMEOUT_KEY)
REG_VALUE(NORTEL_PASSWORD_KEY)
REG_VALUE(NORTEL_TELNET_PROMPT_KEY)
END_REG_MAP_KEYS

};

*/




//////////////////////////////////////////////////////////////////////////
//
// Class Definitons 
//
//////////////////////////////////////////////////////////////////////////
namespace FrameworkUtils { namespace Registry {


    using namespace ATLExtensions;
    using namespace FrameworkUtils::Synchronization;


    template <  class _TRegConfig,                                  //Static Registry Base Key Data
                class _TEncryptData=ToBeEncryptionData,             //Static Encryption Data Definition (Password + IV)
                class _TEncrypt=TCrypt3DES<CCryptImportRawKey>,     //Encryption Method
                class _TEncoder=TEncoder<TEncodeBase64> >           //Encoding Method
    class TRegistryMapper: 
        public TStaticMultiMonitoringNotifier< TRegistryMonitoring<_TRegConfig> > ,
        public FrameworkPatterns::TAsyncNotifier<>
    {
    public:

        typedef stdext::hash_map<stringT, stringT>        		mapRegInfoString;
        typedef stdext::hash_map<stringT, DWORD>    			mapRegInfoDWORD;
        typedef stdext::hash_map<stringT, vecBYTE>      	    mapRegInfovecBYTE;
        typedef stdext::hash_map<stringT, vecStringT>           mapRegInfovecStrings;  


    private:
        typedef     TRegistryMapper<_TRegConfig,_TEncryptData,_TEncrypt,_TEncoder>                              localClass;
        typedef     FrameworkUtils::Crypto::TEncryptDecryptHelper<_TEncryptData,_TEncrypt,_TEncoder>            cryptoClass;

    public:
        //////////////////////////////////////////////////////////////////////////
        //
        // Virtual Function that derived class must implement
        //
        //
        //////////////////////////////////////////////////////////////////////////
        
        virtual bool Initialize(LPCTSTR str_sub_key, bool bClearValues=true) = 0;

        //////////////////////////////////////////////////////////////////////////
        //
        // Constructor / Destructor
        //
        //////////////////////////////////////////////////////////////////////////
        TRegistryMapper(void):
            m_bInitialized(false)
        {
        }

        virtual ~TRegistryMapper(void)
        {        
            Unmonitor();
        }

        //////////////////////////////////////////////////////////////////////////
        //
        // GetValue methods (bool, DWORD, CString, vecBYTE)
        //
        //////////////////////////////////////////////////////////////////////////

        template <typename _TStr>
        bool GetValue(const _TStr& rstr_key,OUT bool& rbValue) const
        {

            DWORD dwValue=0;

            if (GetValue(rstr_key,dwValue) == false) {
                return false;
            }

            rbValue = dwValue==0 ? false : true;

            return true;

        }

        template <typename _TStr>
        bool GetValue(const _TStr& rstr_key,OUT DWORD& rdwValue) const
        {

            CAutoLockCriticalSection cSync(&m_csSyncObj);

            mapRegInfoDWORD::const_iterator it=m_mapRegInfoDWORD.find(rstr_key);

            if (it==m_mapRegInfoDWORD.end()) {
                RUNTIME_ASSERT(FALSE);
                return false;
            }

            rdwValue=(*it).second;
            return true;

        }



        template <typename _TStr>
        bool GetValue(const _TStr& rstr_key,OUT TCHAR* pstrValue, size_t str_size) const
        {
            CAutoLockCriticalSection cSync(&m_csSyncObj);

            mapRegInfoString::const_iterator it=m_mapRegInfoCString.find(rstr_key);

            if (it == m_mapRegInfoCString.end()) {
                RUNTIME_ASSERT(FALSE);
                return false;
            }

            _tcscpy_s(pstrValue, min (str_size, (size_t)(*it).second.GetLength() ), (*it).second.GetString() );

            return true;

        }

        template <typename _TStr>
        bool GetValue(const _TStr& rstr_key,OUT CString& rstrValue) const
        {
            stringT strTemp;

            bool bRet = GetValue(rstr_key,strTemp);

            rstrValue = strTemp.c_str();

            return bRet;
        }

        template <typename _TStr>
        bool GetValue(const _TStr& rstr_key,OUT stringT& rstrValue) const
        {
            CAutoLockCriticalSection cSync(&m_csSyncObj);

            mapRegInfoString::const_iterator it=m_mapRegInfoCString.find(rstr_key);

            if (it == m_mapRegInfoCString.end()) {
                RUNTIME_ASSERT(FALSE);
                return false;
            }

            rstrValue = (*it).second;
            return true;

        }


        template <typename _TStr>
        bool GetValue(const _TStr& rstr_key,OUT vecBYTE& rvecValue) const
        {
            CAutoLockCriticalSection cSync(&m_csSyncObj);

            mapRegInfovecBYTE::const_iterator it=m_mapRegInfovecBYTE.find(rstr_key);

            if (it == m_mapRegInfovecBYTE.end()) {
                RUNTIME_ASSERT(FALSE);
                return false;
            }

            rvecValue=(*it).second;
            return true;
        }


        template <typename _TStr>
        bool GetValue(const _TStr& rstr_key,OUT vecStringT& rvecValue) const
        {
            CAutoLockCriticalSection cSync(&m_csSyncObj);

            mapRegInfovecStrings::const_iterator it=m_mapRegInfovecCString.find(rstr_key);

            if (it == m_mapRegInfovecCString.end()) {
                RUNTIME_ASSERT(FALSE);
                return false;
            }

            rvecValue = (*it).second;
            return true;
        }


        template <typename _TStr>
        bool GetValue(const _TStr& rstr_key,OUT vecCString& rvecValue) const
        {
            vecStringT vecStr;

            if (false == GetValue(rstr_key, vecStr) ) {
                return false;
            }

            rvecValue.clear();
            for (vecStringT::const_iterator it = vecStr.begin(), itEnd = vecStr.end(); it != itEnd; ++it)
            {
                rvecValue.push_back( CString( (*it).c_str() ) );
            }

            return true;
        }


        void NotifyRegistration(void)
        {
            Initialize(m_strKeyName.c_str(),false);
            __super::NotifyRegistration();
        }


    private:

        //////////////////////////////////////////////////////////////////////////
        //
        // ReadRegValue methods (CString, DWORD, vecBYTE)
        //
        // ::Overload helpers to allow a unique interface with the reading of the 
        //  value from the registry
        //
        //////////////////////////////////////////////////////////////////////////
        long ReadRegValue(const stringT& rstrKey, OUT DWORD& dwValue)
        {

            return m_cRegBaseKey.QueryDWORDValue(rstrKey.c_str(),dwValue);
        }

        long ReadRegValue(const stringT& rstrKey, OUT stringT& rstrValue)
        {

            DWORD dwAllocBufferSize;

            RegQueryValueEx(m_cRegBaseKey,rstrKey.c_str(),NULL,NULL,NULL,&dwAllocBufferSize);

            if (dwAllocBufferSize==0) {
                return ((DWORD)-1);
            }

            std::auto_ptr<TCHAR> ptchBuffer(new TCHAR[dwAllocBufferSize]);
            long lRetVal=m_cRegBaseKey.QueryStringValue(rstrKey.c_str(),ptchBuffer.get(),&dwAllocBufferSize);

            if (lRetVal!=ERROR_SUCCESS) {
                return lRetVal;
            }

            rstrValue = stringT(ptchBuffer.get());

            return lRetVal;

        }

        long ReadRegValue(const stringT& rstrKey, OUT vecStringT& arrValues)
        {

            DWORD dwAllocBufferSize;

            RegQueryValueEx(m_cRegBaseKey,rstrKey.c_str(),NULL,NULL,NULL,&dwAllocBufferSize);

            if (dwAllocBufferSize==0) {
                return ((DWORD)-1);
            }

            std::auto_ptr<TCHAR> ptchBuffer(new TCHAR[dwAllocBufferSize]);
            long lRetVal=m_cRegBaseKey.QueryMultiStringValue(rstrKey.c_str(), ptchBuffer.get(), &dwAllocBufferSize);

            if (lRetVal!=ERROR_SUCCESS) {
                return lRetVal;
            }

            size_t   Index(0);
            size_t   StrLen;
            TCHAR*  pBuffer = ptchBuffer.get(); 
            while ( (StrLen = _tcslen( &pBuffer[Index]) ) != 0)
            {
                arrValues.push_back(stringT( &pBuffer[Index]) );
                Index += StrLen + 1;
            }        

            return lRetVal;

        }

        long ReadRegValue(const stringT& strKey,OUT vecBYTE& rvecValue)
        {


            DWORD dwSize=0;
            if (RegQueryValueEx(m_cRegBaseKey,strKey.c_str(),NULL,NULL,NULL,&dwSize)!= ERROR_SUCCESS) {
                RUNTIME_ASSERT(FALSE);
            }

            if (dwSize==0) {
                return ((DWORD)-1);
            }

            std::auto_ptr<BYTE> ptchBuffer(new BYTE[dwSize] );

            long lRet=m_cRegBaseKey.QueryBinaryValue(strKey.c_str(),ptchBuffer.get(),&dwSize);

            if (lRet!=ERROR_SUCCESS) {

                return lRet;
            }

            DWORD dwIndex=0;
            rvecValue.clear();
            for (BYTE *pbt=ptchBuffer.get(); dwIndex < dwSize; ++dwIndex, ++pbt) {

                rvecValue.push_back(pbt[dwIndex]);
            }


            return ERROR_SUCCESS;

        }





        LONG OpenRegistryKey(const stringT& ref_subkey) 
        {
            if (m_bInitialized==true) {
                return ERROR_SUCCESS;
            }

            stringT strRegKey;

            if (_tcslen(_TRegConfig::GetBaseRegistryKey())!=0) {            

                if (ref_subkey.empty()==false) {

                    strRegKey = _TRegConfig::GetBaseRegistryKey();
                    strRegKey += _T("\\");
                    strRegKey += ref_subkey;
                    //str.Format(_T("%s\\%s"),_TRegConfig::GetBaseRegistryKey(),ref_subkey.c_str());
                } else {
                    
                    strRegKey  = _TRegConfig::GetBaseRegistryKey();
                }
            }
            else {

                if (ref_subkey.empty()==false) {

                    strRegKey = ref_subkey;
                } else {
                    RUNTIME_ASSERT(FALSE);                
                    return -1;
                }   
            }


            long lRetVal=m_cRegBaseKey.Open(_TRegConfig::GetBaseKey(),strRegKey.c_str(),KEY_READ);
            
            if (lRetVal != ERROR_SUCCESS)	{
                RUNTIME_ASSERT(FALSE);
                return lRetVal;
            }

            Monitor(ref_subkey);

            m_bInitialized=true;

            return lRetVal;

        }

    protected:
        //////////////////////////////////////////////////////////////////////////
        // Protected Methods
        //
        //////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////
        //
        // Initialize Method
        //
        //////////////////////////////////////////////////////////////////////////
        LONG InitRegistryKey(LPCTSTR ref_subkey,LPCTSTR sub_key_name)
        {
            m_strKeyName = ref_subkey;

            stringT strKey(sub_key_name);            

            if (false == m_strKeyName.empty()) {                                  

                strKey = ref_subkey;
                strKey += _T("\\");
                strKey += sub_key_name;

                //strKey.Format(_T("%s\\%s"),ref_subkey,sub_key_name);
            }                             

            return OpenRegistryKey(strKey);
        }


        //////////////////////////////////////////////////////////////////////////
        //
        // ClearValues Method
        //
        // :: Clear all values for keys
        //
        //////////////////////////////////////////////////////////////////////////
        void ClearValues(void)
        {
            m_mapRegInfovecBYTE.clear();
            m_mapRegInfoDWORD.clear();
            m_mapRegInfoCString.clear();
        }


        //////////////////////////////////////////////////////////////////////////
        //
        // SetRegistryEntry Method
        //
        // :: Loads key value from registry inserting it by type on the correct map 
        //
        //////////////////////////////////////////////////////////////////////////
        bool SetRegistryEntry(const stringT rstrKeyName, bool bEncripted=false)
        {

            DWORD dwType;
            DWORD dwRetVal=RegQueryValueEx(m_cRegBaseKey.m_hKey,rstrKeyName.c_str(),NULL,&dwType,NULL,NULL);

            if (dwRetVal!=ERROR_SUCCESS) {
                RUNTIME_ASSERT(FALSE);
                return false;
            }


            switch(dwType) {
            case REG_BINARY:
                {
                    vecBYTE vecByte;
                    ReadRegValue(rstrKeyName,vecByte);

                    if (bEncripted==true) {

                        cryptoClass::DecryptData(vecByte);
                    }

                    CAutoLockCriticalSection cSync(&m_csSyncObj);

                    m_mapRegInfovecBYTE[rstrKeyName] = vecByte;

                    return true;
                    break;
                }

                //REG_DWORD == REG_DWORD_LITTLE_ENDIAN
            case REG_DWORD: 
                {
                    RUNTIME_ASSERT(!bEncripted);

                    DWORD dwVal;
                    ReadRegValue(rstrKeyName,dwVal);

                    CAutoLockCriticalSection cSync(&m_csSyncObj);

                    m_mapRegInfoDWORD[rstrKeyName] = dwVal;

                    return true;
                    break;
                }

            case REG_SZ:
                {	
                    stringT strVal;
                    ReadRegValue(rstrKeyName,strVal);

                    if (bEncripted==true) {

                        cryptoClass::DecryptData(strVal);
                    }

                    CAutoLockCriticalSection cSync(&m_csSyncObj);

                    m_mapRegInfoCString[rstrKeyName]=strVal;

                    return true;                  
                    break;
                }

            case REG_MULTI_SZ:
                {
                    vecStringT vecVals;

                    ReadRegValue(rstrKeyName,vecVals);

                    if (bEncripted==true) {

                        cryptoClass::DecryptData(vecVals);
                    }

                    CAutoLockCriticalSection cSync(&m_csSyncObj);

                    m_mapRegInfovecCString[rstrKeyName] = vecVals;

                    return true;                
                    break;
                }
            default:
                RUNTIME_ASSERT(FALSE);
                return false;
            }

            return false;
        }


    private:
        //Variables
        mapRegInfoString	    m_mapRegInfoCString;
        mapRegInfoDWORD		    m_mapRegInfoDWORD;
        mapRegInfovecBYTE	    m_mapRegInfovecBYTE;
        mapRegInfovecStrings    m_mapRegInfovecCString;

        CRegKey				    m_cRegBaseKey;

        stringT                 m_strKeyName;

        bool                    m_bInitialized;
    protected:	

        mutable CCriticalSectionAutoInit    m_csSyncObj;

    };


    //////////////////////////////////////////////////////////////////////////
    //
    // MACRO DEFINITONS HELPERS
    //
    //////////////////////////////////////////////////////////////////////////


#define BEGIN_REG_MAP_KEYS(def_sub_key_name)    template<typename _TStr>                                                                    \
                                                bool Initialize(const _TStr& rstr_sub_key = _TStr(_T("")), bool bClearValues = true)        \
                                                {                                                                                           \
                                                    return Initialize(c_str_ptr(rstr_sub_key), bClearValues);                                      \
                                                }                                                                                           \
                                                bool Initialize(LPCTSTR str_sub_key = _T(""), bool bClearValues = true)                     \
                                                {                                                                                           \
                                                    FrameworkUtils::Synchronization::CAutoLockCriticalSection cSync(&m_csSyncObj);	        \
                                                    if ( bClearValues==true) ClearValues();		                                            \
                                                    if ( InitRegistryKey( str_sub_key, c_str_ptr(def_sub_key_name) )!=0 ) return false;	

#define REG_VALUE(def_key_name)					SetRegistryEntry(def_key_name);

#define ENCRYPTED_REG_VALUE(def_key_name)		SetRegistryEntry(def_key_name,true);

#define END_REG_MAP_KEYS						return true;}


}};//END NAMESPACE


