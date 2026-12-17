using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Text.Json;
using HamJet.Models.Simulation;

namespace LauncherLinux;

public sealed class Supervisor
{
    private const int SIGTERM = 15;

    [DllImport( "libc", SetLastError = true )]
    private static extern int kill( int pid, int signal );

    public static void Terminate( int pid ) => kill( pid, SIGTERM );

    public sealed record RunningProgram( PlannedProgram Program, Process Process );

    private readonly LauncherSettings _settings;
    private readonly string? _logDirectory;
    private readonly List<RunningProgram> _running = new();

    public Supervisor( LauncherSettings settings, string? logDirectory )
    {
        _settings = settings;
        _logDirectory = logDirectory;
    }

    public IReadOnlyList<RunningProgram> Running => _running;

    public int AliveCount => _running.Count( r => !r.Process.HasExited );

    public void StartAll( IReadOnlyList<PlannedUnit> programs, bool useDelays, CancellationToken cancel )
    {
        int? lastOrder = null;

        foreach (PlannedUnit unit in programs)
        {
            if (cancel.IsCancellationRequested)
            {
                break;
            }
            foreach (PlannedProgram program in unit.Programs.OrderBy(p => p.StartOrder))
            {
                if (cancel.IsCancellationRequested)
                {
                    break;
                }
                Console.WriteLine($"SortOrders: LastOrder={lastOrder}, Program={program.FullName}, StartOrder={program.StartOrder}");
                if (useDelays && lastOrder != null && lastOrder != program.StartOrder)
                {
                    Console.WriteLine($"Waiting between same different StartOrders for {_settings.InterCategoryDelay} ms");
                    cancel.WaitHandle.WaitOne(_settings.InterCategoryDelay);
                }
                lastOrder = program.StartOrder;
                if (Start(program) && useDelays)
                {
                    Console.WriteLine($"Delaying for {DelayFor(program.Type)} ms");
                    cancel.WaitHandle.WaitOne(DelayFor(program.Type));
                }
            }
        }
    }

    // SIGTERM everything (reverse start order), wait for a grace period, then SIGKILL what is left
    public void StopAll()
    {
        foreach ( RunningProgram r in Enumerable.Reverse( _running ) )
        {
            if ( !r.Process.HasExited )
            {
                kill( r.Process.Id, SIGTERM );
            }
        }

        var deadline = DateTime.UtcNow.AddMilliseconds( _settings.StopTimeoutMs );
        while ( AliveCount > 0 && DateTime.UtcNow < deadline )
        {
            Thread.Sleep( 50 );
        }

        foreach ( RunningProgram r in _running.Where( r => !r.Process.HasExited ) )
        {
            Console.WriteLine( $"Killing {r.Program.FullName} (pid {r.Process.Id}) - did not stop in time" );
            r.Process.Kill( entireProcessTree: true );
        }
    }

