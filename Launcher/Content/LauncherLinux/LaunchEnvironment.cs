using System.Text.RegularExpressions;

namespace LauncherLinux;

// Port of the Win32 Launcher's Environment class: variables are %%NAME%% tokens and may refer to each other.
public sealed partial class LaunchEnvironment
{
    private readonly Dictionary<string, string> _raw = new();
    private Dictionary<string, string>? _resolved;

    // Adds "VAR1=VALUE1 VAR2=VALUE2 ..." separated by any whitespace. Later additions overwrite earlier ones.
    public void AddEnvironmentString( string? environment )
    {
        if ( string.IsNullOrWhiteSpace( environment ) )
        {
            return;
        }

        foreach ( string pair in environment.Split( (char[]?)null, StringSplitOptions.RemoveEmptyEntries ) )
        {
            string[] parts = pair.Split( '=', 2 );
            if ( parts.Length == 2 )
            {
                _raw[parts[0]] = parts[1];
            }
        }
        _resolved = null;
    }

    public void Set( string key, string value )
    {
        _raw[key] = value;
        _resolved = null;
    }

    public string ReplaceVariables( string input )
    {
        _resolved ??= Resolve();

        string output = input;
        foreach ( var variable in _resolved )
        {
            output = output.Replace( $"%%{variable.Key}%%", variable.Value );
        }
        return output;
    }

    private Dictionary<string, string> Resolve()
    {
        var resolved = new Dictionary<string, string>();
        var unresolved = new Dictionary<string, string>( _raw );

        while ( unresolved.Count > 0 )
        {
            var newlyResolved = unresolved.Where( v => !TokenRegex().IsMatch( v.Value ) )
                                          .ToDictionary( v => v.Key, v => v.Value );

            if ( newlyResolved.Count == 0 )
            {
                Console.Error.WriteLine( "Warning: circular dependency or undefined reference in environment variables: " +
                                         string.Join( ", ", unresolved.Keys ) );
                break;
            }

            foreach ( string key in newlyResolved.Keys )
            {
                unresolved.Remove( key );
            }
            foreach ( string key in unresolved.Keys.ToList() )
            {
                foreach ( var done in newlyResolved )
                {
                    unresolved[key] = unresolved[key].Replace( $"%%{done.Key}%%", done.Value );
                }
            }
            foreach ( var done in newlyResolved )
            {
                resolved[done.Key] = done.Value;
            }
        }
        return resolved;
    }

    [GeneratedRegex( "%%(.*?)%%" )]
    private static partial Regex TokenRegex();
}
