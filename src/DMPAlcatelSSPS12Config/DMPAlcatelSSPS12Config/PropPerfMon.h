#pragma once
#include "grafico.h"


// CPropPerfMon dialog

class CPropPerfMon : public CPropertyPage
{
	DECLARE_DYNAMIC(CPropPerfMon)

public:
	CPropPerfMon();
	virtual ~CPropPerfMon();

// Dialog Data
	enum { IDD = IDD_PROP_PERFMON };

protected:
	virtual BOOL PreTranslateMessage( MSG* pMsg );

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//virtual BOOL OnApply();
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	CGrafico m_ctrlGrafico_All;
	

private:
	void PreencherToolTips();


protected:
	COXToolTipCtrl m_toolTip;

};
