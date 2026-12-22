//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Generic Base Work Item
//
// CREATED ON  : 03/09/2007 11:51:50
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
*/

#include "Source_Utils/Memory/shared_buffer.h"

namespace FrameworkDMP { namespace WorkManager {

    using namespace FrameworkUtils::Memory;


    class BaseWorkItem
    {
    public:
        enum EActivityID { actvNone, actvStart, actvEnd, actvStartEnd };

    
    protected:
        BaseWorkItem():
             m_n64ID(0),
             m_unWorkItemType(0),
             m_unWorkItemSubType(0),
             m_eActivityID(actvNone),
             m_cBuffer()
             {
             }

        BaseWorkItem(const BaseWorkItem& ref):
             m_n64ID(ref.m_n64ID),
             m_unWorkItemType(ref.m_unWorkItemType),
             m_unWorkItemSubType(ref.m_unWorkItemSubType),
             m_eActivityID(ref.m_eActivityID),
             m_cBuffer(ref.m_cBuffer)
             {
             }

         void operator=(const BaseWorkItem& ref)
         {        
             m_cBuffer     =   ref.m_cBuffer;
             m_eActivityID =   ref.m_eActivityID;
             m_n64ID       =   ref.m_n64ID;
             
             m_unWorkItemType = ref.m_unWorkItemType;
             m_unWorkItemSubType = ref.m_unWorkItemSubType;

         }

    public:
        PROPERTY((get = get_WorkItemID, put = set_WorkItemID))              sint64_t                WorkItemID;
        PROPERTY((get = get_ActivityID, put = set_ActivityID))              EActivityID             ActivityID;
        PROPERTY((get = get_WorkItemType, put = set_WorkItemType))          uint32_t                WorkItemType;
        PROPERTY((get = get_WorkItemSubType, put = set_WorkItemSubType))    uint32_t                WorkItemSubType;
        
        PROPERTY((get = get_Buffer, put = put_Buffer))                      shared_buffer<BYTE>     Buffer;

        sint64_t get_WorkItemID() const 
        {
            return m_n64ID;
        }

        void set_WorkItemID(const sint64_t& work_item_id)
        {
            m_n64ID = work_item_id;
        }

        EActivityID get_ActivityID() const
        {
            return m_eActivityID;
        }

        void set_ActivityID(const EActivityID& e_activity_id)
        {
            m_eActivityID = e_activity_id;
        }

        uint32_t get_WorkItemType() const 
        {
            return m_unWorkItemType;
        }

        void set_WorkItemType(const uint32_t& work_item_type)
        {
            m_unWorkItemType = work_item_type;
        }

        uint32_t get_WorkItemSubType() const 
        {
            return m_unWorkItemSubType;
        }

        void set_WorkItemSubType(const uint32_t& work_item_subtype)
        {
            m_unWorkItemSubType = work_item_subtype;
        }

//         void set_WorkItemData( BYTE*  pbtBuffer,uint32_t buffer_size, uint32_t  size_of_data)
//         {
//             m_pbtBuffer   =   pbtBuffer;
//             m_unBufferSize=   buffer_size;
//             m_unSizeOfData=   size_of_data;
//         }

        shared_buffer<BYTE> get_Buffer() const 
        {
            return m_cBuffer;
        }

        void put_Buffer(const shared_buffer<BYTE>& buffer)
        {
            m_cBuffer = buffer;
        }



        /*
        void SetWorkItemData( const sint64_t& work_item_id, BYTE*  pbtBuffer,uint32_t buffer_size, uint32_t  size_of_data,EActivityID  eActivityID = actvNone)
        {
            m_n64ID       =   work_item_id;
            m_pbtBuffer   =   pbtBuffer;
            m_unBufferSize=   buffer_size;
            m_unSizeOfData=   size_of_data;
            m_eActivityID =   eActivityID;        
        }

        */

    protected:
        sint64_t                        m_n64ID;
        uint32_t                        m_unWorkItemType;
        uint32_t                        m_unWorkItemSubType;
        Memory::shared_buffer<BYTE>     m_cBuffer;
        EActivityID                     m_eActivityID;

