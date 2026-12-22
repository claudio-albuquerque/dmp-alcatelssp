#pragma once

class CDowComboBox : public CListOptionsCombo
{
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	DECLARE_MESSAGE_MAP()

  DECLARE_DYNCREATE(CDowComboBox)
};

class CFirstNameComboBox : public CListOptionsCombo
{
protected:
  virtual DWORD GetWindowStyle();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	DECLARE_MESSAGE_MAP()

  DECLARE_DYNCREATE(CFirstNameComboBox)
};
