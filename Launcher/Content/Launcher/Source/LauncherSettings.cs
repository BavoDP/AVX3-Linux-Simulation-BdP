
namespace Launcher
{
    // To be kept in-line with appsettings.json for Launcher - is JSON serialised
   public class LauncherSettings
    {
        public string Environment { get; set; } = string.Empty;
        public int InterNodeAppDelay { get; set; }
        public int InterHWEmulatorDelay { get; set; }
        public int InterBusEmulatorDelay { get; set; }
        public int InterDevToolDelay { get; set; }
        public int InterCategoryDelay { get; set; }
    }

}
