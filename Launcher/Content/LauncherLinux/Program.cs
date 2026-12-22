using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Xml.Serialization;
using HamJet.Models.Simulation;
using LauncherLinux;
using System.Xml.Linq;

const string Usage = """
    LauncherLinux - starts/stops the Linux simulators and emulators described by a Vessel XML file

    Usage:
      LauncherLinux list   <vessel.xml>    show what would be started
      LauncherLinux start  <vessel.xml>    start and supervise (Ctrl+C stops everything)
      LauncherLinux stop                   stop a running 'start'
      LauncherLinux status                 show what a running 'start' is running
          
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
        string? pathXml = "Launcher-Config-Minimus.xml";
        string? vesselxml = null;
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
                    if ( args[i].StartsWith( "--" ) || vesselxml != null )
                    {
                        throw new ArgumentException( $"Unexpected argument '{args[i]}'" );
                    }
                    vesselxml = args[i];
                    break;
            }
        }

        List<ProgramPath> paths = LaunchPath.Build(Load(pathXml), "Paths");
        if (paths.Count == 0)
        {
            Console.Error.WriteLine("Launcher-Config.xml not found or contains no paths");
            return 1;
        }

        List<ProgramUnit> units = LaunchPath.BuildUnits(Load(pathXml), "Units");
        if (units.Count == 0)
        {
            Console.Error.WriteLine("Launcher-Config.xml not found or contains no units");
            return 1;
        }

        if ( vesselxml == null )
        {
            throw new ArgumentException( "No vessel xml file specified" );
        }
        
        string VesselName = string.Empty;

        List<PlannedUnit> vessel = LaunchPlan.Build(LoadLayoutMap(vesselxml), units, paths, ref VesselName);
        if (vessel.Count == 0)
        {
            Console.Error.WriteLine("Unable to read Vessel xml file.");
            return 1;
        }

        if ( dryRun )
        {
            Console.WriteLine($"Vessel: {VesselName}");
            int numberOfPrograms = 0;
            foreach ( PlannedUnit unit in vessel )
            {
                Console.WriteLine($"Unit: {unit.Name}");
                foreach (PlannedProgram program in unit.Programs)
                {
                    Console.WriteLine($"  Program: {program.Type,-11} {program.FullName,-30} {program.CommandLine}");
                    numberOfPrograms++;
                }
            }
            Console.WriteLine( $"{vessel.Count} unit(s), {numberOfPrograms} program(s)" );
            return 0;
        }

        return Start( vesselxml, vessel, logDirectory, useDelays );
    }

    private static XElement Load(string path)
    {
        if (!File.Exists(path))
        {
            throw new FileNotFoundException($"Config file not found: {path}");
        }

        try
        {
            using FileStream file = File.OpenRead(path);
            return XElement.Load(file);
        }
        catch (InvalidOperationException exception)
        {
            throw new InvalidOperationException($"Unable to parse {path}: {exception.InnerException?.Message ?? exception.Message}");
        }
    }

    private static XElement LoadLayoutMap(string path)
    {
        if (!File.Exists(path))
        {
            throw new FileNotFoundException($"Vessel Layout xml file not found: {path}");
        }

        try
        {
            using FileStream file = File.OpenRead(path);
            return XElement.Load(file);
        }
        catch (InvalidOperationException exception)
        {
            throw new InvalidOperationException($"Unable to parse {path}: {exception.InnerException?.Message ?? exception.Message}");
        }
    }

    private static int Start( string config, List<PlannedUnit> plan, string? logDirectory, bool useDelays )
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

        var supervisor = new Supervisor( LauncherSettings.Load(), logDirectory );
        using Process self = Process.GetCurrentProcess();
        var state = new LauncherState { LauncherPid = self.Id, LauncherStartUtc = self.StartTime.ToUniversalTime(), Config = Path.GetFullPath( config ) };

        try
        {
            state.Save();
            supervisor.StartAll( plan, useDelays, cancel.Token );
            Record( state, supervisor );

            Console.WriteLine( $"{supervisor.AliveCount} program(s) running. Ctrl+C in this terminal (or 'dotnet LauncherLinux.dll stop' in another terminal) stops them all." );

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
