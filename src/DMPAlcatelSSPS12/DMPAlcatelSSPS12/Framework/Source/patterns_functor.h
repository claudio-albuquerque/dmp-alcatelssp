//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Patterns Implementation - Functor
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:        
    <functional>
*/

#include <functional>

namespace FrameworkPatterns { namespace  Functor{


//******************************************************************************
//CLASS    select1st
/*!
\brief     Functor that selects the first element of a pair   

\note      

\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************

struct select1st 
{     
    template <typename _TPair> 
    const typename _TPair::first_type& operator()(const _TPair &p) const 
    { 
        return p.first ; 
    } 
}; 

/*
template <typename Pair> 
struct select1st 
{ 
typedef Pair argument_type ; 
typedef typename Pair::first_type result_type ; 


const result_type& operator()(const argument_type &p) const 
{ 
return p.first ; 
} 

}; 


*/

//******************************************************************************
//CLASS    select2st
/*!
\brief     Functor that selects the second element of a pair   

\note      

\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************
struct select2nd 
{ 
    template <typename _TPair> 
    const typename _TPair::second_type& operator()(const _TPair &p) const 
    { 
        return p.second ; 
    } 

};


//******************************************************************************
//CLASS    smart
/*!
\brief     Allows for simpler use of functors.  ex: transform(...,...,...,..., smart<plus, int>() / smart<plus> );

\note      Based on Scott Meyers NewFunctor implementation

\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************
template <  template <typename> class _TFunctor,
            typename _Type = void >
struct smart: _TFunctor<_Type> 
{

};

template <  template <typename> class _TFunctor>           
struct smart < _TFunctor, void >
{
    template <class T>
    T operator() (const T& left, const T& right) const
    {
        return _TFunctor<T>()(left,right);
    }


};


//******************************************************************************
//CLASS    equals
/*!
\brief     unary functor to be used with find_if when looking for a const value

\note      Based on Scott Meyers NewFunctor implementation

\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************

template <typename _TValue> 
struct equals: std::unary_function<_TValue, bool> 
{     
    equals(const _TValue& value): m_value(value)
    {}

    bool operator()(const _TValue &value) const 
    { 
        return m_value == value ; 
    } 

private:
    _TValue m_value;
};



}}; //END namespace