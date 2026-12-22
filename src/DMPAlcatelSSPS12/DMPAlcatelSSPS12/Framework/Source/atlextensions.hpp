//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : ATL Extensions
//
// CREATED ON  : 03/09/2007 11:49:00
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    TException.h
*/
#include <atlcrypt.h>
#include <atlenc.h>
#include <atlstr.h>
#include <vector>

#include "TException.h"

//TraceLog Message Definition
#include "atlextensions.hpp.tmh" 

namespace ATLExtensions
{
 
    using namespace ATL;
    using namespace FrameworkUtils::Exceptions;

    extern const __declspec(selectany) char szPassword[]={"28u|\"ih3(]Rdsj?n93$%\"#rf0E$#=Gw#=FQ»»W353?|!«edfr%==\""};	// PASS_0
    extern const __declspec(selectany) char szPasswordA[]={"!\"#$%%&sd{]fsd%€%&7%E$%$FR«WE?g6575'6/&%/56#W43"};			// PASS_A
    extern const __declspec(selectany) char szPasswordB[]={"!}=9}]€§[£U(YUHikjerwlk3£]§€i((7«w3«»«o9u8UTYr5rR%"};			// PASS_B


    extern  __declspec(selectany) BYTE btToBeCryptIV[]          = { 162, 239, 121, 27, 111, 214, 206, 34 };
    extern const __declspec(selectany) TCHAR btToBePassword[]   = { _T("8mc5vHU2yLnbiQPzWkWvFG/yGsQp9Vc5")};				// PASS_TOBE



//////////////////////////////////////////////////////////////////////////
//
// CHeapPtrEx class	- Extension to the ATL::CHeapPtrEx adding the GetSize
//					  method.
//	
//		T		- Encoder class (TEncodeHex, TEncodeBase64, ...)
//		Algid	- Hash algorithm (CALG_MD5, ...)
//
//////////////////////////////////////////////////////////////////////////
template <typename T, 
          class Allocator = CCRTAllocator
>
class CHeapPtrEx :
	public CHeapPtr<T, Allocator>
{
private:
	typedef CHeapPtr<T, Allocator> BaseClass;
public:
	CHeapPtrEx() throw():
	  m_nElements(0)
	  {
	  }
	
	bool Allocate(size_t nElements = 1) throw()
    {
	    if (BaseClass::Allocate(nElements*sizeof(T))==true) {
		    m_nElements=nElements;
		    return true;
	    }

	    return false;
    }

	bool Reallocate(size_t nElements) throw()
    {

		if (nElements==0) {
			BaseClass::Free();
		} else {		  
			if (BaseClass::ReallocateBytes(nElements*sizeof(T) )==false)  {
				m_nElements=0;
				BaseClass::Free();
				return false;
			}
		}

		m_nElements=nElements;
		return true;
    }
	inline size_t GetSize(void) const
	{
		return m_nElements;
	}

private:
	size_t m_nElements;

};

//////////////////////////////////////////////////////////////////////////
//
// THash class	- Providing more friendly hashing methods, automatically 
//				  encoding the result using the T class
//
//		T		- Encoder class (TEncodeHex, TEncodeBase64, ...)
//		Algid	- Hash algorithm (CALG_MD5, ...)
//
//////////////////////////////////////////////////////////////////////////

template < class T, ALG_ID Algid>
class THash
{
private:
	CCryptProv m_prov;

public:
	typedef TCOMException THashException;

public:
	THash()
	{
        HRESULT hr = m_prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT);

        if (FAILED(hr)) hr = m_prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT|CRYPT_MACHINE_KEYSET);

        if (FAILED(hr)) hr = m_prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT|CRYPT_NEWKEYSET);

		if (FAILED(hr)) {
			throw THashException(_T("Error initializing THash CCryptProv"),hr);
		}
	}
	~THash()
	{
	}

	bool Hash(const CString& strPlain,CString& strHashed)
	{
		CHeapPtrEx<BYTE> OutBuffer;

		if (Hash(strPlain,OutBuffer)==false) {
			return false;
		}

		CHeapPtrEx<BYTE> OutEncodedBuffer;

		T cEncoder;

		int nOutEncBufferSize=cEncoder.Encoder(OutBuffer,OutEncodedBuffer);

		if (nOutEncBufferSize==0) {
			return false;
		}

		strHashed=CString((char*)((BYTE*)OutEncodedBuffer),nOutEncBufferSize);

		return true;

	}

	bool Hash(BSTR strPlain,BSTR* strHashed)
	{
		VARIANT var;
		V_VT(&var) = VT_BSTR;
		V_BSTR(&var) = strPlain;

		CString strLocalHash;
		if (Hash(CString(var),strLocalHash)==false) {
			return false;
		}


		*strHashed=strLocalHash.AllocSysString();

		return true;
	}

	bool Hash(const CString& strPlain,CHeapPtrEx<BYTE>& OutBuffer)
	{

		HRESULT hr ;


		CCryptKeyedHash hash;
		hr=hash.Initialize(m_prov, Algid, CCryptKey::EmptyKey, 0);

		if(hr != S_OK) 
			return false;


		// add data to hash
		hr = hash.AddString(strPlain);
		if(hr != S_OK) 
			return false;

		DWORD dwSize;
		hash.GetSize(&dwSize);

		//get the hashed value
		OutBuffer.Allocate(dwSize);

		hr = hash.GetValue(OutBuffer, &dwSize);
		if(hr != S_OK)
			return false;

		hash.Destroy();

		return true;
	}

    bool Hash(const std::vector<BYTE>& vecBytePlain,std::vector<BYTE>& vecOutBuffer)
    {

        HRESULT hr ;


        CCryptKeyedHash hash;
        hr=hash.Initialize(m_prov, Algid, CCryptKey::EmptyKey, 0);

        if(hr != S_OK) 
            return false;


        // add data to hash
        hr = hash.AddData(&vecBytePlain[0],(DWORD)vecBytePlain.size());        
        if(hr != S_OK) 
            return false;

        DWORD dwSize;
        hash.GetSize(&dwSize);

        //get the hashed value
        std::vector<BYTE> vecTmp(dwSize,0);
        
        hr = hash.GetValue(&vecTmp[0], &dwSize);
        if(hr != S_OK)
            return false;

        hash.Destroy();

        vecOutBuffer=vecTmp;

        return true;
    }


};




