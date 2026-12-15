using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Xml.Serialization;
using HamJet.Models.Simulation;
using LauncherLinux;

const string Usage = """
    LauncherLinux - starts/stops the Linux simulators and emulators described by a SimGroups XML file

    Usage:
      LauncherLinux list   <config.xml> [filters] [--env "K=V ..."]    show what would be started
      LauncherLinux start  <config.xml> [filters] [options]            start and supervise (Ctrl+C stops everything)
      LauncherLinux stop                                                stop a running 'start'
      LauncherLinux status                                              show what a running 'start' is running

    Filters (values of one kind are ORed, different kinds are ANDed):
      --group <name|A/B>   programs under a group with this name (or chain of groups)
      --tag <tag>          programs whose own or any ancestor group's tags contain <tag>
      --type <type>        NodeApp, HWEmulator, BusEmulator or DevTool

    Options:
      --env "K=V K2=V2"    user environment, overrides group environments (used for %%K%% substitution)
      --base-dir <dir>     directory relative executables are resolved against (default: current directory)
      --log-dir <dir>      write each program's output to <dir>/<name>.log instead of this console
      --no-delay           don't wait between starting programs
    """;

if ( args.Length == 0 || args[0] is "-h" or "--help" or "help" )
{
    Console.WriteLine( Usage );
    return args.Length == 0 ? 1 : 0;
}

if (!System.Diagnostics.Debugger.IsAttached)
{
    if (!RuntimeInformation.IsOSPlatform(OSPlatform.Linux))
    {
        Console.Error.WriteLine("LauncherLinux only supports Linux.");
        return 1;
    }
}

try
{
    Console.WriteLine("LauncherLinux starting...");
    return args[0] switch
    {
        "list" => Commands.Run( args[1..], dryRun: true ),
        "start" => Commands.Run( args[1..], dryRun: false ),
        "stop" => Commands.Stop(),
        "status" => Commands.Status(),
        _ => Fail( $"Unknown command '{args[0]}'.\n\n{Usage}" )
    };
}
catch ( Exception exception ) when ( exception is ArgumentException or FileNotFoundException or InvalidOperationException )
{
    return Fail( exception.Message );
}

static int Fail( string message )
{
    Console.Error.WriteLine( message );
    return 1;
}

static class Commands
{
    public static int Run( string[] args, bool dryRun )
    {
        string? pathXml = "Launcher-Paths.xml";
        string? config = null;
        string userEnvironment = string.Empty;
        string baseDirectory = Directory.GetCurrentDirectory();
        string? logDirectory = null;
        bool useDelays = true;
        var selection = new Selection();

        for ( int i = 0; i < args.Length; i++ )
        {
            string Value() => i + 1 < args.Length ? args[++i] : throw new ArgumentException( $"Missing value for {args[i]}" );

            switch ( args[i] )
            {
                case "--group": selection.Groups.Add( Value() ); break;
                case "--tag": selection.Tags.Add( Value() ); break;
                case "--type":
                    string type = Value();
                    if ( !Enum.TryParse( type, ignoreCase: true, out ProgramType parsed ) || parsed == ProgramType.Invalid )
                    {
                        throw new ArgumentException( $"Unknown program type '{type}'" );
                    }
                    selection.Types.Add( parsed );
                    break;
                case "--env": userEnvironment += " " + Value(); break;
                case "--base-dir": baseDirectory = Path.GetFullPath( Value() ); break;
                case "--log-dir": logDirectory = Path.GetFullPath( Value() ); break;
                case "--no-delay": useDelays = false; break;
                default:
                    if ( args[i].StartsWith( "--" ) || config != null )
                    {
                        throw new ArgumentException( $"Unexpected argument '{args[i]}'" );
                    }
                    config = args[i];
                    break;
            }
        }

        List<PlannedProgram> paths = LaunchPlan.Build(Load(pathXml), selection, userEnvironment, baseDirectory);
        if (paths.Count == 0)
        {
            Console.Error.WriteLine("Launcher-Paths.xml not found");
            return 1;
        }

        if ( config == null )
        {
            throw new ArgumentException( "No config file specified" );
        }

        List<PlannedProgram> plan = LaunchPlan.Build(Load(config), selection, userEnvironment, baseDirectory);
        if (plan.Count == 0)
        {
            Console.Error.WriteLine("Nothing to start: no programs match.");
            return 1;
        }

        if ( dryRun )
        {
            foreach ( PlannedProgram program in plan )
            {
                Console.WriteLine( $"{program.Type,-11} {program.FullName}\n            {program.CommandLine}" );
            }
            Console.WriteLine( $"{plan.Count} program(s)" );
            return 0;
        }

        return Start( config, plan, baseDirectory, logDirectory, useDelays );
    }

