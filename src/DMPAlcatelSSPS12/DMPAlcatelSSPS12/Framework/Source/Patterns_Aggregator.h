//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Patterns Implementation - Aggregator
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:        
*/


namespace FrameworkPatterns { namespace Aggregator {


    

//******************************************************************************
//CLASS     TDoubleAggregator
/*!
 \brief     Aggregates two classes into a single class via public derivation     
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/10/2007 18:59:56
*/
//******************************************************************************
    template <class T,class Y>
    class TDouble: 
        public T, 
        public Y
    {
    public:
        TDouble()
        {
        }
    };



//******************************************************************************
//CLASS     TTripleAggregator
/*!
\brief      Aggregates three classes into a single class via public derivation

\note      

\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************
    template <class T,class Y, class K>
    class TTriple: 
        public T, 
        public TDouble<Y,K>
    {
    public:
        TTriple()
        {
        }
    };



//******************************************************************************
//CLASS     TQuadAggregator
/*!
\brief      Aggregates four classes into a single class via public derivation

\note      

\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************
    template <class T,class Y, class K, class L>
    class TQuad: 
        public T, 
        public TTriple<Y,K,L>
    {
    public:
        TQuad()
        {
        }
    };

//******************************************************************************
//CLASS     TPentaAggregator
/*!
\brief      Aggregates four classes into a single class via public derivation

\note      

\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************
    template <class T,class Y, class K, class L, class M>
    class TPenta: 
        public T, 
        public TQuad<Y,K,L,M>
    {
    public:
        TPenta()
        {
        }
    };

//******************************************************************************
//CLASS     THexAggregator
/*!
\brief      Aggregates four classes into a single class via public derivation

\note      

\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************
    template <class T,class Y, class K, class L, class M, class N>
    class THexa: 
        public T, 
        public TPenta<Y,K,L,M,N>
    {
    public:
        THexa()
        {
        }
    };



}}; //End Namespace