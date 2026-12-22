//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Generic CDR WorkItem
//
// CREATED ON  : 03/09/2007 11:51:50
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    BaseWorkItem.h
*/

#include "BaseWorkItem.h"


namespace FrameworkDMP { namespace WorkManager {

class CDRWorkItem: public BaseWorkItem
{
private:
    typedef BaseWorkItem    baseClass;

public:

    uint32_t    unCDRID;    
    uint32_t    unCallType;
    

    // These data members only have valid data when bFinalCDR==true
    stringT     strFileName; 
    stringT     strModuleID;
    time_t      tmStartDecodingTime;
    

    CDRWorkItem():
        unCDRID(0),
        unCallType(0),
        tmStartDecodingTime(1),
        strFileName(_T("")),
        strModuleID(_T(""))
    {
        return;
    }
    
    CDRWorkItem(const CDRWorkItem& ref):
        BaseWorkItem(ref),
        unCDRID(ref.unCDRID),
        unCallType(ref.unCallType),
        tmStartDecodingTime(ref.tmStartDecodingTime),
        strFileName(ref.strFileName),
        strModuleID(ref.strModuleID)
    {
        return;
    }
    
    ~CDRWorkItem()
    {
        return;
    }

    void operator=(const CDRWorkItem& ref)
    {
        BaseWorkItem::operator = (ref);

        unCDRID         = ref.unCDRID;
        unCallType      = ref.unCallType;
        
        if (actvEnd  == ref.m_eActivityID || actvStartEnd == ref.m_eActivityID  ) {

            strModuleID     = ref.strModuleID;
            strFileName     = ref.strFileName;
            tmStartDecodingTime = ref.tmStartDecodingTime;
        }
    }
};



template <class T>
inline void set_filename(CDRWorkItem& ref, const T& str_file_name)
{
    ref.strFileName = c_str_data(str_file_name);
}

template <class T>
inline void set_filename(CDRWorkItem* p_wkr, const T& str_file_name)
{
    return set_filename(*p_wkr, str_file_name);
}

inline stringT get_filename(const CDRWorkItem& ref)
{
    return ref.strFileName;
}

inline stringT get_filename(const CDRWorkItem* p_wkr)
{
    return get_filename(*p_wkr);
}


inline stringT get_moduleid(const CDRWorkItem& ref)
{
    return ref.strModuleID;
}

inline stringT get_moduleid(const CDRWorkItem* p_wkr)
{
    return get_moduleid(*p_wkr);
}

inline void set_moduleid(CDRWorkItem& ref, const stringT& module_id)
{
    ref.strModuleID = module_id;
}

inline void set_moduleid(CDRWorkItem* p_wkr,  const stringT& module_id)
{
    set_moduleid(*p_wkr,module_id);
}




inline time_t get_start_decodetime(const CDRWorkItem& ref)
{
    return ref.tmStartDecodingTime;
}

inline time_t get_start_decodetime(const CDRWorkItem* p_wkr)
{
    return get_start_decodetime(*p_wkr);
}


inline void set_start_decodetime(CDRWorkItem& ref, const time_t& time_value)
{
    ref.tmStartDecodingTime = time_value;
}

inline void set_start_decodetime(CDRWorkItem* p_wkr, const time_t& time_value)
{
    return set_start_decodetime(*p_wkr, time_value);
}





inline uint32_t get_workitemid(const CDRWorkItem& ref)
{
    return ref.unCDRID;
}

inline uint32_t get_workitemid(const CDRWorkItem* p_wkr)
{
    return get_workitemid(*p_wkr);
}

inline void set_workitemid(CDRWorkItem& ref, const uint32_t& cdr_id )
{
    ref.unCDRID = cdr_id;
}

inline void set_workitemid(CDRWorkItem* p_wkr, const uint32_t& cdr_id)
{
    return set_workitemid(*p_wkr,cdr_id);
}



}}; //END Namespace