    private:
        /*
        //Make Shims Friends just to avoid the member definitions or public variable members
                friend inline bool      is_initialworkgroupitem(const BaseWorkItem& ref);
                friend inline bool      is_initialworkgroupitem(const BaseWorkItem* p_wkr);
                friend inline bool      is_finalworkgroupitem(const BaseWorkItem& ref);
                friend inline bool      is_finalworkgroupitem(const BaseWorkItem* p_wkr);
                friend inline sint64_t  get_workgroupid(const BaseWorkItem& ref);
                friend inline sint64_t  get_workgroupid(const BaseWorkItem* p_wkr);
                friend inline BYTE*     get_bufferptr(BaseWorkItem& ref);
                friend inline BYTE*     get_bufferptr(BaseWorkItem* p_wkr);
                friend inline uint32_t  get_buffersize(BaseWorkItem& ref);
                friend inline uint32_t  get_buffersize(BaseWorkItem* p_wkr);
                friend inline uint32_t  get_bufferdatasize(const BaseWorkItem& ref);
                friend inline uint32_t  get_bufferdatasize(const BaseWorkItem* p_wkr);
        
                friend inline void      set_bufferdatasize( BaseWorkItem& ref, uint32_t);
                friend inline void      set_bufferdatasize( BaseWorkItem* p_wkr, uint32_t);
        
                friend inline void      change_buffer(BaseWorkItem* p_wrk, BYTE*  pbt_buffer,uint32_t buffer_size, uint32_t  size_of_data);
                friend inline void      change_buffer(BaseWorkItem& ref, BYTE*  pbt_buffer,uint32_t buffer_size, uint32_t  size_of_data);
        
                friend inline void      reset_buffer(BaseWorkItem* p_wkr);
                friend inline void      reset_buffer(BaseWorkItem& ref);
        
                friend inline void      change_activity(BaseWorkItem& ref, BaseWorkItem::EActivityID activity);
                friend inline void      change_activity(BaseWorkItem* p_wrk, BaseWorkItem::EActivityID activity);
        */
        

    };

//////////////////////////////////////////////////////////////////////////
//Atribute Shims

// Logical Shim
    inline bool is_initialworkgroupitem(const BaseWorkItem& ref)
    {
        return ref.ActivityID == BaseWorkItem::actvStart || ref.ActivityID == BaseWorkItem::actvStartEnd;
    }

    inline bool is_initialworkgroupitem(const BaseWorkItem* p_wkr)
    {
        return is_initialworkgroupitem(*p_wkr);
    }

    inline bool is_finalworkgroupitem(const BaseWorkItem& ref)
    {
        return ref.ActivityID == BaseWorkItem::actvEnd || ref.ActivityID == BaseWorkItem::actvStartEnd;
    }

    inline bool is_finalworkgroupitem(const BaseWorkItem* p_wkr)
    {
        return is_finalworkgroupitem(*p_wkr);
    }

// Access Shim - Read
    inline sint64_t get_workgroupid(const BaseWorkItem& ref)
    {
        return ref.WorkItemID;
    }

    inline sint64_t get_workgroupid(const BaseWorkItem* p_wkr)
    {
        return get_workgroupid(*p_wkr);
    }

    inline void set_workgroupid( BaseWorkItem& ref,const sint64_t& work_item_id)
    {
        ref.WorkItemID = work_item_id;
    }

    inline void set_workgroupid( BaseWorkItem* p_wkr, const sint64_t& work_item_id)
    {
        set_workgroupid(*p_wkr,work_item_id);
    }


//     inline uint32_t get_bufferdatasize(const BaseWorkItem& ref)
//     {
//         return ref.BufferDataSize;
//     }
// 
//     inline uint32_t get_bufferdatasize(const BaseWorkItem* p_wkr)
//     {
//         return get_bufferdatasize(*p_wkr);
//     }