    private bool Start( PlannedProgram program )
    {
        string commandLine = program.CommandLine;
        //Console.WriteLine($"Starting {program.FullName} with: {commandLine}");
        int space = commandLine.IndexOf( ' ' );
        string executable = ( space < 0 ? commandLine : commandLine[..space] ).Replace( '\\', '/' );
        if (executable == "dotnet")
        {
            // If the command line starts with "dotnet", then the next token is the executable
            int nextSpace = commandLine.IndexOf(' ', space + 1);
            executable = (nextSpace < 0 ? commandLine[(space + 1)..] : commandLine[..nextSpace]).Replace('\\', '/');
        }
        //Console.WriteLine($"Executable from command line {executable}");
        string arguments = space < 0 ? string.Empty : commandLine[( space + 1 )..].Trim();

        string executableWithoutdotnet = executable;
        if(executableWithoutdotnet.StartsWith("dotnet "))
        {
            executableWithoutdotnet = executableWithoutdotnet.Substring(7);
            executable = "dotnet";
            arguments = executableWithoutdotnet + " " + arguments;
        }
        if (executableWithoutdotnet.Contains( '/' ) )
        {
            if ( !File.Exists(executableWithoutdotnet) )
            {
                Console.Error.WriteLine( $"FAILED  {program.FullName}: {executableWithoutdotnet} not found" );
                return false;
            }
        }

        var info = new ProcessStartInfo
        {
            FileName = executable,
            Arguments = arguments,
            WorkingDirectory = Path.GetDirectoryName(executableWithoutdotnet) ?? ".",
            UseShellExecute = false,
            RedirectStandardOutput = _logDirectory != null,
            RedirectStandardError = _logDirectory != null
        };
        //Console.WriteLine($"ProcessStartInfo {info.FileName} {info.Arguments}");

        try
        {
            var process = Process.Start( info ) ?? throw new InvalidOperationException( "No process created" );
            if ( _logDirectory != null )
            {
                PumpToLog( process, program );
            }
            _running.Add( new RunningProgram( program, process ) );
            Console.WriteLine( $"STARTED {program.FullName} (pid {process.Id})" );
            return true;
        }
        catch ( Exception exception )
        {
            Console.Error.WriteLine( $"FAILED  {program.FullName}: {exception.Message}" );
            return false;
        }
    }

    private void PumpToLog( Process process, PlannedProgram program )
    {
        Directory.CreateDirectory( _logDirectory! );
        string safeName = string.Concat( program.FullName.Select( c => char.IsLetterOrDigit( c ) || c is '-' or '_' or '.' ? c : '_' ) );
        var writer = new StreamWriter( Path.Combine( _logDirectory!, $"{safeName}.log" ), append: false ) { AutoFlush = true };
        var gate = new object();

        void Write( string? line )
        {
            if ( line != null )
            {
                lock ( gate ) { writer.WriteLine( line ); }
            }
        }

        process.OutputDataReceived += ( _, e ) => Write( e.Data );
        process.ErrorDataReceived += ( _, e ) => Write( e.Data );
        process.BeginOutputReadLine();
        process.BeginErrorReadLine();
    }

    private int DelayFor( ProgramType type ) => type switch
    {
        ProgramType.NodeApp => _settings.InterNodeAppDelay,
        ProgramType.HWEmulator => _settings.InterHWEmulatorDelay,
        ProgramType.BusEmulator => _settings.InterBusEmulatorDelay,
        ProgramType.DevTool => _settings.InterDevToolDelay,
        _ => 0
    };
}

// Lets "stop" and "status" (separate invocations) find a running "start".
public sealed class LauncherState
{
    public sealed record Entry( string Name, int Pid, DateTime StartUtc );

    public int LauncherPid { get; set; }
    public DateTime LauncherStartUtc { get; set; }
    public string Config { get; set; } = string.Empty;
    public List<Entry> Programs { get; set; } = new();

    private static string FilePath =>
        Path.Combine( System.Environment.GetEnvironmentVariable( "XDG_RUNTIME_DIR" ) ?? Path.GetTempPath(),
                      $"avx3-launcher-{System.Environment.UserName}.json" );

    public static LauncherState? Load()
    {
        try
        {
            return File.Exists( FilePath ) ? JsonSerializer.Deserialize<LauncherState>( File.ReadAllText( FilePath ) ) : null;
        }
        catch ( JsonException )
        {
            return null;
        }
    }

    public void Save() => File.WriteAllText( FilePath, JsonSerializer.Serialize( this ) );

    public static void Delete()
    {
        if ( File.Exists( FilePath ) )
        {
            File.Delete( FilePath );
        }
    }

    // Guards against pid reuse: the pid must belong to a process started when we recorded it
    public static bool IsAlive( int pid, DateTime startUtc )
    {
        try
        {
            using Process process = Process.GetProcessById( pid );
            return !process.HasExited && Math.Abs( ( process.StartTime.ToUniversalTime() - startUtc ).TotalSeconds ) < 2;
        }
        catch ( Exception )
        {
            return false;
        }
    }
}
