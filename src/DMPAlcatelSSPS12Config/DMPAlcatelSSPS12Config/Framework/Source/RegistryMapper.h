#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif



// Notes:
//  - Macro definitions are at the end of the file
//  - Usage example are also at the end of the file

#define     BUFFER_SIZE                 256
#define		PASSWORD_COPY_SIZE			10
#define		PASSWORD_START_INDEX		6



#include <map>
#include <vector>
#include <memory>

//
// Dependencies
//
#include "PatternsImp.h"
#include "SyncUtils.h" 
#include "atlextensions.h"

using namespace ATLExtensions;
using namespace FrameworkUtils::Synchronization;


namespace ServiceFramework 
{

template <  class _TRegConfig,                                  //Static Registry Base Key Data
            class _TEncryptData=ToBeEncryptionData,             //Static Encryption Data Definition (Password + IV)
            class _TEncrypt=TCrypt3DES<CCryptImportRawKey>,     //Encryption Method
            class _TEncoder=TEncoder<TEncodeBase64> >           //Encoding Method
class TRegistryMapper: 
        public Patterns::TStaticMultiMonitoringNotifier< Patterns::TRegistryMonitoring<_TRegConfig> > ,
        public Patterns::TAsyncNotifier<>
{
public:

	typedef std::vector<BYTE>					vectorBYTE;
    typedef std::map<CString, CString>			mapRegInfoCString;
	typedef std::map<CString, DWORD>			mapRegInfoDWORD;
	typedef std::map<CString, vectorBYTE >		mapRegInfovecBYTE;

    //Variables
private:
    mapRegInfoCString	m_mapRegInfoCString;
    mapRegInfoDWORD		m_mapRegInfoDWORD;
    mapRegInfovecBYTE	m_mapRegInfovecBYTE;

    CRegKey				m_cRegBaseKey;

    CString             m_strKeyName;

    bool                m_bInitialized;
protected:	
    //CRITICAL_SECTION	m_csSyncObj;
    CCriticalSectionAutoInit    m_csSyncObj;
public:

    //////////////////////////////////////////////////////////////////////////
    //
    // Virtual Function that derived class must implement
    //
    //
    //////////////////////////////////////////////////////////////////////////
    virtual bool Initialize(const CString& rstr_sub_key=CString(_T("")), bool bClearValues=true)=0;

    //////////////////////////////////////////////////////////////////////////
    //
    // Constructor / Destructor
    //
    //////////////////////////////////////////////////////////////////////////
    TRegistryMapper(void):
        m_bInitialized(false)
    {
//         BOOL bRetVal=InitializeCriticalSectionAndSpinCount(&m_csSyncObj,100);
// 
//         if  (bRetVal==FALSE) {
//             ASSERT(FALSE);
//         }
    }

    virtual ~TRegistryMapper(void)
    {        
        Unmonitor();
        
//         DeleteCriticalSection(&m_csSyncObj);
        
    }

    //////////////////////////////////////////////////////////////////////////
    //
    // GetValue methods (DWORD,CString, vecBYTE)
    //
    //////////////////////////////////////////////////////////////////////////
    bool GetValue(const CString strKey,OUT DWORD& rdwValue)
    {

        CAutoLockCriticalSection cSync(&m_csSyncObj);

        mapRegInfoDWORD::iterator it=m_mapRegInfoDWORD.find(strKey);

        if (it==m_mapRegInfoDWORD.end()) {
            ASSERT(FALSE);
            return false;
        }

        rdwValue=(*it).second;
        return true;

    }


    bool GetValue(const CString strKey,OUT CString& rstrValue)
    {
        CAutoLockCriticalSection cSync(&m_csSyncObj);

        mapRegInfoCString::iterator it=m_mapRegInfoCString.find(strKey);

        if (it==m_mapRegInfoCString.end()) {
            ASSERT(FALSE);
            return false;
        }

        rstrValue=(*it).second;
        return true;

    }


    bool GetValue(const CString strKey,OUT vectorBYTE& rvecValue)
    {
        CAutoLockCriticalSection cSync(&m_csSyncObj);

        mapRegInfovecBYTE::iterator it=m_mapRegInfovecBYTE.find(strKey);

        if (it==m_mapRegInfovecBYTE.end()) {
            ASSERT(FALSE);
            return false;
        }

        rvecValue=(*it).second;
        return true;
    }


    void NotifyRegistration()
    {
        Initialize(m_strKeyName,false);
        __super::NotifyRegistration();
        //Patterns::TAsyncNotifier<>::NotifyRegistration();
    }
    
    
private:
    //////////////////////////////////////////////////////////////////////////
    // Private Methods
    //
    //////////////////////////////////////////////////////////////////////////

    //////////////////////////////////////////////////////////////////////////
    //
    // ReadRegValue methods (CString, DWORD, vecBYTE)
    //
    // ::Overload helpers to allow a unique interface with the reading of the 
    //  value from the registry
    //
    //////////////////////////////////////////////////////////////////////////
    long ReadRegValue(const CString& rstrKey, OUT DWORD& dwValue)
    {

        return m_cRegBaseKey.QueryDWORDValue(rstrKey,dwValue);
    }

    long ReadRegValue(const CString& rstrKey, OUT CString& rstrValue)
    {

        DWORD dwAllocBufferSize;

        RegQueryValueEx(m_cRegBaseKey,rstrKey,NULL,NULL,NULL,&dwAllocBufferSize);

        if (dwAllocBufferSize==0) {
            return ((DWORD)-1);
        }

        std::auto_ptr<TCHAR> ptchBuffer(new TCHAR[dwAllocBufferSize]);
        long lRetVal=m_cRegBaseKey.QueryStringValue(rstrKey,ptchBuffer.get(),&dwAllocBufferSize);

        if (lRetVal!=ERROR_SUCCESS) {
            return lRetVal;
        }

        rstrValue=CString(ptchBuffer.get());

        return lRetVal;

    }

    long ReadRegValue(const CString strKey,OUT vectorBYTE& rvecValue)
    {


        DWORD dwSize=0;
        if (RegQueryValueEx(m_cRegBaseKey,strKey,NULL,NULL,NULL,&dwSize)!= ERROR_SUCCESS) {
            ASSERT(FALSE);
        }

        if (dwSize==0) {
            return ((DWORD)-1);
        }

        std::auto_ptr<BYTE> ptchBuffer(new BYTE[dwSize] );

        long lRet=m_cRegBaseKey.QueryBinaryValue(strKey,ptchBuffer.get(),&dwSize);

        if (lRet!=ERROR_SUCCESS) {

            return lRet;
        }

        DWORD dwIndex=0;
        rvecValue.clear();
        for (BYTE *pbt=ptchBuffer.get();dwIndex<dwSize;dwIndex++,pbt++) {

            rvecValue.push_back(pbt[dwIndex]);
        }


        return ERROR_SUCCESS;

    }




    //////////////////////////////////////////////////////////////////////////
    //
    // Encryption / Decryption methods (CString, vecBYTE)
    //
    //////////////////////////////////////////////////////////////////////////
    bool DecryptData(IN OUT vectorBYTE& vecSource)
    {   
        CHeapPtrEx<BYTE> OutBuffer;
        CHeapPtrEx<BYTE> InBuffer;

        InBuffer.Allocate(vecSource.size());
        memcpy(InBuffer,&vecSource[0],vecSource.size());

        _TEncoder cEncode;
        if (cEncode.Decode(InBuffer,OutBuffer)==false) {
            return false;
        }

        _TEncrypt cEncrypt;
        
        if (cEncrypt.Decrypt(_TEncryptData::GetPassword(),_TEncryptData::GetIV(),OutBuffer)==false) {
            return false;
        }
        
        vecSource.clear();
        vecSource.reserve(OutBuffer.GetSize());

        memcpy(&vecSource[0],OutBuffer,OutBuffer.GetSize());

        return true;
    }


    bool DecryptData(IN OUT CString& strData)
    {

        CHeapPtrEx<BYTE> OutBuffer;
                
        _TEncoder cEncode;
        if (cEncode.Decode(strData,OutBuffer)==false) {
            return false;
        }

        _TEncrypt cEncrypt;

        if (cEncrypt.Decrypt(_TEncryptData::GetPassword(),_TEncryptData::GetIV(),OutBuffer)==false) {
            return false;
        }

        strData=(CStringA((char*)((BYTE*)OutBuffer),(int)OutBuffer.GetSize()));

        return true;
    }


    bool EncryptData(IN OUT CString& strData)
    {
        CHeapPtrEx<BYTE> InBuffer;

        InBuffer.Allocate((strData.GetLength()) );
        memcpy (InBuffer,strData.GetBuffer(), (strData.GetLength()) );

        _TEncrypt cEncrypt;

        if (cEncrypt.Encrypt(_TEncryptData::GetPassword(),_TEncryptData::GetIV(),InBuffer)==false) {
            return false;
        }

        _TEncoder cEncode;
        if (cEncode.Encode(InBuffer,strData)==false) {
            return false;
        }

        return true;
    }

    bool EncryptData(IN OUT vectorBYTE& vecSource)
    {
        CHeapPtrEx<BYTE> InBuffer;
        CHeapPtrEx<BYTE> OutBuffer;

        InBuffer.Allocate((strData.GetLength()) );
        memcpy (InBuffer,strData.GetBuffer(), (strData.GetLength()) );

        _TEncrypt cEncrypt;

        if (cEncrypt.Encrypt(_TEncryptData::GetPassword(),_TEncryptData::GetIV(),InBuffer)==false) {
            return false;
        }

        _TEncoder cEncode;
        if (cEncode.Encode(InBuffer,OutBuffer)==false) {
            return false;
        }

        vecSource.clear();
        vecSource.reserve(OutBuffer.GetSize());

        memcpy(&vecSource[0],OutBuffer,OutBuffer.GetSize());

        return true;
    }


    LONG OpenRegistryKey(const CString& ref_subkey) 
    {
        if (m_bInitialized==true) {
            return ERROR_SUCCESS;
        }

        CString str;
		
		// Esta alteração permite que o _TRegConfig::GetBaseRegistryKey() seja vazio.
		if (_tcslen(_TRegConfig::GetBaseRegistryKey())!=0)
		{            
			if (ref_subkey.IsEmpty()==false) {
				str.Format(_T("%s\\%s"),_TRegConfig::GetBaseRegistryKey(),ref_subkey);
			} else {
				str=_TRegConfig::GetBaseRegistryKey();
			}
		}
		else {
			if (ref_subkey.IsEmpty()==false) {
				str=ref_subkey;
			} else {
				ASSERT(FALSE);                
				return -1;
			}   
		}


		long lRetVal=m_cRegBaseKey.Open(_TRegConfig::GetBaseKey(),str,KEY_READ);
        if (lRetVal!=ERROR_SUCCESS)	{
            ASSERT(FALSE);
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
    LONG InitRegistryKey(const CString& ref_subkey,const CString& sub_key_name)
    {
        m_strKeyName=ref_subkey;

        CString strKey(sub_key_name);                                   
        if (!ref_subkey.IsEmpty()) {                                  
            strKey.Format(_T("%s\\%s"),ref_subkey,sub_key_name);      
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
    bool SetRegistryEntry(const CString& rstrKeyName, bool bEncripted=false)
    {

        DWORD dwType;
        DWORD dwRetVal=RegQueryValueEx(m_cRegBaseKey.m_hKey,rstrKeyName,NULL,&dwType,NULL,NULL);

        if (dwRetVal!=ERROR_SUCCESS) {
			_ASSERTE(FALSE);
			return false;
        }


        switch(dwType) {
        case REG_BINARY:
            {
                vectorBYTE vecByte;
                ReadRegValue(rstrKeyName,vecByte);

                if (bEncripted==true) {

                    DecryptData(vecByte);
                }

                CAutoLockCriticalSection cSync(&m_csSyncObj);
                mapRegInfovecBYTE::iterator it=m_mapRegInfovecBYTE.find(rstrKeyName);
                if (it!=m_mapRegInfovecBYTE.end()) {
                    (*it).second=vecByte;
                    return true;
                } else {
                    mapRegInfovecBYTE::_Pairib ibRetVal=m_mapRegInfovecBYTE.insert(mapRegInfovecBYTE::value_type(rstrKeyName,vecByte));
                    return ibRetVal.second;
                }                
                
                break;
            }

        case REG_DWORD: //case REG_DWORD_LITTLE_ENDIAN:
            {
                ASSERT(!bEncripted);

                DWORD dwVal;
                ReadRegValue(rstrKeyName,dwVal);

                CAutoLockCriticalSection cSync(&m_csSyncObj);
                mapRegInfoDWORD::iterator it=m_mapRegInfoDWORD.find(rstrKeyName);
                if (it!=m_mapRegInfoDWORD.end()) {
                    (*it).second=dwVal;
                    return true;
                } else {
                    mapRegInfoDWORD::_Pairib ibRetVal=m_mapRegInfoDWORD.insert(mapRegInfoDWORD::value_type(rstrKeyName,dwVal));                    
                    return ibRetVal.second;
                }   

                break;
            }

        case REG_SZ:
            {	
                CString strVal;
                ReadRegValue(rstrKeyName,strVal);

                if (bEncripted==true) {

                    DecryptData(strVal);
                }
                
                CAutoLockCriticalSection cSync(&m_csSyncObj);
                mapRegInfoCString::iterator it=m_mapRegInfoCString.find(rstrKeyName);
                if (it!=m_mapRegInfoCString.end()) {
                    (*it).second=strVal;
                    return true;
                } else {
                    mapRegInfoCString::_Pairib ibRetVal=m_mapRegInfoCString.insert(mapRegInfoCString::value_type(rstrKeyName,strVal));
                    
                    return ibRetVal.second;
                }   

                break;
            }
        default:
            ASSERT(FALSE);
            return false;
                }

        return false;
    }


    //////////////////////////////////////////////////////////////////////////
    //
    // NotifyRegistration Method
    //
    // :: Reload all values when receives a notification that registry changed.  
    //
    //////////////////////////////////////////////////////////////////////////

};

};//END NAMESPACE


//////////////////////////////////////////////////////////////////////////
//
// MACRO DEFINITONS HELPERS
//
//
//////////////////////////////////////////////////////////////////////////


#define BEGIN_REG_MAP_KEYS(sub_key_name)        bool Initialize(const CString& rstr_sub_key=CString(_T("")), bool bClearValues=true) {  \
                                                FrameworkUtils::Synchronization::CAutoLockCriticalSection cSync(&m_csSyncObj);	                \
                                                if ( bClearValues==true) ClearValues();		                                            \
                                                if ( InitRegistryKey(rstr_sub_key,CString(sub_key_name))!=0 ) return false;	

#define REG_VALUE(key_name)						SetRegistryEntry(key_name);

#define ENCRYPTED_REG_VALUE(key_name)			SetRegistryEntry(key_name,true);

#define END_REG_MAP_KEYS						return true;}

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