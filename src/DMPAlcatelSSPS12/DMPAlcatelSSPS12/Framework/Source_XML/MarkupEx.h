#pragma once

#include "Markup.h"

namespace MarkupXML {

class CMarkupEx :	public CMarkup
{
public:
	CMarkupEx(void);
	~CMarkupEx(void);

	bool XFindElem(CString str_XPath,int n_only_children);
};

 
};