    inline shared_buffer<BYTE> get_buffer(const BaseWorkItem& ref)
    {
        return ref.Buffer;
    }
    
    inline shared_buffer<BYTE> get_buffer(const BaseWorkItem* p_wkr)
    {
        return get_buffer(*p_wkr);
    }

//     inline uint32_t get_buffersize(BaseWorkItem& ref)
//     {
//         return ref.BufferSize;
//     }
// 
//     inline uint32_t get_buffersize(BaseWorkItem* p_wkr)
//     {
//         return get_buffersize(*p_wkr);
//     }


//     inline void set_bufferdatasize(BaseWorkItem& ref, const uint32_t val)
//     {
//         ref.BufferDataSize = val;
//     }
// 
//     inline void set_bufferdatasize(BaseWorkItem* p_wkr, const uint32_t val)
//     {
//         set_bufferdatasize(*p_wkr,val);
//     }


    inline uint32_t get_workitemtype(const BaseWorkItem& ref)
    {
        return ref.WorkItemType;
    }

    inline uint32_t get_workitemtype(const BaseWorkItem* p_wkr)
    {
        return get_workitemtype(*p_wkr);
    }

    inline void set_workitemtype(BaseWorkItem& ref, const uint32_t work_item_type)
    {
        ref.WorkItemType = work_item_type;
    }

    inline void set_workitemtype(BaseWorkItem* p_wkr, const uint32_t work_item_type)
    {
        return set_workitemtype(*p_wkr,work_item_type);
    }


    inline uint32_t get_workitemsubtype(const BaseWorkItem& ref)
    {
        return ref.WorkItemSubType;
    }

    inline uint32_t get_workitemsubtype(const BaseWorkItem* p_wkr)
    {
        return get_workitemsubtype(*p_wkr);
    }

    inline void set_workitemsubtype( BaseWorkItem& ref, const uint32_t work_item_subtype )
    {
        ref.WorkItemSubType = work_item_subtype;
    }

    inline void set_workitemsubtype( BaseWorkItem* p_wkr, const uint32_t work_item_subtype )
    {
        return set_workitemsubtype(*p_wkr,work_item_subtype);
    }

    

    
//////////////////////////////////////////////////////////////////////////
// Control Shims
    inline void     reset_buffer(BaseWorkItem& ref)
    {
        shared_buffer<BYTE> ResetBuffer;
        ref.Buffer = ResetBuffer;
    }

    inline void     reset_buffer(BaseWorkItem* p_wkr)
    {
        reset_buffer(*p_wkr);
    }

    inline void change_buffer(BaseWorkItem& ref, const shared_buffer<BYTE>&  buffer)
    {
        ref.Buffer = buffer;
    }
    inline void change_buffer(BaseWorkItem* p_wrk, const shared_buffer<BYTE>&  buffer)
    {
        change_buffer(*p_wrk,buffer);
    }

//     inline void change_activity(BaseWorkItem& ref, BaseWorkItem::EActivityID activity)
//     {
//         ref.ActivityID = activity;
//     }
// 
//     inline void change_activity(BaseWorkItem* p_wrk, BaseWorkItem::EActivityID activity)
//     {
//         change_activity(*p_wrk,activity);
//     }

    inline void set_activity_start(BaseWorkItem& ref)
    {
        ref.ActivityID = BaseWorkItem::actvStart;
    }

    inline void set_activity_start(BaseWorkItem* p_wrk)
    {
        set_activity_start(*p_wrk);
    }

    inline void set_activity_stop(BaseWorkItem& ref)
    {
        ref.ActivityID = BaseWorkItem::actvEnd;
    }

    inline void set_activity_stop(BaseWorkItem* p_wrk)
    {
        set_activity_stop(*p_wrk);
    }


    inline void set_activity_unique(BaseWorkItem& ref)
    {
        ref.ActivityID = BaseWorkItem::actvStartEnd;
    }

    inline void set_activity_unique(BaseWorkItem* p_wrk)
    {
        set_activity_stop(*p_wrk);
    }

}}; //END Namespace