
#include "HamRTime/ProcessRunner.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <sys/prctl.h>

using namespace HamJet::RTE::Diagnostics;

void HamJet::RTE::ProcessRunner::Start( const Collections::Array<const char*>& args )
{
    constexpr int argMax = 10;
    if ( args.Capacity() > argMax )
    {
        _DEBUG_ASSERT_( false );
        Trace::WriteLineIf( _Trace, "%s:%s Error: argument count exceeds maximum", __FILE__, __FUNCTION__ );
        return;
    }

    if ( !IsRunning() )
    {
        pid_t pid = fork();
        if ( pid == 0 )
        {
            // This is the child process

            // Set the process group ID to match the PID. Then we can kill the group, (including children) at once.
            setpgid(0, 0);

            // Send the TERM signal to this process when the parent dies.
            prctl(PR_SET_PDEATHSIG, SIGTERM);

            // copy arguments into a suitable array, with a nullptr terminator.
            char* argv[argMax + 1] = {};
            for ( uint32_t i = 0; i < args.Capacity(); i++ )
            {
                // Cast away the string's constness because the execv signature predates const! It doesn't actually
                // modify its arguments.
                argv[i] = const_cast<char*>( args.Item(i) );
            }
            argv[args.Capacity()] = nullptr;

            if ( _Trace )
            {
                Trace::Print( "%s:%s exec: %s ", __FILE__, __FUNCTION__, _path );
                for ( const auto* arg : args )
                {
                    Trace::Print( "%s ", arg );
                }
                Trace::WriteLine( "" );
            }

            // exec the new program, will only return on error
            int status = execv( _path, argv );
            Trace::WriteLine( "%s:%s Error, failed to exec %s with code %d", __FILE__, __FUNCTION__, _path, status );
            // exit the forked process immediately
            _exit( status );
        }
        else if ( pid > 0 )
        {
            // the parent process
            Trace::WriteLineIf( _Trace, "%s:%s Process pid:%d started", __FILE__, __FUNCTION__, pid );
            _pid = pid;
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s:%s fork failed with code %d", __FILE__, __FUNCTION__, pid );
        }
    }
    // else - already running
}

bool HamJet::RTE::ProcessRunner::IsRunning()
{
    if ( _pid.has_value() )
    {
        // pass nullptr for the status argument as we don't need to know why the process exited.
        pid_t pid = waitpid( _pid.value(), nullptr, WNOHANG );
        if ( pid == _pid.value() )
        {
            // process has exited
            // PENDING: Do we want to print the exit reason? stopped, signalled, traced, etc?
            Trace::WriteLineIf( _Trace, "%s:%s Process pid:%d exited", __FILE__, __FUNCTION__, _pid.value() );
            _pid = {};
            return false;
        }
        // else - not yet exited, or the call to waitpid was interrupted
        return true;
    }
    // else - no PID, the process has never been started.
    return false;
}

void HamJet::RTE::ProcessRunner::Tick()
{
    // On Tick we simply call IsRunning, which will call waitpid() on the running process, cleaning up the "zombie" process.
    IsRunning();
}

void HamJet::RTE::ProcessRunner::Stop()
{
    if ( IsRunning() )
    {
        // Send the kill signal to the child's process group, by specifying -pid as the argument.
        // Note: we still need to wait on the process to read its exit status which we can do by calling IsRunning().
        int pgid_arg = -_pid.value();
        Trace::WriteLineIf( _Trace, "%s:%s Sending kill signal to pgid:%d", __FILE__, __FUNCTION__, pgid_arg );

        int err = kill( pgid_arg, SIGTERM );
        if ( err != 0 )
        {
            Trace::WriteLineIf( _Trace, "%s:%s Error %d while sending term signal", __FILE__, __FUNCTION__, err );
        }
    }
}
