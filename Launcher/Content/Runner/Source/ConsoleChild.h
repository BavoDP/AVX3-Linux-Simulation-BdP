
#include <Windows.h>

#include "CommandParser.h"

#pragma once

namespace HamJet {
namespace Runner
{
    class Child
    {
    public:
        Child() = default;
        ~Child() = default;

        DWORD Monitor();
        virtual int Start(char* appName, char* environment) = 0;
        virtual int Stop() = 0;
        virtual int Show() = 0;
        virtual int Hide() = 0;

    protected:
        static const int _EnvironmentBufferSize = 4096;
        static const int _MaxCommandLineLength = 500;

        bool _started = false;

        HANDLE _childProcess = nullptr;
        HANDLE _childReaderThread = nullptr;
        HANDLE _childMonitorThread = nullptr;
        CommandParser* _errorChannel = nullptr;

        char* _appName;
        char* _environment;

        uint8_t _restartCount;
        static const uint8_t _MaximumRestarts = 3;
    };

    class ConsoleChild : public Child
    {
    public:
        ConsoleChild(CommandParser* parser);
        ~ConsoleChild();
        int Start(char* appName, char* environment);
        int Stop();
        int ReadFromPipe();
        // Don't want to show or hide a console child
        // we've already taken its output for ourselves.
        int Show() { return 1; };
        int Hide() { return 1; };

    private:
        HANDLE _childStdinRd = nullptr;
        HANDLE _childStdinWr = nullptr;
        HANDLE _childStdoutRd = nullptr;
        HANDLE _childStdoutWr = nullptr;
    };

}
}