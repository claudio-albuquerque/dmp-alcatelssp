#pragma once

#define NUMBER_OF_PAGES	5					// Numero de Paginas/Tabs

// CGeneralTabCtrl

class CGeneralTabCtrl : public CTabCtrl
{
	DECLARE_DYNAMIC(CGeneralTabCtrl)

public:
	CGeneralTabCtrl();
	virtual ~CGeneralTabCtrl();

	void Init();
	void ActivateTabDialogs();

public:
	CPropertyPage *m_pTabs[NUMBER_OF_PAGES];		// Array com os Dialogos (Paginas/Tabs)

	void ApplyToAll();

protected:
	DECLARE_MESSAGE_MAP()


public:
	afx_msg void OnTcnSelchangeTab1(NMHDR *pNMHDR, LRESULT *pResult);
};


