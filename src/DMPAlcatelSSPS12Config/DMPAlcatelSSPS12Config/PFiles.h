#if !defined(AFX_PFILES_H__D42AF523_0BE8_412C_AC9C_1DE826B0C023__INCLUDED_)
#define AFX_PFILES_H__D42AF523_0BE8_412C_AC9C_1DE826B0C023__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PFiles.h : header file
//
#include ".\Shared\Source\FileEditCtrl.h"					// Para efectuar o browse de ficheiros
#include ".\Registry\Source\ReadParametersInstanceGeneral.h"
#include ".\Registry\Source\ReadParametersFiles.h"

#include "afxwin.h"
/////////////////////////////////////////////////////////////////////////////
// CPFiles dialog

class CPFiles : public CPropertyPage
{
	DECLARE_DYNCREATE(CPFiles)

// Construction
public:
	CPFiles();
	~CPFiles();

// Dialog Data
	//{{AFX_DATA(CPFiles)
	enum { IDD = IDD_PROPFILES };
	DWORD				m_dwNumberOfFilesToProcess;
	CString				m_strFileMask;
	CFileEditCtrl		m_fileeditctrlSourceDir;			// para colocar na Lista
	CString				m_strSwitchSourceDir;				// para colocar na Lista
	CString				m_strAtributoSourceDir;				// para colocar na Lista
	CListCtrl			m_cListSourceDirs;					// Dará origem ao Mapa para o Registry
	CFileEditCtrl		m_fileeditctrlDestinationDir;
	CFileEditCtrl		m_fileeditctrlErrorDir;
	DWORD				m_dwWriteStatus;
	//}}AFX_DATA

	CReadParametersInstanceGeneral		*m_pcReadParametersInstanceGeneral;		// NumberOfFilesToProcess
    CReadParametersFiles				*m_pcRegParams;

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPFiles)
	public:
	virtual BOOL OnApply();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );

	// Generated message map functions
	//{{AFX_MSG(CPFiles)
	virtual BOOL OnInitDialog();
	afx_msg void OnUpdateParams();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()


private:
	void PreencherToolTips();
	void PreencherSourceList();
	void RetrieveSourceList();


protected:
	COXToolTipCtrl m_toolTip;

public:
	afx_msg void OnBnClickedBtAddSourceDir();
	afx_msg void OnBnClickedBtRemSourceDir();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PFILES_H__D42AF523_0BE8_412C_AC9C_1DE826B0C023__INCLUDED_)