//////////////////////////////////////////////////////////////////////////
//
// TEncodeHex class - Handles encoding into/from Hex
//
//////////////////////////////////////////////////////////////////////////
class TEncodeHex
{
public:
	TEncodeHex() throw()
	{
	}

	~TEncodeHex() throw()
	{
	}

	//
	// Returns 0 in case of error the size of the OutBuffer in case of success
	//
	int Encoder(const CHeapPtrEx<BYTE>& InBuffer,CHeapPtrEx<BYTE>& OutBuffer)
	{
		int nSizeOfEncoded=AtlHexEncodeGetRequiredLength((int)InBuffer.GetSize());

		OutBuffer.Allocate(nSizeOfEncoded);

		if (AtlHexEncode(InBuffer,(int)InBuffer.GetSize(),(LPSTR)((BYTE*)OutBuffer),&nSizeOfEncoded)==FALSE) {
			return 0;
		}

		return nSizeOfEncoded;
	}

	//
	// Returns 0 in case of error the size of the OutBuffer in case of success
	//
	int Decoder(const CHeapPtrEx<BYTE>& InBuffer,CHeapPtrEx<BYTE>& OutBuffer)
	{
		int nSizeOfPlain=AtlHexDecodeGetRequiredLength((int)InBuffer.GetSize());

		OutBuffer.Allocate(nSizeOfPlain);

		if (AtlHexDecode((LPSTR)((BYTE*)InBuffer),(int)InBuffer.GetSize(),OutBuffer,&nSizeOfPlain)==FALSE) {
			return 0;
		}

		return nSizeOfPlain;

	}



};

//////////////////////////////////////////////////////////////////////////
//
// TEncodeBase64 class - Handles encoding into/from Base64
//
//////////////////////////////////////////////////////////////////////////


class TEncodeBase64
{
public:
    TEncodeBase64() throw()
    {
    }

    ~TEncodeBase64() throw()
    {
    }

    //
    // Returns 0 in case of error the size of the OutBuffer in case of success
    //
    int Encoder(const CHeapPtrEx<BYTE>& InBuffer,CHeapPtrEx<BYTE>& OutBuffer)
    {
        if (InBuffer.GetSize()>INT_MAX) {
            RUNTIME_ASSERT(FALSE);
            return 0;
        }
        int nSizeOfEncoded=Base64EncodeGetRequiredLength((int)InBuffer.GetSize(),ATL_BASE64_FLAG_NOCRLF);

        OutBuffer.Allocate(nSizeOfEncoded);

        if (Base64Encode(InBuffer,(int)InBuffer.GetSize(),(LPSTR)((BYTE*)OutBuffer),&nSizeOfEncoded,ATL_BASE64_FLAG_NOCRLF)==FALSE) {
            return 0;
        }

        return nSizeOfEncoded;
    }

    //
    // Returns 0 in case of error the size of the OutBuffer in case of success
    //
    int Encoder(const char* InBuffer,CHeapPtrEx<BYTE>& OutBuffer)
    {
        size_t nSize=strlen(InBuffer);

        if (nSize>INT_MAX) {
            RUNTIME_ASSERT(FALSE);
            return 0;
        }
        
        int nSizeOfEncoded=Base64EncodeGetRequiredLength((int)nSize,ATL_BASE64_FLAG_NOCRLF);

        OutBuffer.Allocate(nSizeOfEncoded);

        if (Base64Encode((BYTE*)InBuffer,(int)nSize,(LPSTR)((BYTE*)OutBuffer),&nSizeOfEncoded,ATL_BASE64_FLAG_NOCRLF)==FALSE) {
            return 0;
        }

        return nSizeOfEncoded;
    }

    //
    // Returns 0 in case of error the size of the OutBuffer in case of success
    //
    // Note:
    //   - The size of the returned buffer can be bigger than the size of the decoded data
    //
    int Decoder(const CHeapPtrEx<BYTE>& InBuffer,CHeapPtrEx<BYTE>& OutBuffer)
    {

        if (InBuffer.GetSize()>INT_MAX) {
            RUNTIME_ASSERT(FALSE);
            return 0;
        }

        int nSizeOfPlain=Base64DecodeGetRequiredLength((int)InBuffer.GetSize());

        OutBuffer.Allocate(nSizeOfPlain);

        if (Base64Decode((LPSTR)((BYTE*)InBuffer),(int)InBuffer.GetSize(),OutBuffer,&nSizeOfPlain)==FALSE) {
            return 0;
        }

        OutBuffer.Reallocate(nSizeOfPlain);

        return nSizeOfPlain;

    }

    //
    // Returns 0 in case of error the size of the OutBuffer in case of success
    //
    // Note:
    //   - The size of the returned buffer can be bigger than the size of the decoded data
    //
    int Decoder(const char* InBuffer ,CHeapPtrEx<BYTE>& OutBuffer)
    {
        size_t nSize=strlen(InBuffer);

        if (nSize>INT_MAX) {
            RUNTIME_ASSERT(FALSE);
            return 0;
        }

        int nSizeOfPlain=Base64DecodeGetRequiredLength((int)nSize );

        OutBuffer.Allocate(nSizeOfPlain);

        if (Base64Decode((LPSTR)InBuffer,(int)nSize,OutBuffer,&nSizeOfPlain)==FALSE) {
            return 0;
        }

        OutBuffer.Reallocate(nSizeOfPlain);

        return nSizeOfPlain;

    }

private:
    // 
    // Copiado do atlenc.h devido a alteracao que existe do VC 7.1 para o VC 8.0 
    // que faz com que codificacões deixem de funcionar
    //
    //=======================================================================
    // Base64Encode/Base64Decode
    // compliant with RFC 2045
    //=======================================================================
    //
    //#define ATL_BASE64_FLAG_NONE	0
    //#define ATL_BASE64_FLAG_NOPAD	1
    //#define ATL_BASE64_FLAG_NOCRLF  2

