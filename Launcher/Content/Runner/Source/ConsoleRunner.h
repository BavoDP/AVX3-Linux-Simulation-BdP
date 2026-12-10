#pragma once

#include "CommandParser.h"
#include "ConsoleChild.h"

#include <windows.h>

namespace HamJet {
namespace Runner
{
    class ConsoleRunner
    {
    public:
        ConsoleRunner();
        void ProcessCommand(Command* pcmd);
        void Loop();

        static const unsigned int MaxChildLength = 100 + Command::MaxArgLength;

    private:
        int StartChild(char* pargs);
        int StopChild();
        int SetChildEnvironment(char* pargs);

        // GUI runners only
        int ShowChild(void);
        int HideChild(void);

        //bool _guiRunner;
        char _environment[Command::MaxArgLength];
        char _launchPipeName[CommandParser::MaxPipeNameLength];

        CommandParser _parser;
        Child* _pchild;
    };
}
}
