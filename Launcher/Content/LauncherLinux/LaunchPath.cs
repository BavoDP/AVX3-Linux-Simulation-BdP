using HamJet.Models.Simulation;
using System.Xml.Linq;

namespace LauncherLinux;

public sealed record ProgramPath(string Name, string FullName, ProgramType Type, string CommandLine)
{
    // Same start order as the Win32 Launcher: DevTools, then BusEmulators, HWEmulators and finally NodeApps
    public int StartOrder => ProgramType.DevTool - Type;
}

public sealed record ProgramUnit(string Name, List<ProgramPath> Programs)
{
}

public static class LauncherConfig
{
    public static string AVX3Path { get; set; } = string.Empty;
    public static string HWEMULATORSPath { get; set; } = string.Empty;
    public static string NVPath { get; set; } = string.Empty;
}

public static class LaunchPath
{
        public static List<ProgramPath> Build(XElement root, string groupName)
    {
        var programs = new List<ProgramPath>();
        var units = new List<ProgramUnit>();
        Walk(root, groupName, programs, units);

        // OrderBy is stable, so XML order is kept within a category
        return programs.Where(p => p.Type != ProgramType.Invalid).OrderBy(p => p.StartOrder).ToList();
    }
    public static List<ProgramUnit> BuildUnits(XElement root, string groupName)
    {
        var programs = new List<ProgramPath>();
        var units = new List<ProgramUnit>();
        Walk(root, groupName, programs, units);

        // OrderBy is stable, so XML order is kept within a category
        return units;
    }

    private static void Walk(XElement group, string groupName, List<ProgramPath> result, List<ProgramUnit> units)
    {
        if (group.Attribute("name")?.Value == "Config")
        { 
            LauncherConfig.AVX3Path = group.Element("AVX3PATH")?.Value ?? string.Empty;
            LauncherConfig.HWEMULATORSPath = group.Element("HWEMULATORSPATH")?.Value ?? string.Empty;
            LauncherConfig.NVPath = group.Element("NVPATH")?.Value ?? string.Empty;
        }
        else if (groupName == "Paths" && group.Attribute("name")?.Value == groupName)
        {
            foreach (XElement program in group.Elements())
            {
                result.Add(new ProgramPath(program.Attribute("name")?.Value ?? string.Empty, program.Attribute("name")?.Value ?? string.Empty, Enum.Parse<ProgramType>(program.Attribute("type")?.Value ?? "Invalid"), program.Value.Trim()));
            }
        }
        else if (groupName == "Units" && group.Attribute("name")?.Value == groupName)
        {
            foreach (XElement unit in group.Elements())
            {
                var programs = new List<ProgramPath>();
                foreach (XElement program in unit.Elements())
                {
                    programs.Add(new ProgramPath(program.Attribute("name")?.Value ?? string.Empty, program.Attribute("name")?.Value ?? string.Empty, Enum.Parse<ProgramType>(program.Attribute("type")?.Value ?? "Invalid"), program.Value.Trim()));
                }
                units.Add(new ProgramUnit(unit.Attribute("name")?.Value ?? string.Empty, programs));
            }
        }
        else if (group.Elements().Count() > 0)
        {
            foreach (XElement child in group.Elements())
            {
                Walk(child, groupName, result, units);
            }
        }

    }

    private static IEnumerable<string> Split(string? tags) =>
        (tags ?? string.Empty).Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries);
}
