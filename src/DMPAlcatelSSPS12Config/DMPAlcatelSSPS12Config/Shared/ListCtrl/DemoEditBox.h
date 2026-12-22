class CDemoEdit : public CListOptionsEdit
{
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	DECLARE_MESSAGE_MAP()

  DECLARE_DYNCREATE(CDemoEdit)
};

class CDemoEdit2 : public CListOptionsEdit
{
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

  virtual void OnShowNewValue();

	DECLARE_MESSAGE_MAP()

  DECLARE_DYNCREATE(CDemoEdit2)
};
