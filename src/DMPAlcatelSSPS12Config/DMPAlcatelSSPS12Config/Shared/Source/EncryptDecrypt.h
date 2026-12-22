

class CEncryptDecrypt
{
public:
	CEncryptDecrypt(void);
	~CEncryptDecrypt(void);

	CString EncryptPass(CString str_pass);
	CString DecryptPass(CString str_pass_encrypt);

};
