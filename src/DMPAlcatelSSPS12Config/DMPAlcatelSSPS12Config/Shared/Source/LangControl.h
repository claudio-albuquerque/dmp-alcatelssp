#pragma once

#include ".\..\..\stdafx.h"
#include ".\..\..\Registry\Source\ReadParametersConfigLang.h"


class CLangControl
{
public:
	CLangControl(void);
	~CLangControl(void);

	void InitializeLanguage();
	void FinalizeLanguage();

	// Set
	void SetLanguage(LANGUAGES enumLanguage);

	// Get
	int GetLanguage();



private:
	CReadParametersConfigLang	m_cRegParamsConfigLang;		// Contem os dados da Linguagem a utilizar
	LANGUAGES					m_enumLanguage;				/*Tal como no registry*/ // 0=>Default	1=>Portuguese	2=>English

};
