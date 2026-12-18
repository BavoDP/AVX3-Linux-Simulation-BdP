using System.Text.Json;
using System.Text.Json.Nodes;

namespace LauncherLinux;

// Same keys as the Win32 Launcher's appsettings.json (under "LauncherSettings")
public sealed class LauncherSettings
{
    public int InterNodeAppDelay { get; set; } = 1000;
    public int InterHWEmulatorDelay { get; set; } = 1000;
    public int InterBusEmulatorDelay { get; set; } = 1000;
    public int InterDevToolDelay { get; set; } = 1000;
    public int InterCategoryDelay { get; set; } = 1000;
    public int StopTimeoutMs { get; set; } = 5000;

    public static LauncherSettings Load()
    {
        string path = Path.Combine( AppContext.BaseDirectory, "appsettings.json" );
        if ( File.Exists( path ) )
        {
            try
            {
                var section = JsonNode.Parse( File.ReadAllText( path ) )?["LauncherSettings"];
                var settings = section?.Deserialize<LauncherSettings>();
                if ( settings != null )
                {
                    return settings;
                }
            }
            catch ( JsonException exception )
            {
                Console.Error.WriteLine( $"Ignoring invalid {path}: {exception.Message}" );
            }
        }
        return new LauncherSettings();
    }
}
