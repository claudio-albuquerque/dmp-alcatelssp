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
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

/*! Direct Dependencies:
        ATLExtensions.hpp
*/
#include "atlextensions.hpp"


namespace FrameworkUtils { namespace Crypto { 


    //////////////////////////////////////////////////////////////////////////
    //
    // Encryption / Decryption methods (CString, vecBYTE)
    //
    //////////////////////////////////////////////////////////////////////////
    template <
        class _TEncryptData ,     //Static Encryption Data Definition (Password + IV)
        class _TEncrypt     ,     //Encryption Method
        class _TEncoder     >     //Encoding Method
    class TEncryptDecryptHelper
    {
    public:
        static bool DecryptData(IN OUT vecBYTE& vecSource)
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


        static bool DecryptData(IN OUT CString& strData)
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

        static bool DecryptData(IN OUT stringT& strData)
        {
            CString strTemp (strData.c_str());

            bool bRet = DecryptData(strTemp);

            strData = strTemp;

            return bRet;
        }

        static bool DecryptData(IN OUT vecCString& vecVals)
        {
            //for_each (vecVals.begin(), vecVals.end(), DecryptData);
            for (vecCString::iterator it = vecVals.begin(), itEnd = vecVals.end(); it != itEnd; ++it)
            {
                if (false == DecryptData(*it)) return false;
            }

            return true;
        }

        static bool DecryptData(IN OUT vecStringT& vecVals)
        {
            for (vecStringT::iterator it = vecVals.begin(), itEnd = vecVals.end(); it != itEnd; ++it)
            {
                if (false == DecryptData(*it)) return false;
            }

            return true;
        }

        static bool EncryptData(IN OUT stringT& strData)
        {
            CString strTemp(strData);

            bool bRet = EncryptData(strTemp);

            strData = strTemp;

            return bRet;

        }
        static bool EncryptData(IN OUT CString& strData)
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

        static bool EncryptData(IN OUT vecBYTE& vecSource)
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

        static bool EncryptData(IN OUT vecCString& vecVals)
        {
            //for_each (vecVals.begin(), vecVals.end(), DecryptData);
            for (vecCString::iterator it = vecVals.begin(), itEnd = vecVals.end(); it != itEnd; ++it)
            {
                if (false == EncryptData(*it)) return false;
            }

            return true;
        }

        static bool EncryptData(IN OUT vecStringT& vecVals)
        {
            //for_each (vecVals.begin(), vecVals.end(), DecryptData);
            for (vecStringT::iterator it = vecVals.begin(), itEnd = vecVals.end(); it != itEnd; ++it)
            {
                if (false == EncryptData(*it)) return false;
            }

            return true;
        }

    };

    using ATLExtensions::ToBeEncryptionData;
    using ATLExtensions::CCryptImportRawKey;
    using ATLExtensions::TEncoder;
    using ATLExtensions::TCrypt3DES;
    using ATLExtensions::TEncodeBase64;

    typedef TEncryptDecryptHelper<ToBeEncryptionData,TCrypt3DES<CCryptImportRawKey>,TEncoder<TEncodeBase64>>       ToBeCrypto;

}};