    inline int Base64EncodeGetRequiredLength(int nSrcLen, DWORD dwFlags=ATL_BASE64_FLAG_NONE)
    {
        __int64 nSrcLen4=static_cast<__int64>(nSrcLen)*4;
        //ATLENSURE(nSrcLen4 <= INT_MAX);

        int nRet = static_cast<int>(nSrcLen4/3);

        if ((dwFlags & ATL_BASE64_FLAG_NOPAD) == 0)
            nRet += nSrcLen % 3;

        int nCRLFs = nRet / 76 + 1;
        int nOnLastLine = nRet % 76;

        if (nOnLastLine)
        {
            if (nOnLastLine % 4)
                nRet += 4-(nOnLastLine % 4);
        }

        nCRLFs *= 2;

        if ((dwFlags & ATL_BASE64_FLAG_NOCRLF) == 0)
            nRet += nCRLFs;

        return nRet;
    }

    inline int Base64DecodeGetRequiredLength(int nSrcLen) throw()
    {
        return nSrcLen;
    }

    inline BOOL Base64Encode(
        const BYTE *pbSrcData,
        int nSrcLen,
        LPSTR szDest,
        int *pnDestLen,
        DWORD dwFlags = ATL_BASE64_FLAG_NONE) throw()
    {
        static const char s_chBase64EncodingTable[64] = {
            'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q',
            'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g',	'h',
            'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y',
            'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/' };

            if (!pbSrcData || !szDest || !pnDestLen)
            {
                return FALSE;
            }

            if(*pnDestLen < Base64EncodeGetRequiredLength(nSrcLen, dwFlags))
            {
                RUNTIME_ASSERT(FALSE);
                return FALSE;
            }

            int nWritten( 0 );
            int nLen1( (nSrcLen/3)*4 );
            int nLen2( nLen1/76 );
            int nLen3( 19 );

            for (int i=0; i<=nLen2; i++)
            {
                if (i==nLen2)
                    nLen3 = (nLen1%76)/4;

                for (int j=0; j<nLen3; j++)
                {
                    DWORD dwCurr(0);
                    for (int n=0; n<3; n++)
                    {
                        dwCurr |= *pbSrcData++;
                        dwCurr <<= 8;
                    }
                    for (int k=0; k<4; k++)
                    {
                        BYTE b = (BYTE)(dwCurr>>26);
                        *szDest++ = s_chBase64EncodingTable[b];
                        dwCurr <<= 6;
                    }
                }
                nWritten+= nLen3*4;

                if ((dwFlags & ATL_BASE64_FLAG_NOCRLF)==0)
                {
                    *szDest++ = '\r';
                    *szDest++ = '\n';
                    nWritten+= 2;
                }
            }

            if (nWritten && (dwFlags & ATL_BASE64_FLAG_NOCRLF)==0)
            {
                szDest-= 2;
                nWritten -= 2;
            }

            nLen2 = (nSrcLen%3) ? (nSrcLen%3 + 1) : 0;
            if (nLen2)
            {
                DWORD dwCurr(0);
                for (int n=0; n<3; n++)
                {
                    if (n<(nSrcLen%3))
                        dwCurr |= *pbSrcData++;
                    dwCurr <<= 8;
                }
                for (int k=0; k<nLen2; k++)
                {
                    BYTE b = (BYTE)(dwCurr>>26);
                    *szDest++ = s_chBase64EncodingTable[b];
                    dwCurr <<= 6;
                }
                nWritten+= nLen2;
                if ((dwFlags & ATL_BASE64_FLAG_NOPAD)==0)
                {
                    nLen3 = nLen2 ? 4-nLen2 : 0;
                    for (int j=0; j<nLen3; j++)
                    {
                        *szDest++ = '=';
                    }
                    nWritten+= nLen3;
                }
            }

            *pnDestLen = nWritten;
            return TRUE;
    }

    inline int DecodeBase64Char(unsigned int ch) throw()
    {
        // returns -1 if the character is invalid
        // or should be skipped
        // otherwise, returns the 6-bit code for the character
        // from the encoding table
        if (ch >= 'A' && ch <= 'Z')
            return ch - 'A' + 0;	// 0 range starts at 'A'
        if (ch >= 'a' && ch <= 'z')
            return ch - 'a' + 26;	// 26 range starts at 'a'
        if (ch >= '0' && ch <= '9')
            return ch - '0' + 52;	// 52 range starts at '0'
        if (ch == '+')
            return 62;
        if (ch == '/')
            return 63;
        return -1;
    }

    inline BOOL Base64Decode(LPCSTR szSrc, int nSrcLen, BYTE *pbDest, int *pnDestLen) throw()
    {
        // walk the source buffer
        // each four character sequence is converted to 3 bytes
        // CRLFs and =, and any characters not in the encoding table
        // are skiped

        if (szSrc == NULL || pnDestLen == NULL)
        {
            RUNTIME_ASSERT(FALSE);
            return FALSE;
        }

        LPCSTR szSrcEnd = szSrc + nSrcLen;
        int nWritten = 0;

        BOOL bOverflow = (pbDest == NULL) ? TRUE : FALSE;

        while (szSrc < szSrcEnd /*&&(*szSrc) != 0*/)
        {
            DWORD dwCurr = 0;
            int i;
            int nBits = 0;
            for (i=0; i<4; i++)
            {
                if (szSrc >= szSrcEnd)
                    break;
                int nCh = DecodeBase64Char(*szSrc);
                szSrc++;
                if (nCh == -1)
                {
                    // skip this char
                    i--;
                    continue;
                }
                dwCurr <<= 6;
                dwCurr |= nCh;
                nBits += 6;
            }

            if(!bOverflow && nWritten + (nBits/8) > (*pnDestLen))
                bOverflow = TRUE;

            // dwCurr has the 3 bytes to write to the output buffer
            // left to right
            dwCurr <<= 24-nBits;
            for (i=0; i<nBits/8; i++)
            {
                if(!bOverflow)
                {
                    *pbDest = (BYTE) ((dwCurr & 0x00ff0000) >> 16);
                    pbDest++;
                }
                dwCurr <<= 8;
                nWritten++;
            }

        }

        *pnDestLen = nWritten;

        if(bOverflow)
        {
            if(pbDest != NULL)
            {
                RUNTIME_ASSERT(FALSE);
            }

            return FALSE;
        }

        return TRUE;
    }


};



