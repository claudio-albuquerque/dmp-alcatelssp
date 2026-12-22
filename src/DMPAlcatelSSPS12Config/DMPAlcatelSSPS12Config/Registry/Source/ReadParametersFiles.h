#pragma once


////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------
// Page: Files
#define REG_KEY_FILES_FILEMASK   						_T("FileMask")
#define REG_KEY_FILES_SOURCEDIR   						_T("SourceDir")
#define REG_KEY_FILES_DESTINATIONDIR					_T("DestinationDir")
#define REG_KEY_FILES_ERRORDIR							_T("ErrorDir")
#define REG_KEY_FILES_ONFAILUREMOVETOERROR				_T("OnFailureMoveToError")
#define REG_KEY_FILES_WRITESTATUS						_T("WriteStatus")

//--------------------------------------------------------
//default values
// Page: Files
#define DEFAULT_REG_KEY_FILES_FILEMASK					_T("")
#define DEFAULT_REG_KEY_FILES_SOURCEDIR					_T("")
#define DEFAULT_REG_KEY_FILES_DESTINATIONDIR			_T("")
#define DEFAULT_REG_KEY_FILES_ERRORDIR					_T("")
#define DEFAULT_REG_KEY_FILES_ONFAILUREMOVETOERROR		0
#define DEFAULT_REG_KEY_FILES_WRITESTATUS				0




////////////////////////////////////////////////////////////////////////////////
// Include file
////////////////////////////////////////////////////////////////////////////////
#include ".\..\..\Shared\Source\RegistryValues.h"

////////////////////////////////////////////////////////////////////////////////
// Class CReadParametersFiles
////////////////////////////////////////////////////////////////////////////////
class CReadParametersFiles
	//: protected CRegistryValues
{
public:
	CReadParametersFiles();
	~CReadParametersFiles(void);

	bool LoadParameters();
    bool SetParameters();
    
    //-------	get
	// page: Files
	CString GetFileMask() const;
	vecCString GetSourceDir() const;
	CString GetDestinationDir() const;
	CString GetErrorDir() const;
	DWORD GetOnFailureMoveToError() const;
	DWORD GetWriteStatus() const;

	//-------	set
	// page: Files
	void SetFileMask(const CString& rstr_value);
	void SetSourceDir(const vecCString& rstr_value);
	void SetDestinationDir(const CString& rstr_value);
	void SetErrorDir(const CString& rstr_value);
	void SetOnFailureMoveToError(const DWORD dw_value);
	void SetWriteStatus(const DWORD dw_value);

	// Settings
	CRegistryValues* m_pregValues;
	bool CreateRegistryValues();
	CString GetCentralLocation() const;
	void SetCentralLocation(const CString& rstr_value);

private:

	// page: Files
	CString	m_strFileMask;
	vecCString	m_vetSourceDir;
	CString	m_strDestinationDir;
	CString	m_strErrorDir;
	DWORD	m_dwOnFailureMoveToError;
	DWORD	m_dwWriteStatus;

	//Settings
	CString m_strCentralLocation;

};

