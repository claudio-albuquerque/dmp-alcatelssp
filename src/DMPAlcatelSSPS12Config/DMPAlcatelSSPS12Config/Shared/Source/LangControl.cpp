#include "StdAfx.h"
#include ".\langcontrol.h"

CLangControl::CLangControl(void)
{
	m_enumLanguage=Default;
}

CLangControl::~CLangControl(void)
{
}

void CLangControl::InitializeLanguage()
{
	m_cRegParamsConfigLang.LoadParameters();
	DWORD dwLang=m_cRegParamsConfigLang.GetLang();
	if(dwLang!=0)
	{
		SetLanguage((LANGUAGES)dwLang);
	}else
	{
		dwLang=1;
		SetLanguage((LANGUAGES)dwLang);
	}
}

void CLangControl::FinalizeLanguage()
{
	m_cRegParamsConfigLang.SetLang(m_enumLanguage);
	m_cRegParamsConfigLang.SetParameters();
}

void CLangControl::SetLanguage(LANGUAGES enumLanguage)
{
	//LCID actualLCID=0;
	//actualLCID = GetThreadLocale();

	switch(enumLanguage)
	{
	case Default:
		{
			break;
		}
	case Portuguese:
		{
			// PT
			SetThreadLocale(MAKELCID(MAKELANGID(LANG_PORTUGUESE, SUBLANG_PORTUGUESE), SORT_DEFAULT));
			break;
		}
	case English:
		{
			// UK
			SetThreadLocale(MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_UK), SORT_DEFAULT));
			break;
		}
	default:
		{
			break;
		}		
	}

	m_enumLanguage = enumLanguage;
}

int CLangControl::GetLanguage()
{
	return m_enumLanguage;
}

