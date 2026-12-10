/// Controls an external process running in a console window
///
/// @file   ConsoleRunner.cpp
/// @date   12/6/2019
///
#include <stdio.h>
#include <functional>

#include "HJConsoleApp/Configuration.h"

#include "ConsoleRunner.h"

#pragma comment(lib, "Ws2_32.lib")

namespace HamJet {
namespace Runner
{

    ConsoleRunner::ConsoleRunner()
    {
        // Initialize Winsock
        WSADATA wsaData;
        int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
        if (iResult != NO_ERROR)
        {
            return;
        }

        _environment[0] = '\0';
        memcpy(_launchPipeName, Configuration::Get(NULL, "p", NULL, ""), CommandParser::MaxPipeNameLength);

        printf("Pipes: '%s'\n", _launchPipeName);
        const char* windowTitle = Configuration::Get(NULL, "windowtitle", NULL, "");

        // Convert logFileName to wchar_t*
        size_t titleLen = strlen(windowTitle) + 1;
        wchar_t * windowTitleString = new wchar_t[titleLen];

        // Convert char* string to a wchar_t* string.
        size_t convertedChars = 0;
        mbstowcs_s(&convertedChars, windowTitleString, titleLen, windowTitle, _TRUNCATE);

        SetConsoleTitle(windowTitleString);

        _parser = CommandParser();

        _pchild = new ConsoleChild(&_parser);

        std::function<void(Command*)> commandHandler = std::bind(&ConsoleRunner::ProcessCommand, this, std::placeholders::_1);

        _parser.Start(_launchPipeName, commandHandler);
    }

    void ConsoleRunner::ProcessCommand( Command* pcmd )
    {
        int error = 0;
        switch (pcmd->Verb)
        {
            case Commands::COMMAND_SET:
                printf( "ENVSTRING: [%s]", pcmd->Arg );
                error = SetChildEnvironment(pcmd->Arg);
                break;

            case Commands::COMMAND_RUN:
                error = StartChild(pcmd->Arg);
                break;

            case (Commands::COMMAND_STOP) :
                error = StopChild();
                break;

            case (Commands::COMMAND_SHOW) :
                error = ShowChild();
                break;

            case (Commands::COMMAND_HIDE) :
                error = HideChild();
                break;

            default:
                error = 0;
                break;
        }
        _parser.Send( &pcmd->Verb, error );
    }

    int ConsoleRunner::StartChild( char* pargs )
    {
        return _pchild->Start(pargs, _environment);
    }

    int ConsoleRunner::StopChild()
    {
        return _pchild->Stop();;
    }

    int ConsoleRunner::SetChildEnvironment( char* pargs )
    {
        memcpy_s(_environment, Command::MaxArgLength, pargs, strlen(pargs));

        _environment[strlen(pargs)] = '\0';
        return 0;
    }

    // GUI runners only
    int ConsoleRunner::ShowChild( void )
    {
        return _pchild->Show();
    }

    int ConsoleRunner::HideChild( void )
    {
        return _pchild->Hide();
    }

}
}