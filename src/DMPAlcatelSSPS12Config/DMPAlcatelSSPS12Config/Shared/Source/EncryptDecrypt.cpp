#include "StdAfx.h"
#include ".\encryptdecrypt.h"

CEncryptDecrypt::CEncryptDecrypt(void)
{
}

CEncryptDecrypt::~CEncryptDecrypt(void)
{
}

CString CEncryptDecrypt::EncryptPass(CString str_pass)
{
	if (str_pass.Compare(_T(""))==0)
	{
		return str_pass;
	}

	// Encriptar "FTPPass"
	CString strFinal=_T("");
	try
	{
		CStringA strToEncrypt(str_pass);

		CHeapPtrEx<BYTE> InBuffer;
		CHeapPtrEx<BYTE> OutBuffer;

		InBuffer.Allocate((strToEncrypt.GetLength()) );
		CopyMemory (InBuffer,strToEncrypt.GetBuffer(), (strToEncrypt.GetLength()) );

		TCrypt3DES<CCryptImportRawKey> cEncrypt;
		cEncrypt.Encrypt(btToBePassword,ATLExtensions::btToBeCryptIV,InBuffer);

		TEncoder<TEncodeBase64> cEncode;
		cEncode.Encode(InBuffer,strFinal);
	}
	catch (std::exception e) 
	{
		return _T("");
	}

	return (strFinal);
}


CString CEncryptDecrypt::DecryptPass(CString str_pass_encrypt)
{
	if (str_pass_encrypt.Compare(_T(""))==0)
	{
		return str_pass_encrypt;
	}

	// Desencriptar "FTPPass"
	CString strPassNormal=_T("");
	try
	{
		CStringA strEncryptada(str_pass_encrypt);

		CHeapPtrEx<BYTE> InBuffer;
		CHeapPtrEx<BYTE> OutBuffer;

		InBuffer.Allocate(strEncryptada.GetLength());
		CopyMemory (InBuffer,strEncryptada.GetBuffer(), strEncryptada.GetLength());

		TEncoder<TEncodeBase64> cDecoder;
		cDecoder.Decode(InBuffer,OutBuffer);

		TCrypt3DES<CCryptImportRawKey> cDecrypt;
		cDecrypt.Decrypt(btToBePassword,ATLExtensions::btToBeCryptIV,OutBuffer);

		strPassNormal=CStringA((char*)((BYTE*)OutBuffer),OutBuffer.GetSize());
	}
	catch (std::exception e) 
	{
		return _T("");
	}

	return (strPassNormal);
}
