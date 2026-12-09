
#pragma once

#include "HamRTime/Collections/Array.h"
#include <optional>

namespace HamJet::RTE
{
    class ProcessRunner
    {
    public:
        ProcessRunner( const char* path ) :
            _path( path ),
            _pid()
        {}

        // Start the specified process if it is not already running. Otherwise do nothing.
        void Start( const Collections::Array<const char*>& args );

        // Returns true if the process is running.
        bool IsRunning();

        // Should be called periodically. If the process has been stopped then this will read the exit status and clean up the "zombie" process.
        void Tick();

        // Returns the path to the program to be run.
        const char* Path() const { return _path; }

        // Returns the process ID if the process has been started. The process does not need to be currently running.
        std::optional<int> PID() const { return _pid; }

        // Stop the specified process if it is running. Otherwise do nothing.
        void Stop();

    private:
        static const bool _Trace = true;

        const char* _path;
        std::optional<int> _pid;
    };
}
