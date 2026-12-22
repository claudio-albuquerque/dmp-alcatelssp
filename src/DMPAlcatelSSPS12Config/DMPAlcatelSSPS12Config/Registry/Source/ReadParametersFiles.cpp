#include "StdAfx.h"
#include "ReadParametersFiles.h"
//

CReadParametersFiles::CReadParametersFiles():
		m_strFileMask(				DEFAULT_REG_KEY_FILES_FILEMASK				),
		m_strDestinationDir(		DEFAULT_REG_KEY_FILES_DESTINATIONDIR		),
		m_strErrorDir(				DEFAULT_REG_KEY_FILES_ERRORDIR				),
		m_dwOnFailureMoveToError(	DEFAULT_REG_KEY_FILES_ONFAILUREMOVETOERROR	),
		m_dwWriteStatus(			DEFAULT_REG_KEY_FILES_WRITESTATUS			),

		//Settings
		m_strCentralLocation(_T("")),
		m_pregValues(NULL)
{
}


CReadParametersFiles::~CReadParametersFiles(void)
{
	delete m_pregValues;
}

bool CReadParametersFiles::LoadParameters()
{
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_FILES_FILEMASK,m_strFileMask,DEFAULT_REG_KEY_FILES_FILEMASK);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_FILES_SOURCEDIR,m_vetSourceDir,DEFAULT_REG_KEY_FILES_SOURCEDIR);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_FILES_DESTINATIONDIR,m_strDestinationDir,DEFAULT_REG_KEY_FILES_DESTINATIONDIR);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_FILES_ERRORDIR,m_strErrorDir,DEFAULT_REG_KEY_FILES_ERRORDIR);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_FILES_ONFAILUREMOVETOERROR,m_dwOnFailureMoveToError,DEFAULT_REG_KEY_FILES_ONFAILUREMOVETOERROR);
	m_pregValues->ReadDefaultValueNOTSYNC(REG_KEY_FILES_WRITESTATUS,m_dwWriteStatus,DEFAULT_REG_KEY_FILES_WRITESTATUS);
	
    return true;
}

bool CReadParametersFiles::SetParameters()
{
	m_pregValues->SetValueNotSync(REG_KEY_FILES_FILEMASK				,m_strFileMask				);
	m_pregValues->SetValueNotSync(REG_KEY_FILES_SOURCEDIR				,m_vetSourceDir				);
	m_pregValues->SetValueNotSync(REG_KEY_FILES_DESTINATIONDIR			,m_strDestinationDir		);
	m_pregValues->SetValueNotSync(REG_KEY_FILES_ERRORDIR				,m_strErrorDir				);
	m_pregValues->SetValueNotSync(REG_KEY_FILES_ONFAILUREMOVETOERROR	,m_dwOnFailureMoveToError	);
	m_pregValues->SetValueNotSync(REG_KEY_FILES_WRITESTATUS				,m_dwWriteStatus			);
	return true;
}


// ------------------------------------------- Get
CString CReadParametersFiles::GetFileMask() const{return m_strFileMask;}
vecCString CReadParametersFiles::GetSourceDir() const{return m_vetSourceDir;}
CString CReadParametersFiles::GetDestinationDir() const{return m_strDestinationDir;}
CString CReadParametersFiles::GetErrorDir() const{return m_strErrorDir;}
DWORD CReadParametersFiles::GetOnFailureMoveToError() const {return m_dwOnFailureMoveToError;}
DWORD CReadParametersFiles::GetWriteStatus() const {return m_dwWriteStatus;}

// ------------------------------------------- Set
void CReadParametersFiles::SetFileMask(const CString& rstr_value){m_strFileMask = rstr_value;}
void CReadParametersFiles::SetSourceDir(const vecCString& rstr_value){m_vetSourceDir = rstr_value;}
void CReadParametersFiles::SetDestinationDir(const CString& rstr_value) {m_strDestinationDir = rstr_value;}
void CReadParametersFiles::SetErrorDir(const CString& rstr_value) {m_strErrorDir = rstr_value;}
void CReadParametersFiles::SetOnFailureMoveToError(const DWORD dw_value){m_dwOnFailureMoveToError = dw_value;}
void CReadParametersFiles::SetWriteStatus(const DWORD dw_value){m_dwWriteStatus = dw_value;}


// Settings
bool CReadParametersFiles::CreateRegistryValues()
{
	CString strHkeyLocation=BASE_REGISTRY_KEY;
	CString strLocation=_T("");strLocation=strHkeyLocation+m_strCentralLocation;
	m_pregValues = new CRegistryValues(HKEY_LOCAL_MACHINE,strLocation);

	if (m_pregValues==NULL) return false;
	return true;
}
CString CReadParametersFiles::GetCentralLocation() const {return m_strCentralLocation;}
void CReadParametersFiles::SetCentralLocation(const CString& rstr_value){m_strCentralLocation = rstr_value;}
