//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Optimzed Algorithm for multiple similar number string search
//
// CREATED ON  : 04/03/2007 12:33:12
//******************************************************************************


#pragma once


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )

    #pragma message ("MAX_NUMBER_OF_ELEMENTS   = 10")
#endif




/*! Direct Dependencies:    
        <vector>
        <deque>
        <mfcstl/shims/access/string.hpp>
        <stlsoft/shims/access/string.hpp>
       "./Source/Policy_functor.h"
*/

#include <algorithm>
#include <vector>
#include <deque>
#include <mfcstl/shims/access/string.hpp>
#include <stlsoft/shims/access/string.hpp>
#include "./Source/Policy_functor.h"

namespace FrameworkUtils { namespace Search {
//
// TODO: - Add suport for all of elements from A to Z
//       - Make it an STL complient container
//
#define MAX_NUMBER_OF_ELEMENTS 10


//******************************************************************************
//CLASS     TStringTreeSearch 
/*!
 \brief     Implements optimized string search for multiple similar number strings
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/03/2007 12:31:32
*/
//******************************************************************************

template <class _TDataElement>
class TStringTreeSearch 
{
    typedef std::deque<TCHAR>                                       dqValueArray;
    typedef std::vector<TStringTreeSearch<_TDataElement> >          vecDataPointer, *pvecDataPointer;
    

#ifdef DEBUG_TSTRINGTREESEARCH
    TCHAR               m_Value;
#endif    
    _TDataElement       m_Data;
    pvecDataPointer     m_pNext;
    bool                m_bValid;

public:



#ifdef DEBUG_TSTRINGTREESEARCH
    TStringTreeSearch (TCHAR tch_value = _T('/') ):
        m_Value(tch_value),
#else 
    TStringTreeSearch ():        
#endif        
        m_Data(),
        m_pNext(NULL),
        m_bValid(false)
    {
        return;
    }

    ~TStringTreeSearch ()
    {
        if (m_pNext!=NULL) {
            delete m_pNext;
            m_pNext=NULL;\
        }
        m_bValid=false;
    };

    //template <class TPolicyFunctor>
    bool Insert(const CString& ref_str, const _TDataElement& ref_dados/*,TPolicyFunctor& refPolicy=PolicyFunctor_NoOp()*/ )
    {
        
        if (m_pNext==NULL) {

            CreateNewVector();

        }

        dqValueArray insertArray;

        for (int nCount=0;nCount<ref_str.GetLength(); nCount++)
        {
            if (isdigit(ref_str[nCount])==false) {
                return false;
            }
            
            insertArray.push_back(ref_str[nCount]);
        }


        bool bRetVal=m_pNext->at(ref_str[0]-_T('0') ).internal_insert(insertArray,ref_dados);
        


        return bRetVal;
    }

    /* 
        Note: WAIT for DMPNortelSS17 upgrade to check if this is necessary.

    template <class TSource, class TPolicyFunctor>
    bool Find(const TSource& ref_str, _TDataElement& ref_dados,TPolicyFunctor refPolicy ) const
    {

        if (m_pNext==NULL || ref_str.GetLength()==0) {
            return false;            
        }                

        dqValueArray findArray;

        refPolicy(findArray);

        for (unsigned int unCount=0; unCount < ref_str.GetLength(); ++unCount)
        {
            if (isdigit(ref_str[(int) unCount])==false) {
                return false;
            }
            findArray.push_back(ref_str[unCount]);
        }

        const TStringTreeSearch<_TDataElement>& ref = m_pNext->at(findArray[0]-_T('0'));
        
        return ref.internal_find(findArray,ref_dados);
    }
    */

    template <class TSource>
    bool Find( TSource const& ref_str, _TDataElement& ref_dados) const
    {
        USING_STRING_ACCESS_SHIMS;


        if (m_pNext==NULL || c_str_len(ref_str) == 0) {
            return false;            
        }                

        dqValueArray findArray;

        for (unsigned int unCount=0; unCount < (unsigned int) c_str_len(ref_str) ; ++unCount)
        {
            if (isdigit(ref_str[(int) unCount])==false) {
                return false;
            }
            findArray.push_back( ref_str[(int) unCount]);
        }

        const TStringTreeSearch<_TDataElement>& ref = m_pNext->at(findArray[0]-_T('0'));

        return ref.internal_find(findArray,ref_dados);
    }


    template <class TSource>
    bool FindChilds( TSource const& ref_str, std::vector<_TDataElement>& ref_dados, const uint32_t depth_level = INFINITE) const
    {
        USING_STRING_ACCESS_SHIMS;


        if (m_pNext==NULL || c_str_len(ref_str) == 0) {
            return false;            
        }                

        dqValueArray findArray;

        for (unsigned int unCount=0; unCount < (unsigned int) c_str_len(ref_str) ; ++unCount)
        {
            if (isdigit(ref_str[(int) unCount])==false) {
                return false;
            }
            findArray.push_back( ref_str[(int) unCount]);
        }

        const TStringTreeSearch<_TDataElement>& ref = m_pNext->at(findArray[0]-_T('0'));

        return ref.internal_findchilds(findArray,ref_dados);
    }


