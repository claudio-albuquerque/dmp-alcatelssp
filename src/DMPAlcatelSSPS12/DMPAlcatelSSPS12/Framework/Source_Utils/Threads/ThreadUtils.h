/****************************************************************************
|*
|* Thread Utilities.
|* 
|* Copyright (C) 2007  Synapse. All rights reserved.
|* 
|* This program is free software; you can redistribute it and/or
|* modify it under the terms of the GNU General Public License
|* as published by the Free Software Foundation; either version 2
|* of the License, or (at your option) any later version.
|* 
|* This program is distributed in the hope that it will be useful,
|* but WITHOUT ANY WARRANTY; without even the implied warranty of
|* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
|* GNU General Public License for more details.
|* 
|* You should have received a copy of the GNU General Public License
|* along with this program; if not, write to the Free Software
|* Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
|* 
|* 
|* Module: Thread.h
|*
|* Description:
|*
|*	Create Thread Helper.
|*
|*
|* When         Who     Pos.    What
|*
****************************************************************************/

#pragma  once


#pragma warning( push )
#pragma warning( disable : 6312 6322 6031)

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif



namespace FrameworkUtils {   namespace Threads {


//******************************************************************************
//FUNCTION  InitializeThreadMsgQueue
/*!
 \brief     Initialize a Thread Message Queue
 
 \return    None.
 
 \note      None
 
 \author    claudio.albuquerque
 \date      03/23/2007 16:50:33
*/
//******************************************************************************
    static void InitializeThreadMsgQueue(void)
    {
        MSG msg;
        PeekMessage(&msg, NULL, WM_USER, WM_USER, PM_NOREMOVE);
    }

    

//******************************************************************************
//FUNCTION  SetThreadName
/*!
 \brief     Set the Thread Name
 
 \param     lpstr_name  -  Thread Name
 \param     dw_thread_id - Thread ID
 
 
 \return    static bool - true if successful, false otherwise
 
 \note      None
 
 \author    claudio.albuquerque
 \date      03/23/2007 16:50:55
*/
//******************************************************************************
    static bool SetThreadName(LPCTSTR lpstr_name, DWORD dw_thread_id)
    {
        typedef struct tagTHREADNAME_INFO
        {
            DWORD dwType;  // must be 0x1000
            LPCSTR szName; // pointer to name (in user addr space)
            DWORD dwThreadID; // thread ID (-1=caller thread)
            DWORD dwFlags; // reserved for future use, must be zero
        } THREADNAME_INFO;

        if (lpstr_name == NULL)
        {
            return false;
        }
        // the ANSI value for thread name
        char* pszThreadName = NULL;
        int nOutBufferLen = (int)_tcslen(lpstr_name) + 1;
        pszThreadName = new char[nOutBufferLen];
        if (pszThreadName == NULL)
        {
            RUNTIME_ASSERT(false);
            return false;
        }
#ifdef _UNICODE
        if (WideCharToMultiByte(CP_ACP, 0, lpstr_name, -1, pszThreadName, nOutBufferLen, NULL, NULL) == 0)
        {
            delete[] pszThreadName;
            pszThreadName = NULL;
            return false;
        }
#else // _UNICODE not defined
        strcpy(pszThreadName, lpstr_name);
#endif
        THREADNAME_INFO info;
        info.dwType = 0x1000;
        info.szName = pszThreadName;
        info.dwThreadID = dw_thread_id;
        info.dwFlags = 0;
        __try
        {
            RaiseException(0x406D1388, 0, sizeof(info)/sizeof(DWORD), (ULONG_PTR*)&info);
        }
        __except (EXCEPTION_CONTINUE_EXECUTION)
        {
        }

        delete[] pszThreadName;
        pszThreadName = NULL;

        return true;
    }



}}; //END Namespace



#pragma warning( pop)