    private static ProgramGroupModel Load( string path )
    {
        if ( !File.Exists( path ) )
        {
            throw new FileNotFoundException( $"Config file not found: {path}" );
        }

        try
        {
            using FileStream file = File.OpenRead( path );
            return (ProgramGroupModel)new XmlSerializer( typeof( ProgramGroupModel ) ).Deserialize( file )!;
        }
        catch ( InvalidOperationException exception )
        {
            throw new InvalidOperationException( $"Unable to parse {path}: {exception.InnerException?.Message ?? exception.Message}" );
        }
    }

    private static int Start( string config, List<PlannedProgram> plan, string baseDirectory, string? logDirectory, bool useDelays )
    {
        if ( LiveState() is { } existing )
        {
            throw new InvalidOperationException( $"A launcher is already running (pid {existing.LauncherPid}, {existing.Config}). Run 'stop' first." );
        }

        using var cancel = new CancellationTokenSource();
        var registrations = new[] { PosixSignal.SIGINT, PosixSignal.SIGTERM, PosixSignal.SIGHUP }
            .Select( signal => PosixSignalRegistration.Create( signal, context =>
            {
                context.Cancel = true;
                cancel.Cancel();
            } ) ).ToList();

        var supervisor = new Supervisor( LauncherSettings.Load(), baseDirectory, logDirectory );
        using Process self = Process.GetCurrentProcess();
        var state = new LauncherState { LauncherPid = self.Id, LauncherStartUtc = self.StartTime.ToUniversalTime(), Config = Path.GetFullPath( config ) };

        try
        {
            state.Save();
            supervisor.StartAll( plan, useDelays, cancel.Token );
            Record( state, supervisor );

            Console.WriteLine( $"{supervisor.AliveCount} program(s) running. Ctrl+C (or 'LauncherLinux stop') stops them all." );

            var reported = new HashSet<int>();
            while ( !cancel.IsCancellationRequested && supervisor.AliveCount > 0 )
            {
                foreach ( var r in supervisor.Running.Where( r => r.Process.HasExited && reported.Add( r.Process.Id ) ) )
                {
                    Console.WriteLine( $"EXITED  {r.Program.FullName} (pid {r.Process.Id}) code {r.Process.ExitCode}" );
                }
                cancel.Token.WaitHandle.WaitOne( 500 );
            }

            if ( supervisor.AliveCount == 0 && !cancel.IsCancellationRequested )
            {
                Console.WriteLine( "All programs have exited." );
            }
        }
        finally
        {
            Console.WriteLine( "Stopping..." );
            supervisor.StopAll();
            LauncherState.Delete();
            registrations.ForEach( r => r.Dispose() );
        }

        return 0;
    }

    private static void Record( LauncherState state, Supervisor supervisor )
    {
        state.Programs = supervisor.Running
            .Where( r => !r.Process.HasExited )
            .Select( r => new LauncherState.Entry( r.Program.FullName, r.Process.Id, r.Process.StartTime.ToUniversalTime() ) )
            .ToList();
        state.Save();
    }

    public static int Stop()
    {
        LauncherState? state = LauncherState.Load();
        if ( state == null )
        {
            Console.WriteLine( "No launcher is running." );
            return 0;
        }

        if ( LauncherState.IsAlive( state.LauncherPid, state.LauncherStartUtc ) )
        {
            Console.WriteLine( $"Stopping launcher (pid {state.LauncherPid})..." );
            Supervisor.Terminate( state.LauncherPid );

            var deadline = DateTime.UtcNow.AddMilliseconds( LauncherSettings.Load().StopTimeoutMs + 5000 );
            while ( LauncherState.IsAlive( state.LauncherPid, state.LauncherStartUtc ) && DateTime.UtcNow < deadline )
            {
                Thread.Sleep( 100 );
            }

            if ( LauncherState.IsAlive( state.LauncherPid, state.LauncherStartUtc ) )
            {
                Console.Error.WriteLine( "Launcher did not stop in time." );
                return 1;
            }
        }

        // The launcher died without cleaning up: stop any programs it left behind
        foreach ( LauncherState.Entry program in state.Programs.Where( p => LauncherState.IsAlive( p.Pid, p.StartUtc ) ) )
        {
            Console.WriteLine( $"Stopping orphan {program.Name} (pid {program.Pid})" );
            Supervisor.Terminate( program.Pid );
        }

        LauncherState.Delete();
        Console.WriteLine( "Stopped." );
        return 0;
    }

    public static int Status()
    {
        LauncherState? state = LiveState();
        if ( state == null )
        {
            Console.WriteLine( "No launcher is running." );
            return 1;
        }

        Console.WriteLine( $"Launcher pid {state.LauncherPid}, config {state.Config}" );
        foreach ( LauncherState.Entry program in state.Programs )
        {
            Console.WriteLine( $"  {( LauncherState.IsAlive( program.Pid, program.StartUtc ) ? "running" : "exited " )}  pid {program.Pid,-7} {program.Name}" );
        }
        return 0;
    }

    private static LauncherState? LiveState()
    {
        LauncherState? state = LauncherState.Load();
        return state != null && LauncherState.IsAlive( state.LauncherPid, state.LauncherStartUtc ) ? state : null;
    }
}