    void operator= (const TStringTreeSearch<_TDataElement>& ref )
    {

#ifdef DEBUG_TSTRINGTREESEARCH
        m_Value = ref.m_Value
#endif    
        m_Data = ref.m_Data;
        m_bValid = ref.m_bValid;

        if (NULL == ref.m_pNext) {
            m_pNext = NULL;
        } else {
            m_pNext = new vecDataPointer(*ref.m_pNext);
        }

    }



protected:

    bool internal_insert(dqValueArray& ref_insert,const _TDataElement& ref_dados)
    {        

        if (ref_insert.size()==1)
        {
#ifdef DEBUG_TSTRINGTREESEARCH
            m_Value=*ref_insert.begin();
#endif            
            m_Data=ref_dados;
            m_bValid=true;

        } else {

            if (m_pNext==NULL) {

                CreateNewVector();

            }

            ref_insert.pop_front();

            TCHAR tchData=ref_insert.at(0);

            return m_pNext->at(tchData-_T('0')).internal_insert(ref_insert,ref_dados);
        }

        return true;
    }

    //
    // 
    //
   
    bool internal_find(dqValueArray& ref_find,OUT _TDataElement& ref_dados) const
    {

        //final search value equals the current value, great just return.
        if (ref_find.size()==1 /*&& *ref_find.begin()==m_Value*/ )
        {
            if (m_bValid==true) {
                ref_dados=m_Data;
                return true;
            }

            return false;

        } 

        //if nowhere more to look and current value is ok, return current.
        if (m_pNext==NULL) {

            if (m_bValid==true) {
                ref_dados=m_Data;
                return true;
            }

            return false;
        }

        ref_find.pop_front();

        TCHAR tchData=ref_find.at(0);

        //look on child vector
        if (m_pNext->at(tchData-_T('0')).internal_find(ref_find,ref_dados)==false) {

            //child vector did not find it either & current key value is invalid return false
            if(m_bValid==false) {
                return false;
            }

            ref_dados=m_Data;
        }

        return true;
    }

    void internal_getallchilds(OUT std::vector<_TDataElement>& ref_dados) const
    {

        if (m_bValid==true) {
            ref_dados.push_back (m_Data);
        }
        
        if (m_pNext==NULL) {

            return;
        }

        for(vecDataPointer::const_iterator it = m_pNext->begin(), itEnd = m_pNext->end(); it!=itEnd; ++it) 
        {
            (*it).internal_getallchilds(ref_dados);
        }


        return;
    }

    bool internal_findchilds(dqValueArray& ref_find,OUT std::vector<_TDataElement>& ref_dados) const
    {

        //final search value equals the current value, great just return.
        if (ref_find.size()==1 /*&& *ref_find.begin()==m_Value*/ )
        {
            if (m_bValid==true) {
                ref_dados.push_back (m_Data);
            }

            if (m_pNext!=NULL) {
                for(vecDataPointer::const_iterator it = m_pNext->begin(), itEnd = m_pNext->end(); it!=itEnd; ++it) 
                {
                    (*it).internal_getallchilds(ref_dados);
                }
            }

            return true;
            
        } 

        //if nowhere more to look and current value is ok, return current.
        if (m_pNext==NULL) {

            if (m_bValid==true) {
                ref_dados.push_back (m_Data);                

            }

            return true;
        }

        ref_find.pop_front();

        TCHAR tchData=ref_find.at(0);

        //look on child vector
        if (m_pNext->at(tchData-_T('0')).internal_findchilds(ref_find,ref_dados)==false) {

            //child vector did not find it either & current key value is invalid return false
            if(m_bValid==false) {
                return false;
            }

            //ref_dados=m_Data;
            ref_dados.push_back (m_Data);

            for(vecDataPointer::const_iterator it = m_pNext->begin(), itEnd = m_pNext->end(); it!=itEnd; ++it) 
            {
                (*it).internal_getallchilds(ref_dados);
            }

        }

        return true;
    }


private:
    bool CreateNewVector()
    {
        m_pNext=new vecDataPointer(MAX_NUMBER_OF_ELEMENTS);

        if (m_pNext==NULL) {
            return false;
        }

        vecDataPointer& refNext = *m_pNext;


        for (UINT unCount=0;unCount < MAX_NUMBER_OF_ELEMENTS; ++unCount)
        {
#ifdef DEBUG_TSTRINGTREESEARCH
            TStringTreeSearch<_TDataElement> blankData( _T('0') + unCount );
#else
            TStringTreeSearch<_TDataElement> blankData;
#endif
            refNext[unCount] = blankData;
            //m_pNext->push_back(blankData);

        }

        return true;
    }

};


}}; //END Namespace