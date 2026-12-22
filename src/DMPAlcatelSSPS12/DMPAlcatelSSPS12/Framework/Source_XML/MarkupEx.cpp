#include "StdAfx.h"
#include "MarkupEx.h"

namespace MarkupXML {

CMarkupEx::CMarkupEx(void)
{
}

CMarkupEx::~CMarkupEx(void)
{
}


//////////////////////////////////////////////////////////////////////////
// Procura 1 Elemento dentro do XML
// Exemplo:
//		str_XPath=/root
//		str_XPath=/root/CDR
//		str_XPath=/root/CDR[3]
//		str_XPath=/root/CDR[3]/XPTO
//
//		n_only_children - Indica se deve comecar a procura pelos "irmaos ou pelos filhos"
//					Se 0 - irmaos
//					Se 1 - filhos (n_only_children)

bool CMarkupEx::XFindElem(CString str_XPath,int n_only_children)
{
	bool bRes=false;

	int curPosPrincipal= 0;
	CString resTokenPrincipal;
	int iteradorPrincipal=0;

	int curSubPos= 0;
	CString resSubToken;

	int nFoundOcurrencia=0;
	int nOcorrencias=0;

	iteradorPrincipal=0;
	while (true)
	{
		//////////////////////////////////////////////////////////////////////////
		// Obter o Token e o numero de ocurrencias
		curSubPos= 0;
		resTokenPrincipal= str_XPath.Tokenize(_T("/"),curPosPrincipal);
		if (resTokenPrincipal.Compare(_T(""))==0)
		{
			break;
		}
		else
		{
			nFoundOcurrencia=0;
			nOcorrencias=0;
			nFoundOcurrencia=resTokenPrincipal.Find(_T("["));
			if (nFoundOcurrencia>=0)
			{
				_stscanf(&resTokenPrincipal.GetString()[nFoundOcurrencia+1],_T("%d"),&nOcorrencias);
				resSubToken= resTokenPrincipal.Tokenize(_T("["),curSubPos);
			}
			else
			{
				resSubToken=resTokenPrincipal;
				nOcorrencias=1;
			}
			++iteradorPrincipal;
		}
		//////////////////////////////////////////////////////////////////////////


		//////////////////////////////////////////////////////////////////////////
		// Root
		if ( (iteradorPrincipal==1) && (n_only_children==0) )
		{
			for (int i=1;i<=nOcorrencias;++i)		// Numero de Ocorrências para o mesmo nodo
			{
				if (FindElem(resSubToken))
				{
					if (i==nOcorrencias)
					{
						bRes=true;
					}
					else
					{
						OutOfElem();
					}
				}
				else
				{
					bRes=false;
					return bRes;
				}
			}
		}
		else
		{
			// Restantes
			for (int i=1;i<=nOcorrencias;++i)		// Numero de Ocorrências para o mesmo nodo
			{
				if (FindChildElem(resSubToken))
				{
					if (IntoElem())
					{
						if (i==nOcorrencias)
						{
							bRes=true;
						}
						else
						{
							OutOfElem();
						}
					}
				}
				else
				{
					bRes=false;
					return bRes;
				}
			}
		}
		//////////////////////////////////////////////////////////////////////////

	}	// FIM: While

	return bRes;
}


 };