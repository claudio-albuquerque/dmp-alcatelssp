
#pragma once

////////////////////////////////////////////////////////////////////////////////
//
// WPP Extensions and Definitions
//
#define WPP_GET_CONTROL_GUID(WPP_INDEX)  *WPP_GLOBAL_Control[WPP_INDEX].Registration.ControlGuid; // = WPP_CB[0].;

#define WPP_FRAMEWORK_CONTROL_GUIDS(WPP_GUID) WPP_DEFINE_CONTROL_GUID(TraceLogger,WPP_GUID, \
    WPP_DEFINE_BIT(TracePrivate)        \
    WPP_DEFINE_BIT(TraceFunction)       \
    WPP_DEFINE_BIT(TraceEvent)          \
    WPP_DEFINE_BIT(FrameworkFatal)      \
    WPP_DEFINE_BIT(FrameworkError)      \
    WPP_DEFINE_BIT(FrameworkWarn)       \
    WPP_DEFINE_BIT(FrameworkInfo)       \
    WPP_DEFINE_BIT(FrameworkDebug)      \
    WPP_DEFINE_BIT(LogFatal)            \
    WPP_DEFINE_BIT(LogError)            \
    WPP_DEFINE_BIT(LogWarn)             \
    WPP_DEFINE_BIT(LogInfo)             \
    WPP_DEFINE_BIT(LogDebug)            \
    )


#define WPP_LEVEL_EVENT_LOGGER (lvl, event)   WPP_LEVEL_LOGGER(event)
#define WPP_LEVEL_EVENT_ENABLED(lvl, event)   (WPP_LEVEL_ENABLED(event) && WPP_CONTROL(WPP_BIT_ ##event).Level >= lvl)

// begin_wpp config
// FuncEntry();
// FuncExit();
// USESUFFIX(FuncEntry, " Entry to %!FUNC!");
// USESUFFIX(FuncExit, " Exit from %!FUNC!");
// end_wpp


// Map the null flags used by Entry/Exit to a function called FuncTrace
#define WPP__ENABLED() WPP_LEVEL_ENABLED(FunctionTrace)
#define WPP__LOGGER() WPP_LEVEL_LOGGER(FunctionTrace)


/*

Remarks:
 If compiling in a DLL should #define WPP_DLL


Format string Description:

%!WSTR!             Wide String
%s                  ANSI String

----------- General use  
%!bool!             Displays TRUE or FALSE 
%!irql!             Displays the name of the current IRQL. 
%!sid!              Represents a pointer to Security Identifier (pSID). Displays the SID. 
%!SRB!              Represents a pointer to SCSI request block. Displays the block content. 
%!SENSEDATA!        Represents a pointer to SCSI SENSE_DATA. Displays the sense data. 

----------- GUIDs  
%!GUID!             Represents a pointer to a GUID (pGUID). Displays the GUID that is pointed to. 

%!CLSID!            Class ID. Represents a pointer to a class ID GUID. Displays the string associated with the GUID. 
                    WPP locates the string in the registry when it formats the trace messages. 

%!IID!              Interface ID. Represents a pointer to an interface ID GUID. Displays the string associated with the GUID. 
                    WPP locates the string in the registry when it formats the trace messages. 

%!LIBID!            Type library. Represents the GUID of a COM type library. Displays the string associated with the GUID. 
                    WPP locates the string in the registry when it formats the trace messages. 

----------- Time  
%!delta!            Displays the difference between two time values, in milliseconds. It is a LONGLONG value that is displayed in day~h:m:s format. 

%!WAITTIME!         Displays the time spent waiting for something to be completed, in milliseconds. It is a LONGLONG value that is displayed in day~h:m:s format.
                    Designed to be used with %!due!.

%!due!              Displays the time that something is due to be completed, in milliseconds. 
                    It is a LONGLONG value that is displayed in day~h:m:s format. Designed to be used with %!WAITTIME!.


%!TIMESTAMP!        Displays the value of system time at a particular moment. These are LARGE_INTEGER values that are displayed in SYSTEMTIME format.
%!datetime!         You can use these variables to represent different time values in your program and to distinguish among them.
%!time!


----------- Return codes  
%!NTSTATUS!         Represents a status value and displays the string associated with the status code. 
%!WINERROR!         Represents a Windows error code and displays the string associated with the error. 
%!HRESULT!          Represents an error or warning and displays the code in HRESULT format. 
Check if works:
%!NTerror!          Represents a Windows error and displays the error message string.  

Network  
%!IPADDR!           Represents a pointer to an IP address. Displays the IP address. 
%!IPV6ADDR!         Represents a pointer to an IPV6 address. Displays the IPV6 address. 
%!MACADDR!          Represents a pointer to a MAC address. Displays the MAC address. 
%!PORT!             Displays a port number. 
%!NETEVENT!         Displays a network event. 


*/