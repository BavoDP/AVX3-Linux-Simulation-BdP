#include <stdio.h>
#include <strsafe.h>

#include "ConsoleChild.h"

namespace HamJet::Runner
{
    // Constant data - these should match the codes in Win32uPDriver.cpp
    static const int32_t NormalResetReturnCode = 0;
    static const int32_t AbnormalResetReturnCode = 1;
    static const int32_t DontResetReturnCode = 111;

    // Private helper functions
    HWND FindMainWindow(HANDLE process);
    BOOL CALLBACK EnumWindowsCallback(HWND handle, LPARAM lParam);
    BOOL IsMainWindow(HWND handle);
    void DisplayError(LPCTSTR lpszFunction);

    // Threads
    void ChildReader(void * arg)
    {
        // Can only read stdout from Console apps
        ConsoleChild * child = (ConsoleChild *)arg;
        int dead = 0;
        // ReadFromPipe will return 0 if the child is stopped by us
        // and 1 if the child is killed or crashes
        dead = child->ReadFromPipe();

    } // ChildReader

    void ChildMonitor(void* arg)
    {
        Child * child = (Child *)arg;
        // are you still there?
        DWORD exit = child->Monitor();
        printf("\nChild no longer alive, exit code: %u\n", exit);

    } // ChildMonitor

    // Base class
    DWORD Child::Monitor()
    {
        DWORD exitCode = 0;
        do
        {
            GetExitCodeProcess(_childProcess, &exitCode);
            Sleep(1000);
        } while (exitCode == STILL_ACTIVE);
        // if we get here the process has died
        if (_childProcess != NULL)
        {
            CloseHandle(_childProcess);
        }
        bool restart;
        if ( _started == false )
        {
            // The child died because it was told to Stop
            restart = false;
        }
        else
        {
            // The child died unexpectedly
            Stop();

            if ( exitCode == NormalResetReturnCode )
            {
                printf( "\nPerforming restart of Child after normal exit\n" );
                restart = true;
            }
            else if ( exitCode == DontResetReturnCode )
            {
                // The child has indicated it doesn't want to be restarted
                printf( "\nChild demanded no restart\n" );
                restart = false;
                // Pretend it exited normally as far as Launcher is concerned
                exitCode = NormalResetReturnCode;
            }
            else
            {
                // Unknown or AbnormalResetReturnCode
                if ( _restartCount++ < _MaximumRestarts )
                {
                    printf( "\nPerforming restart of Child after crash\n" );
                    restart = true;
                }
                else
                {
                    // The child has crashed too many times
                    printf( "\nChild has crashed too many times, giving up\n" );
                    restart = false;
                    // Mask all Unknown exit codes to this so that Launcher will report the crash correctly
                    exitCode = AbnormalResetReturnCode;
                }
            }
        }
        if ( restart )
        {
            // Restart by giving nullptr as appName and environment, it will re-use the original one
            Start( nullptr, nullptr );
        }
        else
        {
            // Don't restart
            printf( "Sending killed message\n" );
            Commands exitCommand = Commands::COMMAND_APP_DIED;
            _errorChannel->Send( &exitCommand, exitCode );
        }
        return exitCode;
    }

    // ConsoleChild class
    ConsoleChild::ConsoleChild(CommandParser* parser)
    {
        _errorChannel = parser;
        _restartCount = 0;
    }

    ConsoleChild::~ConsoleChild()
    {
        // Stop the child explicitly on Destruction
        // The process will be killed automatically, but may be restarted by the ChildMonitor thread
        // if we don't do this...
        Stop();
    }