//////////////////////////////////////////////////////////////////////////
//
// TEncoder Interface
//
//////////////////////////////////////////////////////////////////////////
class IEncoderDecoder
{
public:

    virtual bool Encode(const CHeapPtrEx<BYTE>& ,CHeapPtrEx<BYTE>& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;

    }
    virtual bool Decode(const CHeapPtrEx<BYTE>& ,CHeapPtrEx<BYTE>& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

	virtual bool Encode(const CHeapPtrEx<BYTE>& ,CString& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

    virtual bool Decode(const CHeapPtrEx<BYTE>& ,CString& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

    virtual bool Encode(const CString& ,CString& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

    virtual bool Decode(const CString& ,CString& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

    virtual bool Encode(const BSTR ,BSTR* )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }
    
    virtual bool Decode(const BSTR ,BSTR* )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }


};

//////////////////////////////////////////////////////////////////////////
//
// TEncoder class - Shym over the encoder classes providing more friendly
//					encoding/decoding methods 
//
//		T		- Encoder class (TEncodeHex, TEncodeBase64, ...)
//
//////////////////////////////////////////////////////////////////////////
template <class T>
class TEncoder: 
    public IEncoderDecoder,
    public T
{
public:

	TEncoder() throw ()
	{

	}

	~TEncoder() throw ()
	{
	}



	bool Encode(const CHeapPtrEx<BYTE>& InBuffer,CString& rstr_encoded)
	{

		CHeapPtrEx<BYTE> OutBuffer;

		int nOutSize=T::Encoder(InBuffer,OutBuffer);
		if (nOutSize==0) {
			return false;
		}

		CStringA strBuff((char*)((BYTE*)OutBuffer),nOutSize);

		rstr_encoded=strBuff;

		return true;
	}

	bool Decode(const CHeapPtrEx<BYTE>& InBuffer,CString& rstr_plain)
	{


		CHeapPtrEx<BYTE> OutBuffer;

		int nOutSize=T::Decoder(InBuffer,OutBuffer);
		if (nOutSize==0) {
			return false;
		}

		CStringA strBuff((char*)((BYTE*)OutBuffer),nOutSize);

		rstr_plain=strBuff;

		return true;
	}

    bool Encode(const CHeapPtrEx<BYTE>& InBuffer,CHeapPtrEx<BYTE>& rc_out_buffer)
    {


        int nOutSize=T::Encoder(InBuffer,rc_out_buffer);
        if (nOutSize==0) {
            return false;
        }

        return true;
    }

    bool Decode(const CHeapPtrEx<BYTE>& InBuffer,CHeapPtrEx<BYTE>& rc_out_buffer)
    {


        int nOutSize=T::Decoder(InBuffer,rc_out_buffer);
        if (nOutSize==0) {
            return false;
        }

        return true;
    }

	bool Encode(const CString& rstr_plain,CString& rstr_encoded)
	{
        CString& rstrPlain=const_cast< CString& >( rstr_plain);

		DWORD dwSize=rstrPlain.GetLength()* sizeof(TCHAR);

		CHeapPtrEx<BYTE> InBuffer;
		InBuffer.Allocate(dwSize);

        CopyMemory (InBuffer,rstrPlain.GetString(),dwSize);

		CHeapPtrEx<BYTE> OutBuffer;

		int nOutSize=T::Encoder(InBuffer,OutBuffer);
		if (nOutSize==0) {
			return false;
		}

		CStringA strBuff((char*)((BYTE*)OutBuffer),nOutSize);

		rstr_encoded=strBuff;

		return true;
	}

	bool Decode(const CString& rstr_encoded,CString& rstr_plain)
	{
        CString& rstrEncoded=const_cast< CString& >( rstr_encoded);

		DWORD dwSize=rstrEncoded.GetLength()* sizeof(TCHAR);

		CHeapPtrEx<BYTE> InBuffer;
		InBuffer.Allocate(dwSize);

		CopyMemory (InBuffer,rstrEncoded.GetString(),dwSize);

		CHeapPtrEx<BYTE> OutBuffer;

		int nOutSize=T::Decoder(InBuffer,OutBuffer);
		if (nOutSize==0) {
			return false;
		}

		CStringA strBuff((char*)((BYTE*)OutBuffer),nOutSize);

		rstr_plain=strBuff;

		return true;
	}

    bool Decode(const CString& rstr_encoded,CHeapPtrEx<BYTE>& rc_out_buffer)
    {
        CString& rstrEncoded=const_cast< CString& >( rstr_encoded);

        DWORD dwSize=rstrEncoded.GetLength()* sizeof(TCHAR);

        CHeapPtrEx<BYTE> InBuffer;
        InBuffer.Allocate(dwSize);

        CopyMemory (InBuffer,rstrEncoded.GetString(),dwSize);

        int nOutSize=T::Decoder(InBuffer,rc_out_buffer);
        if (nOutSize==0) {
            
            return false;
        }

        return true;
    }

	bool Encode(const BSTR bstr_plain,BSTR* pstr_encoded)
	{
		CString strOut;
		if (Encode(CString(bstr_plain),strOut)==false) {
			return false;
		}

		*pstr_encoded=strOut.AllocSysString();
		
		return true;
	}
	bool Decode(const BSTR bstr_encoded,BSTR* pbstr_plain)
	{

		CString strOut;
		if (Decode(CString(bstr_encoded),strOut)==false) {
			return false;
		}

		*pbstr_plain=strOut.AllocSysString();
		return true;
	}


};


//////////////////////////////////////////////////////////////////////////
//
// CCryptImportRawKey class	- Add suport for importing a key from a text string
//	
//
//////////////////////////////////////////////////////////////////////////
#define RAW_IMPORT_3DES_KEY_SIZE        24

class CCryptImportRawKey: public CCryptKey
{
private:
    HCRYPTKEY m_hPrivateKey;

public:
    CCryptImportRawKey(): m_hPrivateKey(NULL)
    {

    }

    ~CCryptImportRawKey()
    {
        if (m_hPrivateKey) CryptDestroyKey(m_hPrivateKey);
    }
    HRESULT Initialize(
        CCryptProv &Prov,
        BYTE * pbData,
        DWORD dwDataLen,
        ALG_ID algid = CALG_RC4,
        DWORD dwFlags = AT_KEYEXCHANGE) throw()
    {

        if (CreatePrivateExponentOneKey(Prov,dwFlags,&m_hPrivateKey)==FALSE) {
            return E_FAIL;
        }

        if (dwDataLen!=RAW_IMPORT_3DES_KEY_SIZE) RUNTIME_ASSERT(FALSE);

        // Import this key and get an HCRYPTKEY handle
        if (!ImportPlainSessionBlob(Prov.GetHandle(), m_hPrivateKey, algid, pbData, dwDataLen, &m_hKey))
        {
            return AtlHresultFromLastError();
        }

        return S_OK;
    }


    HRESULT Initialize(
        CCryptProv &Prov,
        const CString& strData,
        ALG_ID algid = CALG_RC4,
        DWORD dwFlags = AT_KEYEXCHANGE) throw()
    {
        TEncodeBase64 cEncoder;
        CHeapPtrEx<BYTE> pBuffer;

        CStringA strANSIData(strData);
        int nSizeEncoded=cEncoder.Decoder(strANSIData.GetString(),pBuffer);

        return Initialize(Prov,pBuffer,nSizeEncoded,algid,dwFlags);
    }


    HRESULT Initialize(
        CCryptProv &Prov,
        char* pbData,
        ALG_ID algid = CALG_RC4,
        DWORD dwFlags = AT_KEYEXCHANGE) throw()
    {

        TEncodeBase64 cEncoder;
        CHeapPtrEx<BYTE> pBuffer;

        int nSizeEncoded=cEncoder.Decoder(pbData,pBuffer);

        return Initialize(Prov,pBuffer,nSizeEncoded,algid,dwFlags);
    }


    BOOL ExportPlainSessionBlob(LPBYTE *pbKeyMaterial, DWORD *dwKeyMaterial )
    {
        BOOL fReturn = FALSE;
        BOOL fResult;
        DWORD dwSize, n;
        LPBYTE pbSessionBlob = NULL;
        DWORD dwSessionBlob;
        LPBYTE pbPtr;

        __try
        {
            *pbKeyMaterial  = NULL;
            *dwKeyMaterial  = 0;

            fResult = CryptExportKey(m_hKey, m_hPrivateKey, SIMPLEBLOB,
                0, NULL, &dwSessionBlob );
            if (!fResult) __leave;

            pbSessionBlob  = (LPBYTE)LocalAlloc(LPTR, dwSessionBlob );
            if (!pbSessionBlob) __leave;

            fResult = CryptExportKey(m_hKey, m_hPrivateKey, SIMPLEBLOB,
                0, pbSessionBlob , &dwSessionBlob );
            if (!fResult) __leave;

            // Get session key size in bits
            dwSize = sizeof(DWORD);
            fResult = CryptGetKeyParam(m_hKey, KP_KEYLEN, (LPBYTE)dwKeyMaterial, &dwSize, 0);
            if (!fResult) __leave;

            // Get the number of bytes and allocate buffer
            *dwKeyMaterial /= 8;
            *pbKeyMaterial = (LPBYTE)LocalAlloc(LPTR, *dwKeyMaterial);
            if (!*pbKeyMaterial) __leave;

            // Skip the header
            pbPtr = pbSessionBlob;
            pbPtr += sizeof(BLOBHEADER);
            pbPtr += sizeof(ALG_ID);

            // We are at the beginning of the key
            // but we need to start at the end since
            // it's reversed
            pbPtr += (*dwKeyMaterial - 1);

            // Copy the raw key into our return buffer
            for (n = 0; n < *dwKeyMaterial; n++)
            {
                (*pbKeyMaterial)[n] = *pbPtr;
                pbPtr--;
            }

            fReturn = TRUE;
        }
        __finally
        {
            if (pbSessionBlob) LocalFree(pbSessionBlob);

            if ((!fReturn) && (*pbKeyMaterial ))
            {
                LocalFree(*pbKeyMaterial );
                *pbKeyMaterial  = NULL;
                *dwKeyMaterial  = 0;
            }
        }

        return fReturn;
    }


protected:
    BOOL CreatePrivateExponentOneKey(
        CCryptProv &cProv,
        //LPTSTR szProvider,
        //DWORD dwProvType,
        //LPTSTR szContainer,
        DWORD dwKeySpec,
        HCRYPTKEY *hPrivateKey)
    {
        BOOL fReturn = FALSE;
        BOOL fResult;
        int n;
        LPBYTE keyblob = NULL;
        DWORD dwkeyblob;
        DWORD dwBitLen;
        BYTE *ptr;

        __try
        {
            //*hProv = 0;
            *hPrivateKey = 0;

            if ((dwKeySpec != AT_KEYEXCHANGE) && (dwKeySpec != AT_SIGNATURE))  __leave;

            // Generate the private key           
            fResult = CryptGenKey(cProv.GetHandle(), dwKeySpec, CRYPT_EXPORTABLE, hPrivateKey);
            if (!fResult) __leave;

            // Export the private key, we'll convert it to a private
            // exponent of one key
            fResult = CryptExportKey(*hPrivateKey, 0, PRIVATEKEYBLOB, 0, NULL, &dwkeyblob);
            if (!fResult) __leave;

            keyblob = (LPBYTE)LocalAlloc(LPTR, dwkeyblob);
            if (!keyblob) __leave;

            fResult = CryptExportKey(*hPrivateKey, 0, PRIVATEKEYBLOB, 0, keyblob, &dwkeyblob);
            if (!fResult) __leave;


            CryptDestroyKey(*hPrivateKey);
            *hPrivateKey = 0;

            // Get the bit length of the key
            memcpy(&dwBitLen, &keyblob[12], 4);

            // Modify the Exponent in Key BLOB format
            // Key BLOB format is documented in SDK

            // Convert pubexp in rsapubkey to 1
            ptr = &keyblob[16];
            for (n = 0; n < 4; n++)
            {
                if (n == 0) ptr[n] = 1;
                else ptr[n] = 0;
            }

            // Skip pubexp
            ptr += 4;
            // Skip modulus, prime1, prime2
            ptr += (dwBitLen/8);
            ptr += (dwBitLen/16);
            ptr += (dwBitLen/16);

            // Convert exponent1 to 1
            for (n = 0; (unsigned)n < (dwBitLen/16); n++)
            {
                if (n == 0) ptr[n] = 1;
                else ptr[n] = 0;
            }

            // Skip exponent1
            ptr += (dwBitLen/16);

            // Convert exponent2 to 1
            for (n = 0; (unsigned)n < (dwBitLen/16); n++)
            {
                if (n == 0) ptr[n] = 1;
                else ptr[n] = 0;
            }

            // Skip exponent2, coefficient
            ptr += (dwBitLen/16);
            ptr += (dwBitLen/16);

            // Convert privateExponent to 1
            for (n = 0; (unsigned)n < (dwBitLen/8); n++)
            {
                if (n == 0) ptr[n] = 1;
                else ptr[n] = 0;
            }

            // Import the exponent-of-one private key.
            if (!CryptImportKey(cProv.GetHandle(), keyblob, dwkeyblob, 0, 0, hPrivateKey))
            {
                __leave;
            }

            fReturn = TRUE;
        }
        __finally
        {
            if (keyblob) LocalFree(keyblob);

            if (!fReturn)
            {
                if (*hPrivateKey) CryptDestroyKey(*hPrivateKey);
                //                if (*hProv) CryptReleaseContext(*hProv, 0);
            }
        }

        return fReturn;
    }

    BOOL GenerateSessionKeyWithAlgorithm(HCRYPTPROV hProv,
        ALG_ID Alg,
        HCRYPTKEY *hSessionKey)
    {
        BOOL fResult;

        *hSessionKey = 0;

        fResult = CryptGenKey(hProv, Alg, CRYPT_EXPORTABLE, hSessionKey);
        if (!fResult)
        {
            return FALSE;
        }

        return TRUE;
    }

    BOOL DeriveSessionKeyWithAlgorithm(HCRYPTPROV hProv,
        ALG_ID Alg,
        LPBYTE lpHashingData,
        DWORD dwHashingData,
        HCRYPTKEY *hSessionKey)
    {
        BOOL fResult;
        BOOL fReturn = FALSE;
        HCRYPTHASH hHash = 0;

        __try
        {
            *hSessionKey = 0;

            fResult = CryptCreateHash(hProv, CALG_SHA1, 0, 0, &hHash);
            if (!fResult) __leave;

            fResult = CryptHashData(hHash, lpHashingData, dwHashingData, 0);
            if (!fResult) __leave;

            fResult = CryptDeriveKey(hProv, Alg, hHash, CRYPT_EXPORTABLE, hSessionKey);
            if (!fResult) __leave;

            fReturn = TRUE;
        }
        __finally
        {
            if (hHash) CryptDestroyHash(hHash);
        }

        return fReturn;
    }


    BOOL ImportPlainSessionBlob(HCRYPTPROV hProv,
        HCRYPTKEY hPrivateKey,
        ALG_ID dwAlgId,
        LPBYTE pbKeyMaterial ,
        DWORD dwKeyMaterial ,
        HCRYPTKEY *hSessionKey)
    {
        BOOL fResult;
        BOOL fReturn = FALSE;
        BOOL fFound = FALSE;
        LPBYTE pbSessionBlob = NULL;
        DWORD dwSessionBlob, dwSize, n;
        DWORD dwPublicKeySize;
        DWORD dwProvSessionKeySize;
        ALG_ID dwPrivKeyAlg;
        LPBYTE pbPtr;
        DWORD dwFlags = CRYPT_FIRST;
        PROV_ENUMALGS_EX ProvEnum;
        HCRYPTKEY hTempKey = 0;

        __try
        {
            // Double check to see if this provider supports this algorithm
            // and key size
            do
            {
                dwSize = sizeof(ProvEnum);
                fResult = CryptGetProvParam(hProv, PP_ENUMALGS_EX, (LPBYTE)&ProvEnum,
                    &dwSize, dwFlags);
                if (!fResult) break;

                dwFlags = 0;

                if (ProvEnum.aiAlgid == dwAlgId) fFound = TRUE;

            } while (!fFound);

            if (!fFound) {
                // Provider does not support this algorithm or key size
                RUNTIME_ASSERT(FALSE);
                __leave;
            }

            // We have to get the key size(including padding)
            // from an HCRYPTKEY handle.  PP_ENUMALGS_EX contains
            // the key size without the padding so we can't use it.
            fResult = CryptGenKey(hProv, dwAlgId, 0, &hTempKey);
            if (!fResult) __leave;

            dwSize = sizeof(DWORD);
            fResult = CryptGetKeyParam(hTempKey, KP_KEYLEN, (LPBYTE)&dwProvSessionKeySize,
                &dwSize, 0);
            if (!fResult) __leave;
            CryptDestroyKey(hTempKey);
            hTempKey = 0;

            // Our key is too big, leave
            if ((dwKeyMaterial * 8) > dwProvSessionKeySize) __leave;

            // Get private key's algorithm
            dwSize = sizeof(ALG_ID);
            fResult = CryptGetKeyParam(hPrivateKey, KP_ALGID, (LPBYTE)&dwPrivKeyAlg, &dwSize, 0);
            if (!fResult) __leave;

            // Get private key's length in bits
            dwSize = sizeof(DWORD);
            fResult = CryptGetKeyParam(hPrivateKey, KP_KEYLEN, (LPBYTE)&dwPublicKeySize, &dwSize, 0);
            if (!fResult) __leave;

            // calculate Simple blob's length
            dwSessionBlob = (dwPublicKeySize/8) + sizeof(ALG_ID) + sizeof(BLOBHEADER);

            // allocate simple blob buffer
            pbSessionBlob = (LPBYTE)LocalAlloc(LPTR, dwSessionBlob);
            if (!pbSessionBlob) __leave;

            pbPtr = pbSessionBlob;

            // SIMPLEBLOB Format is documented in SDK
            // Copy header to buffer
            ((BLOBHEADER *)pbPtr)->bType = SIMPLEBLOB;
            ((BLOBHEADER *)pbPtr)->bVersion = 2;
            ((BLOBHEADER *)pbPtr)->reserved = 0;
            ((BLOBHEADER *)pbPtr)->aiKeyAlg = dwAlgId;
            pbPtr += sizeof(BLOBHEADER);

            // Copy private key algorithm to buffer
            *((DWORD *)pbPtr) = dwPrivKeyAlg;
            pbPtr += sizeof(ALG_ID);

            // Place the key material in reverse order
            for (n = 0; n < dwKeyMaterial; n++)
            {
                pbPtr[n] = pbKeyMaterial[dwKeyMaterial-n-1];
            }

            // 3 is for the first reserved byte after the key material + the 2 reserved bytes at the end.
            dwSize = dwSessionBlob - (sizeof(ALG_ID) + sizeof(BLOBHEADER) + dwKeyMaterial + 3);
            pbPtr += (dwKeyMaterial+1);

            // Generate random data for the rest of the buffer
            // (except that last two bytes)
            fResult = CryptGenRandom(hProv, dwSize, pbPtr);
            if (!fResult) __leave;

            for (n = 0; n < dwSize; n++)
            {
                if (pbPtr[n] == 0) pbPtr[n] = 1;
            }

            pbSessionBlob[dwSessionBlob - 2] = 2;

            fResult = CryptImportKey(hProv, pbSessionBlob , dwSessionBlob,
                hPrivateKey, CRYPT_EXPORTABLE, hSessionKey);
            if (!fResult) __leave;

            fReturn = TRUE;
        }
        __finally
        {
            if (hTempKey) CryptDestroyKey(hTempKey);
            if (pbSessionBlob) LocalFree(pbSessionBlob);
        }

        return fReturn;
    }



}; // class CCryptImportRawKey


//////////////////////////////////////////////////////////////////////////
//
// Encryption / Decryption interface
//
//////////////////////////////////////////////////////////////////////////

class ICryptDecrypt
{
public:
    virtual bool Encrypt(const CString& ,IN OUT CHeapPtrEx<BYTE>& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

	virtual bool Decrypt(const CString& ,IN OUT CHeapPtrEx<BYTE>& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

    virtual bool Encrypt(const CString& ,IN BYTE *,IN OUT CHeapPtrEx<BYTE>& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

    virtual bool Decrypt(const CString& ,IN BYTE* ,IN OUT CHeapPtrEx<BYTE>& )
    {
        RUNTIME_ASSERT(FALSE);
        return false;
    }
};

//////////////////////////////////////////////////////////////////////////
//
// TCrypt3DES class - Helper over the ATL::CCryptxxx classes providing more 
//					friendly way to encrypt/decrypt data using 3DES algorithm
//
//		T		- Encoder class (ATL::CCryptMD5Hash, ATL::CCryptSHA1Hash, ...)
//
//////////////////////////////////////////////////////////////////////////
template <class HASH>
class TCrypt3DES: public ICryptDecrypt
{
private:
	CCryptProv prov;
public:
	typedef TCOMException TCrypt3DESException;

public:
	TCrypt3DES()
	{

		//need MS_ENHANCED_PROV or MS_STRONG_PROV for TripleDES algo		
        HRESULT hr = prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT);

        if (FAILED(hr)) hr = prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT|CRYPT_MACHINE_KEYSET);

        if (FAILED(hr)) hr = prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT|CRYPT_NEWKEYSET);

		if (FAILED(hr)) {
			throw TCrypt3DESException(_T("Error initializing TCrypt3DES CCryptProv"),hr);
		}
	}


	bool Encrypt(const CString& strPassword,IN OUT CHeapPtrEx<BYTE>& Buffer)
	{
		CCryptDerivedKey derKey;

		//let's use md5 hash to hash the password for the file to be encrypted
		//normally you would use sha, this is only to show how you can easily use
		//md5 if needed
		HASH cHash;
		HRESULT hr = cHash.Initialize(prov);
		if (FAILED(hr))
		{
			return false;
		}
		//hash file password
		cHash.AddString(strPassword);

		//initialize the key to use TripleDES and md5 based hash of the password
		hr = derKey.Initialize(prov,cHash,CALG_3DES);

		//16 for AES, 8 for 3DES
		//BYTE iv[8];
		//generate cryptographically strong random bytes
		//hr = prov.GenRandom(8, iv);
		//set above bytes as IV
		//hr = derKey.SetIV(iv);
		//set mode to CBC
		hr = derKey.SetMode(CRYPT_MODE_CBC);
		//set padding
		hr = derKey.SetPadding(PKCS5_PADDING);

		DWORD dwOriginalBuffSize=(DWORD)Buffer.GetSize();
		DWORD dwBuffSize;

		while(true)
		{
			dwBuffSize=dwOriginalBuffSize;

			hr = derKey.Encrypt(TRUE, (BYTE*)Buffer,&dwBuffSize,(DWORD)Buffer.GetSize());

			if(hr == HRESULT_FROM_WIN32(ERROR_MORE_DATA)) //error, buffer size 
				// not enough
			{
				Buffer.Reallocate(dwBuffSize);

				continue;
			}

			if (FAILED(hr)) {
				return false;	
			}

			break;
		}

		//resize buffer back, in case it was changed
		if (dwBuffSize!=Buffer.GetSize()) {
			Buffer.Reallocate(dwBuffSize);
		}

		return true;
	}

	bool Decrypt(const CString& strPassword,IN OUT CHeapPtrEx<BYTE>& Buffer)
	{

		CCryptDerivedKey derKey;

		CCryptMD5Hash md5;
		HRESULT hr = md5.Initialize(prov);
		if (FAILED(hr)) {
			return false;
		}

		//file password
		md5.AddString(strPassword);
		//initialize the key to use TripleDES and md5 based hash of the password
		hr = derKey.Initialize(prov,md5,CALG_3DES);

		//set mode to CBC
		hr = derKey.SetMode(CRYPT_MODE_CBC);
		//set padding
		hr = derKey.SetPadding(PKCS5_PADDING);

		DWORD dwBuffSize=(DWORD)Buffer.GetSize();
		while(true)
		{
			hr = derKey.Decrypt(TRUE, (BYTE*)Buffer,&dwBuffSize );

			if (FAILED(hr)) {
				return false;	
			}

			break;
		}

		//resize buffer back, in case it was changed
		if (dwBuffSize!=Buffer.GetSize()) {
			Buffer.Reallocate(dwBuffSize);
		}

		return true;
	}
};






//////////////////////////////////////////////////////////////////////////
//
// TCrypt3DES Specialization class for CCryptImportRawKey class
//
//////////////////////////////////////////////////////////////////////////
template <>
class TCrypt3DES<CCryptImportRawKey>: public ICryptDecrypt
{
private:
    CCryptProv prov;
public:
    typedef TCOMException TCrypt3DESException;

public:
    TCrypt3DES()
    {

        //need MS_ENHANCED_PROV or MS_STRONG_PROV for TripleDES algo
        HRESULT hr = prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT);

        if (FAILED(hr)) hr = prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT|CRYPT_MACHINE_KEYSET);
        
        if (FAILED(hr)) hr = prov.Initialize(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV,CRYPT_VERIFYCONTEXT|CRYPT_NEWKEYSET);

        if (FAILED(hr)) throw TCrypt3DESException(_T("Error initializing TCrypt3DES CCryptProv"),hr);        
    }

    ~TCrypt3DES()
    {
        prov.Release();
        prov.DeleteKeySet(PROV_RSA_FULL, NULL, MS_ENHANCED_PROV);
    }


    bool Encrypt(const CString& strPassword,IN BYTE *IV,IN OUT CHeapPtrEx<BYTE>& Buffer)
    {
        CCryptImportRawKey derKey;


        HRESULT hr = derKey.Initialize(prov,strPassword,CALG_3DES);
        if (FAILED(hr))
        {
            return false;
        }


        if (IV!=NULL) {
            //set above bytes as IV
            hr = derKey.SetIV(IV);
        }               

        DWORD dwOriginalBuffSize=(DWORD)Buffer.GetSize();
        DWORD dwBuffSize;

        while(true)
        {
            dwBuffSize=dwOriginalBuffSize;

            hr = derKey.Encrypt(TRUE, (BYTE*)Buffer,&dwBuffSize,(DWORD)Buffer.GetSize());

            if(hr == HRESULT_FROM_WIN32(ERROR_MORE_DATA)) //error, buffer size 
                // not enough
            {
                Buffer.Reallocate(dwBuffSize);

                continue;
            }

            if (FAILED(hr)) {
                return false;	
            }

            break;
        }

        //resize buffer back, in case it was changed
        if (dwBuffSize!=Buffer.GetSize()) {
            Buffer.Reallocate(dwBuffSize);
        }

        return true;
    }

    bool Decrypt(const CString& strPassword,IN BYTE* IV,IN OUT CHeapPtrEx<BYTE>& Buffer)
    {

        CCryptImportRawKey derKey;


        HRESULT hr = derKey.Initialize(prov,strPassword,CALG_3DES);
        if (FAILED(hr))
        {
            return false;
        }


        if (IV!=NULL) {
            //set above bytes as IV
            hr = derKey.SetIV(IV);
        }               

        DWORD dwBuffSize=(DWORD)Buffer.GetSize();
        while(true)
        {
            hr = derKey.Decrypt(TRUE, (BYTE*)Buffer,&dwBuffSize );

            if (FAILED(hr)) {
                return false;	
            }

            break;
        }

        //resize buffer back, in case it was changed
        if (dwBuffSize!=Buffer.GetSize()) {
            Buffer.Reallocate(dwBuffSize);
        }

        return true;
    }

};


//////////////////////////////////////////////////////////////////////////
//
// Encryption Container Data Helper Class
//
//////////////////////////////////////////////////////////////////////////

template <TCHAR const* tch_password, BYTE *pbt_IV>
class TEncryptDecryptDataHelper
{
public:
    static const TCHAR* GetPassword() 
    {
        return tch_password;
    }

    static BYTE* GetIV() 
    {
        return pbt_IV;
    }
};

typedef TEncryptDecryptDataHelper<btToBePassword,btToBeCryptIV>        ToBeEncryptionData;



/*
 CString strToEncrypt;
 CHeapPtrEx<BYTE> InBuffer;
 InOutBuffer.Allocate(strToEncrypt.GetLength()*sizeof(TCHAR) );

 CopyMemory (InBuffer,strToEncrypt.GetString(), strToEncrypt.GetLength()*sizeof(TCHAR));

 TCrypt3DES<CCryptMD5Hash> c;
 c.Encrypt(szPassword,InOutBuffer);
 .....
 CString IrParaORegistry;
 TEncoder<TEncodeBase64> cXpto;
 cXpto.Encoder(InOutBuffer,IrParaORegistry);
-----------
 CString DORegistry;
 TEncoder<TEncodeBase64> cXpto;
 cXpto.Encoder(DORegistry,InOutBuffer);
 c.Decrypt(szPassword,InOutBuffer);
*/

} //END namespace ATLExtensions