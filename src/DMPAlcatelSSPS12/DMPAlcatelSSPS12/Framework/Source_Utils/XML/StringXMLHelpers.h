

#pragma once



namespace FrameworkUtils { namespace StringXMLHelpers {



    //////////////////////////////////////////////////////////////////////////
    //
    // ScopedXMLElement - Builds an XML Attribute, ex: BaseName_Name="Value"
    //
    template<   class _TStore,          // Class Type where to Store the XML    [ must implement operator+=(TCHAR)      ]
                class _TTagName,        // Class Type that stores the XML Tag   [ passed in the operator+=(_TTagName)   ]
                bool  _TTagOpenened     // boolean value that instructs to leave the element Tag opened or not
    >
    class ScopedXMLElement
    {
    private:
        _TStore         m_refStore;
        _TTagName       m_refTag;

    public:
        ScopedXMLElement(const _TStore& store, const _TTagName& tag_name): 
            m_refStore(store), 
            m_refTag(tag_name)
        {
            m_refStore+=_T('<');
            m_refStore+=m_refTag;

            if ( _TTagOpenened == false) 
                m_refStore+=_T('>');
            else 
                m_refStore+=_T(' ');
        }

        ~ScopedXMLElement()
        {
            if ( _TTagOpenened == true) m_refStore+=_T('>');
            m_refStore+=_T("</");
            m_refStore+=m_refTag;            
            m_refStore+=_T('>');    
        }
    };

    

    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: BaseName_Name="Value"
    //
    template <class Store, class BaseName, class Name, class Value>
    inline void XMLAttribute(Store& refStore, BaseName& refBaseName, Name& refName, Value& refValue)
    {
        refStore+=refBaseName;
        refStore+=_T('_');
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue;
        refStore+=_T("\" ");
    }


    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: BaseName_Name="Value"
    //
    // Note: Values not passed by reference, to allow simpler integration with GetHexBCDChar
    //
    template <class Store, class BaseName, class Name, class Value>
    inline void XMLAttribute(Store& refStore, BaseName& refBaseName, Name& refName, Value refValue)
    {
        refStore+=refBaseName;
        refStore+=_T('_');
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue;
        refStore+=_T("\" ");
    }

    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: BaseName_Name="Value0Value1"
    //
    template <class Store, class BaseName, class Name, class Value>
    inline void XMLAttribute(Store& refStore, BaseName& refBaseName, Name& refName, Value& refValue0,Value& refValue1)
    {
        refStore+=refBaseName;
        refStore+=_T('_');
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue0;
        refStore+=refValue1;
        refStore+=_T("\" ");
    }

    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: BaseName_Name="Value0Value1"
    //
    // Note: Values not passed by reference, to allow simpler integration with GetHexBCDChar
    //
    template <class Store, class BaseName, class Name, class Value>
    inline void XMLAttribute(Store& refStore, BaseName& refBaseName, Name& refName, Value refValue0,Value refValue1)
    {
        refStore+=refBaseName;
        refStore+=_T('_');
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue0;
        refStore+=refValue1;
        refStore+=_T("\" ");
    }

    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute_Get - Builds an XML Attribute, ex: BaseName_Name="Value"
    //
    // Note: Values is obtained by calling the method Value.Get(Store& ) 
    //
    template <class Store, class BaseName, class Name, class Value>
    inline void XMLAttribute_Get(Store& refStore, BaseName& refBaseName, Name& refName, Value& refValue)
    {
        refStore+=refBaseName;
        refStore+=_T('_');
        refStore+=refName;
        //refName.Get(refStore);
        refStore+=_T("=\"");
        refValue.Get(refStore);
        refStore+=_T("\" ");
    }

    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: Name="Value"
    //
    //
    template <class Store, class Name, class Value>
    inline void XMLAttribute(Store& refStore, Name& refName, Value& refValue)
    {        
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue;
        refStore+=_T("\" ");
    }

    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: Name="Value"
    //
    // Note: Values not passed by referente, to allow simpler integration with GetHexBCDChar
    //
    template <class Store, class Name, class Value>
    inline void XMLAttribute(Store& refStore, Name& refName, Value refValue)
    {        
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue;
        refStore+=_T("\" ");
    }
    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: Name="Value0Value1"
    //    
    //
    template <class Store, class Name, class Value>
    inline void XMLAttribute(Store& refStore, Name& refName, Value &refValue0, Value &refValue1)
    {        
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue0;
        refStore+=refValue1;
        refStore+=_T("\" ");
    }
    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: Name="Value"
    //
    // Note: Values not passed by referente, to allow simpler integration with GetHexBCDChar
    //
    template <class Store, class Name, class Value>
    inline void XMLAttribute(Store& refStore, Name& refName, Value refValue0, Value refValue1)
    {        
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue0;
        refStore+=refValue1;
        refStore+=_T("\" ");
    }

    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: Name="Value"
    //
    // Note: Values not passed by referente, to allow simpler integration with GetHexBCDChar
    //
    template <class Store, class Name, class Value>
    inline void XMLAttribute(Store& refStore, Name& refName, Value refValue0, Value refValue1, Value refValue2)
    {        
        refStore+=refName;
        refStore+=_T("=\"");
        refStore+=refValue0;
        refStore+=refValue1;
        refStore+=refValue2;
        refStore+=_T("\" ");
    }

    //////////////////////////////////////////////////////////////////////////
    //
    // XMLAttribute - Builds an XML Attribute, ex: Name="Value"
    //
    // Note: Values is obtained by calling the method Value.Get(Store& ) 
    //
    template <class Store, class Name, class Value>
    inline void XMLAttribute_Get(Store& refStore, Name& refName, Value& refValue)
    {        
        refStore+=refName;
        refStore+=_T("=\"");
        refValue.Get(refStore);
        refStore+=_T("\" ");
    }


/*
    template <TCHAR const* _TBaseName>
    struct TXMLAttribute
    {

        template <class Store, class Name, class Value>
        inline void Build(Store& refStore,Name& refName, Value& refValue)
        {
            refStore+=_TBaseName;
            refStore+=_T('_');
            refStore+=refName;
            refStore+=_T("=\"");
            refStore+=refValue;
            refStore+=_T("\" ");
        }

        template <class Store, class Name, class Value>
        inline void Build(Store& refStore,Name& refName, Value refValue)
        {
            refStore+=_TBaseName;
            refStore+=_T('_');
            refStore+=refName;
            refStore+=_T("=\"");
            refStore+=refValue;
            refStore+=_T("\" ");
        }

        template <class Store, class Name, class Value>
        inline void Build_Get(Store& refStore,Name& refName, Value& refValue)
        {
            refStore+=_TBaseName;
            refStore+=_T('_');
            refStore+=refName;
            refStore+=_T("=\"");
            refValue.Get(refStore);
            refStore+=_T("\" ");
        }

        template <class Store, class Value>
        inline void Build_Get(Store& refStore,Value& refValue)
        {
            refStore+=_TBaseName;           
            refStore+=_T("=\"");
            refValue.Get(refStore);
            refStore+=_T("\" ");
        }
    };

*/
}}