    int ConsoleChild::Start(char* appName, char* environment)
    {
        // Set the local store to the ones given, if nullptr it will use the last setting
        // If these are being set, count it as a new run
        if ( appName != nullptr )
        {
            _appName = appName;
            _restartCount = 0;
        }
        if ( environment != nullptr )
        {
            _environment = environment;
            _restartCount = 0;
        }
        if (_started == false)
        {
            // do stuff to start the child
            SECURITY_ATTRIBUTES saAttr;
            // Set the bInheritHandle flag so pipe handles are inherited.
            saAttr.nLength = sizeof(SECURITY_ATTRIBUTES);
            saAttr.bInheritHandle = TRUE;
            saAttr.lpSecurityDescriptor = NULL;
            // Create a pipe for the child process's STDOUT.
            if ( !CreatePipe( &_childStdoutRd, &_childStdoutWr, &saAttr, 1 ) )
            {
                DisplayError( TEXT( "StdoutRd CreatePipe" ) );
            }

            // Ensure the read handle to the pipe for STDOUT is not inherited.
            if ( !SetHandleInformation( _childStdoutRd, HANDLE_FLAG_INHERIT, 0 ) )
            {
                DisplayError( TEXT( "Stdout SetHandleInformation" ) );
            }

            // Create a pipe for the child process's STDIN.
            if ( !CreatePipe( &_childStdinRd, &_childStdinWr, &saAttr, 1 ) )
            {
                DisplayError( TEXT( "Stdin CreatePipe" ) );
            }

            // Ensure the write handle to the pipe for STDIN is not inherited.
            if ( !SetHandleInformation( _childStdinWr, HANDLE_FLAG_INHERIT, 0 ) )
            {
                DisplayError( TEXT( "Stdin SetHandleInformation" ) );
            }

            // convert programName and args to wchar_t*
            size_t appSize = strlen(_appName) + 1;
            size_t envSize = strlen(_environment) + 1;
            wchar_t* appString = new wchar_t[appSize];
            wchar_t* envString = new wchar_t[envSize];
            // Convert char* string to a wchar_t* string.
            size_t convertedChars = 0;
            mbstowcs_s(&convertedChars, appString, appSize, _appName, _TRUNCATE);
            convertedChars = 0;
            mbstowcs_s(&convertedChars, envString, envSize, _environment, _TRUNCATE);
            // Set the text I want to run
            TCHAR szCmdline[_MaxCommandLineLength];
            wsprintf(szCmdline, appString);
            wprintf(TEXT("%s\n"), szCmdline);
            STARTUPINFO siStartInfo;
            BOOL bSuccess = FALSE;
            PROCESS_INFORMATION piProcInfo;

            // Set up members of the PROCESS_INFORMATION structure.
            ZeroMemory(&piProcInfo, sizeof(PROCESS_INFORMATION));

            // Set up members of the STARTUPINFO structure.
            // This structure specifies the STDERR and STDOUT handles for redirection.
            ZeroMemory(&siStartInfo, sizeof(STARTUPINFO));
            siStartInfo.cb = sizeof(STARTUPINFO);
            siStartInfo.hStdError = _childStdoutWr;
            siStartInfo.hStdOutput = _childStdoutWr;
            siStartInfo.dwFlags |= STARTF_USESTDHANDLES;
            wprintf( TEXT("Env:%s\n"), envString );

            // Work out the environment - replace "|" with '\0' and final '\0' with '\0\0'
            char chNewEnv[_EnvironmentBufferSize] = {'\0'};
            int i = 0;
            while (envString[i] != '\0')
            {
                if (envString[i] == '|')
                {
                    chNewEnv[i] = '\0';
                }
                else
                {
                    // PENDING: Is this right? wchar_t is 2 bytes on windows
                    chNewEnv[i] = (char)envString[i];
                }
                i++;
            }
            printf( "NewEnv: " );
            for ( int j = 0; j < i; j++ )
            {
                printf( "[%c]", chNewEnv[i] );
            }
            printf( "\r\n" );

            // PENDING - Current NOT using the NewEnv as throwing away all of the System environment variables breaks Winsock
            // and is generally a weird thing to do as then apps run through Runner behave differently to apps run from terminal
            printf( "NOTE - Currently NOT using the NewEnv as throwing away the parent environment breaks WinSock (and is weird)\r\n" );
            printf( "If you need it, fix Runne/ConsoleChild.cpp to append the NewEnv to the parent environment \r\n" );

            // Create the child process.
            bSuccess = CreateProcess(NULL,
                szCmdline,     // command line
                NULL,          // process security attributes
                NULL,          // primary thread security attributes
                TRUE,          // handles are inherited
                IDLE_PRIORITY_CLASS, // | CREATE_NEW_CONSOLE,             // creation flags
                NULL,          // use parent environment
                NULL,          // use parent's current directory
                &siStartInfo,  // STARTUPINFO pointer
                &piProcInfo);  // receives PROCESS_INFORMATION
            // If an error occurs, exit the application.
            if (!bSuccess)
            {
                DisplayError(TEXT("CreateProcess"));
                return 1;
            }
            else
            {
                // Close handles to the child process and its primary thread.
                // Some applications might keep these handles to monitor the status
                // of the child process, for example.
                _childProcess = piProcInfo.hProcess;
                CloseHandle(piProcInfo.hThread);
                CloseHandle(_childStdoutWr);
                CloseHandle(_childStdinRd);
                CloseHandle(_childStdinWr);
                _started = true;
                // kick off the child monitor and child reader thread
                unsigned long childMonitorThreadId;
                unsigned long childReaderThreadId;
                _childMonitorThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)&ChildMonitor, this,
                    0, &childMonitorThreadId);
                _childReaderThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)&ChildReader, this,
                    0, &childReaderThreadId);
            }
        }
        return 0;
    }

    int ConsoleChild::Stop()
    {
        if (_started == true)
        {
            // do stuff to stop the child
            _started = false;
            // this will force all ReadFiles in ReadFromPipe() to exit
            CancelSynchronousIo(_childReaderThread);
            return 0;
        }
        return 1;
    }

    int ConsoleChild::ReadFromPipe()
    {
        DWORD dwRead, dwWritten, dwError;
        CHAR chBuf[1];
        BOOL bSuccess = FALSE;
        HANDLE hParentStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
        while (_started == true)
        {
            bSuccess = ReadFile(_childStdoutRd, chBuf, 1, &dwRead, NULL);
            if (!bSuccess || dwRead == 0)
            {
                dwError = GetLastError();
                if (_started == false && dwError == ERROR_OPERATION_ABORTED)
                {
                    // The error is due to a command kicking us out of the read, get out of this loop
                    break;
                }
                else
                {
                    // Some unanticipated error has occurred
                    return 1;
                }
            }
            bSuccess = WriteFile(hParentStdOut, chBuf, dwRead, &dwWritten, NULL);
            if (!bSuccess)
            {
                dwError = GetLastError();
                if (_started == false && dwError == ERROR_OPERATION_ABORTED)
                {
                    // The error is due to a command kicking us out of the read, get out of this loop
                    break;
                }
                else
                {
                    // Some unanticipated error has occurred in writing to stdout
                    return 1;
                }
            }
        }
        // If we've left this loop but haven't returned
        // an error already we've been told to stop
        TerminateProcess(_childProcess, 0);
        return 0;
    }

    // Helper functions
    struct handle_data
    {
        unsigned long process_id;
        HWND best_handle;
    };

    HWND FindMainWindow(HANDLE process)
    {
        handle_data data;
        data.process_id = GetProcessId(process);
        data.best_handle = 0;
        EnumWindows(EnumWindowsCallback, (LPARAM)&data);
        return data.best_handle;
    }

    BOOL CALLBACK EnumWindowsCallback(HWND handle, LPARAM lParam)
    {
        handle_data& data = *(handle_data*)lParam;
        unsigned long process_id = 0;
        GetWindowThreadProcessId(handle, &process_id);
        if (data.process_id != process_id || !IsMainWindow(handle))
        {
            return TRUE;
        }
        data.best_handle = handle;
        return FALSE;
    }

    BOOL IsMainWindow(HWND handle)
    {
        return GetWindow(handle, GW_OWNER) == (HWND)0 && IsWindowVisible(handle);
    }

    // Format a readable error message, display a message box,
    // and exit from the application.
    void DisplayError(LPCTSTR lpszFunction)
    {
        LPVOID lpMsgBuf;
        LPVOID lpDisplayBuf;
        DWORD dw = GetLastError();

        FormatMessage(
            FORMAT_MESSAGE_ALLOCATE_BUFFER |
            FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
            NULL,
            dw,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (LPTSTR)&lpMsgBuf,
            0, NULL);

        lpDisplayBuf = (LPVOID)LocalAlloc(LMEM_ZEROINIT,
            (lstrlen((LPCTSTR)lpMsgBuf) + lstrlen(lpszFunction) + 40)*sizeof(TCHAR));
        StringCchPrintf((LPTSTR)lpDisplayBuf,
            LocalSize(lpDisplayBuf) / sizeof(TCHAR),
            TEXT("%s failed with error %d: %s"), lpszFunction, dw, lpMsgBuf);
        MessageBox(NULL, (LPCTSTR)lpDisplayBuf, TEXT("Error"), MB_OK);

        LocalFree(lpMsgBuf);
        LocalFree(lpDisplayBuf);
    }
}