

#pragma once

#pragma pack (push) //Store pack
#pragma pack (1)



#include "Source_Utils/OLEDB/FastRowsetDBMapping.h"

namespace FrameworkDMP { namespace CDR { namespace GenericDB {



    typedef struct CDBHeader
    {
        INT64           FileID;
        INT             CDRID;
        INT             LinkedID; 

        BEGIN_SUB_DB_MAPPING(CDBHeader)
            COLUMN_DB_MAP(FileID)            
            COLUMN_DB_MAP(CDRID)
            COLUMN_DB_MAP(LinkedID)
        END_SUB_DB_MAPPING

    } *PCDBHeader;


    struct DBPhoneNumber
    {
        TCHAR                       tchNumber[32];

        BEGIN_SUB_DB_MAPPING(DBPhoneNumber)
            COLUMN_DB_MAP(tchNumber)
        END_SUB_DB_MAPPING

    };


    struct DBPhoneNumberClassified: public DBPhoneNumber
    {  
        INT                 nWorldNumberingPlanID;
        TCHAR               tchPhoneCC [6+1];
        TCHAR               tchPhoneNDC[6+1];
        TCHAR               tchOrigDest[6+1];

        BEGIN_SUB_DB_MAPPING(DBPhoneNumberClassified)
            GET_BASECLASS_SUB_DB_MAPPING(DBPhoneNumber)
            COLUMN_DB_MAP(nWorldNumberingPlanID)
            COLUMN_DB_MAP(tchPhoneCC)
            COLUMN_DB_MAP(tchPhoneNDC)
            COLUMN_DB_MAP(tchOrigDest)
        END_SUB_DB_MAPPING

    };


    struct DBDateTimeClassified 
    {
        DBTIMESTAMP           dt;
        TCHAR                 tchTipoDia[2+1]; 

        BEGIN_SUB_DB_MAPPING(DBDateTimeClassified)                
            COLUMN_DB_MAP(dt)
            COLUMN_DB_MAP(tchTipoDia)
        END_SUB_DB_MAPPING

    };

}}}; //END NAMESPACE

#pragma pack (pop)
