using HamJet.Models.Simulation;
using System.IO.Pipelines;
using System.Security.Cryptography.X509Certificates;
using System.Xml.Linq;

namespace LauncherLinux;

public sealed record PlannedProgram(string Name, string FullName, ProgramType Type, string CommandLine)
{
    // Same start order as the Win32 Launcher: DevTools, then BusEmulators, HWEmulators and finally NodeApps
    public int StartOrder => ProgramType.DevTool - Type;
}

public sealed record PlannedUnit(string Name, int UnitInstance, string UnitType, List<PlannedProgram> Programs)
{
}

public sealed class Selection
{
    public List<string> Groups { get; } = new();
    public List<string> Tags { get; } = new();
    public List<ProgramType> Types { get; } = new();

    // Filters of different kinds are ANDed; values within one kind are ORed.
    public bool Matches(IReadOnlyList<string> groupPath, string programName, ProgramType type, HashSet<string> tags)
    {
        if (Groups.Count > 0 && !Groups.Any(g => MatchesGroup(g, groupPath)))
        {
            return false;
        }
        if (Tags.Count > 0 && !Tags.Any(t => tags.Contains(t)))
        {
            return false;
        }
        if (Types.Count > 0 && !Types.Contains(type))
        {
            return false;
        }
        return true;
    }

    // "Name" matches any ancestor group with that name; "A/B" matches a contiguous chain of ancestor groups.
    private static bool MatchesGroup(string filter, IReadOnlyList<string> groupPath)
    {
        string[] wanted = filter.Split('/', StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);
        for (int start = 0; start + wanted.Length <= groupPath.Count; start++)
        {
            bool all = true;
            for (int i = 0; i < wanted.Length && all; i++)
            {
                all = string.Equals(groupPath[start + i], wanted[i], StringComparison.OrdinalIgnoreCase);
            }
            if (all)
            {
                return true;
            }
        }
        return false;
    }
}

public static class LaunchPlan
{
    public static List<PlannedUnit> Build(XElement root, List<ProgramUnit> programunits, List<ProgramPath> paths, ref string VesselName)
    {
        var units = new List<PlannedUnit>();
        Walk(root, programunits, paths, units, ref VesselName);

        return units;
    }

    public class MinimusConfig
    {
        public string UnitName { get; set; } = string.Empty;
        public string LayoutUnitName { get; set; } = string.Empty;
        public string UnitInstance { get; set; } = string.Empty;
        public string UnitGuid { get; set; } = string.Empty;
    }

    private static void Walk(XElement layout, List<ProgramUnit> programunits, List<ProgramPath> paths, List<PlannedUnit> result, ref string VesselName)
    {

        List<MinimusConfig> minimus = new List<MinimusConfig> {
            new MinimusConfig(){ UnitName = "DLU0", LayoutUnitName = "DLU_27", UnitInstance = "0", UnitGuid = "80027" },
            new MinimusConfig(){ UnitName = "HJU0", LayoutUnitName = "HJU_22", UnitInstance = "1", UnitGuid = "80022" },
            new MinimusConfig(){ UnitName = "SDU0", LayoutUnitName = "SDU_24", UnitInstance = "2", UnitGuid = "80024" },
            new MinimusConfig(){ UnitName = "VCU0", LayoutUnitName = "VCU_02", UnitInstance = "3", UnitGuid = "80002" },
            new MinimusConfig(){ UnitName = "VCU1", LayoutUnitName = "VCU_03", UnitInstance = "4", UnitGuid = "80003" },
            new MinimusConfig(){ UnitName = "PCU0", LayoutUnitName = "PCU_10", UnitInstance = "5", UnitGuid = "80010" },
            new MinimusConfig(){ UnitName = "LCU0", LayoutUnitName = "LCU_14", UnitInstance = "5", UnitGuid = "80014" },
            new MinimusConfig(){ UnitName = "JCU0", LayoutUnitName = "JCU_09", UnitInstance = "6", UnitGuid = "80009" },
            new MinimusConfig(){ UnitName = "BIU0", LayoutUnitName = "BIU_20", UnitInstance = "7", UnitGuid = "80020" },
            new MinimusConfig(){ UnitName = "PCU1", LayoutUnitName = "PCU_18", UnitInstance = "8", UnitGuid = "80018" },
            new MinimusConfig(){ UnitName = "LCU1", LayoutUnitName = "LCU_19", UnitInstance = "8", UnitGuid = "80019" },
            new MinimusConfig(){ UnitName = "JCU1", LayoutUnitName = "JCU_17", UnitInstance = "9", UnitGuid = "80017" },
            new MinimusConfig(){ UnitName = "BIU1", LayoutUnitName = "BIU_21", UnitInstance = "10", UnitGuid = "80021" }
        };

        VesselName = layout.Element("VesselName")?.Value.Replace(" ", "") ?? "No Vessel Name Found!";
        Dictionary<String, String> propLineLocations = new Dictionary<string, string>();
        foreach (XElement ele in layout.Elements())
        {
            if (ele.Name == "SystemLayout")
            {
                //find the PropulsionLineLocation for the PCUs
                var propLines = ele.Descendants("PropulsionLine").Where(pl => pl.HasElements).ToList();
                foreach (XElement pl in propLines)
                {
                    string propLineLocation = pl.Element("Location")?.Value ?? "No Location Found!";
                    string unit = pl.Descendants("EngineInterface").FirstOrDefault()?.Element("ProviderReference")?.Value ?? "";
                    propLineLocations.Add(unit, propLineLocation);
                }
            }
            if (ele.Name == "DesignedSystem")
            {
                int UnitGuid = 90000;
                int GuidIncrement = 10;
                Dictionary<String, List<String>> unitBusAndLines = new Dictionary<string, List<string>>(); //buses and lines for each unit
                Dictionary<String, List<String>> unitBackupBuses = new Dictionary<string, List<string>>(); //Backup buses and lines for each unit

                //get all unique unit names
                var refKeys = ele.Descendants("ReferenceKey").Distinct().ToList();
                //get the ring buses
                XElement ringBusXML = ele.Descendants("RingBus").First();
                string ringBus = ringBusXML.Element("ReferenceKey")?.Value ?? "No Ring Bus Found!";
                var RingBusUnits = ringBusXML.Descendants("ReferenceKey").Where(u => u.Value != ringBus).Distinct().Select(u => u.Value).ToList();
                foreach (string rb in RingBusUnits)
                {
                    unitBusAndLines.Add(rb, new List<string>() { ringBus });
                }
                //get the cross buses
                var crossBuses = ele.Descendants("CrossBus").Where(b => b.HasElements).ToList();
                foreach (XElement bubus in crossBuses)
                {
                    string crossBus = bubus.Element("ReferenceKey")?.Value ?? "No Cross Bus Found!";
                    List<string> CrossBusUnits = bubus.Descendants("ReferenceKey").Where(u => u.Value != crossBus).Distinct().Select(u => u.Value).ToList();
                    CrossBusUnits.AddRange(bubus.Descendants("NTU").Select(u => u.Value).Distinct().ToList());
                    CrossBusUnits.AddRange(bubus.Descendants("CCU").Select(u => u.Value).Distinct().ToList());
                    foreach (string bb in CrossBusUnits)
                    {
                        if (unitBusAndLines.ContainsKey(bb))
                        {
                            unitBusAndLines[bb].Add(crossBus);
                        }
                        else
                        {
                            unitBusAndLines.Add(bb, new List<string>() { crossBus });
                        }
                    }
                }
                //get the propulsionlines
                var propulsionLineBuses = ele.Descendants("PropulsionLineBus").Where(b => b.HasElements).ToList();
                foreach (XElement plbus in propulsionLineBuses)
                {
                    string propulsionLineBus = plbus.Element("ReferenceKey")?.Value ?? "No Propulsion Line Bus Found!";
                    List<string> PropulsionLineBusUnits = plbus.Descendants("ReferenceKey").Where(u => u.Value != propulsionLineBus).Distinct().Select(u => u.Value).ToList();
                    if (plbus.Element("PCU") != null) PropulsionLineBusUnits.Add(plbus.Element("PCU").Value);
                    foreach (string pb in PropulsionLineBusUnits)
                    {
                        if (unitBusAndLines.ContainsKey(pb))
                        {
                            unitBusAndLines[pb].Add(propulsionLineBus);
                        }
                        else
                        {
                            unitBusAndLines.Add(pb, new List<string>() { propulsionLineBus });
                        }
                    }
                }
                //get the backup buses
                var backupBuses = ele.Descendants("BackupBus").Where(b => b.HasElements).ToList();
                foreach (XElement bubus in backupBuses)
                {
                    string backupBus = bubus.Element("ReferenceKey")?.Value ?? "No Backup Bus Found!";
                    List<string> BackupBusUnits = bubus.Descendants("ReferenceKey").Where(u => u.Value != backupBus).Distinct().Select(u => u.Value).ToList();
                    if (bubus.Element("PCU") != null) BackupBusUnits.Add(bubus.Element("PCU").Value);
                    foreach (string bb in BackupBusUnits)
                    {
                        if (unitBackupBuses.ContainsKey(bb))
                        {
                            unitBackupBuses[bb].Add(backupBus);
                        }
                        else
                        {
                            unitBackupBuses.Add(bb, new List<string>() { backupBus });
                        }
                    }
                }

                if (VesselName != "Minimus")
                {
                    //LCUs should get the unitinstance from the PCUs
                    string PCUUnitInstance = "";
                    foreach (XElement refkey in refKeys)
                    {
                        if (refkey.Value.Contains("PCU"))
                        {
                            PCUUnitInstance = refkey.Value.Split('_')[1];
                        }
                        if (refkey.Value.Contains("LCU") && string.IsNullOrEmpty(PCUUnitInstance) == false)
                        {
                            refkey.Value = "LCU_" + PCUUnitInstance;
                        }
                    }
                }


                foreach (XElement refKey in refKeys)
                {
                    try
                    {
                        string unitNameFromLayout = refKey.Value;
                        string unitName = refKey.Value.Split('_')[0];
                        string unitInstance = refKey.Value.Split('_')[1];
                        //find the unit in the xml to get the busreferences
                        XElement unitXML = layout.Descendants(unitName).FirstOrDefault(u => (string)u.Element("ReferenceKey") == refKey.Value);
                        List<string> busRefs = null;
                        if (unitXML != null)
                        {
                            busRefs = unitXML.Descendants("BusReference").Select(b => b.Value).ToList();
                            if (unitXML.Element("CrossBus0") != null) busRefs.Add(unitXML.Element("CrossBus0").Value);
                            if (unitXML.Element("CrossBus1") != null) busRefs.Add(unitXML.Element("CrossBus1").Value);
                            if (unitBusAndLines.ContainsKey(unitNameFromLayout) == false)
                            {
                                unitBusAndLines.Add(unitNameFromLayout, new List<string>());
                            }
                            foreach (string bus in busRefs)
                            {
                                if (!unitBusAndLines[unitNameFromLayout].Contains(bus))
                                {
                                    unitBusAndLines[unitNameFromLayout].Insert(0, bus); //CrossBus0 should be first and it isn't in here so Insert instead of Add
                                }
                            }
                        }
                        //find the programUnit in the programunits
                        //and build a planned unit with all the programs in it
                        ProgramUnit programUnit = (from ProgramUnit pu in programunits where pu.Name == unitName select pu).FirstOrDefault();
                        if (programUnit != null)
                        {
                            //create a planned unit and add all programs to it
                            PlannedUnit plannedUnit = new PlannedUnit(unitName + unitInstance, int.Parse(unitInstance), programUnit.Name, new List<PlannedProgram>());
                            //add the programs to the planned unit
                            foreach (ProgramPath program in programUnit.Programs)
                            {
                                string cmdlineMicroInstance = String.IsNullOrEmpty(program.CommandLine) ? "" : program.CommandLine.Contains("microinstance=") ? program.CommandLine.Substring(program.CommandLine.IndexOf("microinstance="), 15) : "";
                                string cmdlineDeviceId = String.IsNullOrEmpty(program.CommandLine) ? "" : program.CommandLine.Contains("deviceid=") ? program.CommandLine.Substring(program.CommandLine.IndexOf("deviceid="), 10) : "";
                                string microinstance = String.IsNullOrEmpty(cmdlineMicroInstance) ? "" : "-" + cmdlineMicroInstance.Split('=')[1];
                                string fullName = program.FullName + " (" + UnitGuid.ToString() + microinstance + ")";
                                UnitGuid += GuidIncrement;
                                if (VesselName == "Minimus")
                                {
                                    MinimusConfig mc = minimus.FirstOrDefault(m => m.LayoutUnitName == unitNameFromLayout);
                                    if (mc != null)
                                    {
                                        unitInstance = mc.UnitInstance;
                                        UnitGuid = int.Parse(mc.UnitGuid);
                                    }
                                }
                                //find the programPath in the paths
                                ProgramPath programPath = (from ProgramPath pp in paths where pp.Name == program.Name select pp).FirstOrDefault();
                                string cmdLine = programPath.CommandLine;
                                bool increaseBusNumber = false;
                                if (string.IsNullOrEmpty(microinstance) == false) { increaseBusNumber = microinstance.Substring(1) != "0"; }
                                if (programPath.Type == ProgramType.NodeApp)
                                {
                                    string microinst = String.IsNullOrEmpty(microinstance) == false ? microinstance.Substring(1) : "0";
                                    string deviceId = String.IsNullOrEmpty(microinstance) == false ? microinstance.Substring(1) : "0";
                                    if (cmdlineDeviceId.Contains("deviceid=") == true)
                                    {
                                        deviceId = cmdlineDeviceId.Split('=')[1];
                                    }
                                    cmdLine += $" -HW.microinstance={microinst} -HW.unittype={unitName} -HW.unitinstance={unitInstance} -ID.unitguid={UnitGuid.ToString()} -ID.deviceid={deviceId}";
                                }
                                else if (programPath.Type == ProgramType.HWEmulator)
                                {
                                    cmdLine += String.Format(" -simidentifier={0} -appidentifier={1} -unitinstance={2}", VesselName, plannedUnit.Name, unitInstance);
                                }
                                if (unitBusAndLines.ContainsKey(refKey.Value))
                                {
                                    if (unitBusAndLines[unitNameFromLayout].Count > 0)
                                    {
                                        string bus = unitBusAndLines[unitNameFromLayout][0];
                                        if (increaseBusNumber)
                                        {
                                            try
                                            {
                                                int busNumber = int.Parse(bus.Substring(bus.IndexOf("_") + 1));
                                                busNumber++;
                                                bus = bus.Substring(0, bus.IndexOf("_") + 1) + busNumber.ToString();
                                            }
                                            catch (Exception ex)
                                            {
                                                string msg = ex.Message;
                                            }
                                        }
                                        cmdLine = cmdLine.Replace("%%CAN_A%%", bus);
                                    }
                                    if (unitBusAndLines[unitNameFromLayout].Count > 1)
                                    {
                                        string bus = unitBusAndLines[unitNameFromLayout][1];
                                        if (increaseBusNumber)
                                        {
                                            try
                                            {
                                                int busNumber = int.Parse(bus.Substring(bus.IndexOf("_") + 1));
                                                busNumber++;
                                                bus = bus.Substring(0, bus.IndexOf("_") + 1) + busNumber.ToString();
                                            }
                                            catch (Exception ex)
                                            {
                                                string msg = ex.Message;
                                            }
                                        }
                                        cmdLine = cmdLine.Replace("%%CAN_B%%", bus);
                                    }
                                    if (cmdLine.Contains("%%CAN_BU%%") && unitBackupBuses.ContainsKey(unitNameFromLayout) && unitBackupBuses[unitNameFromLayout].Count > 0)
                                    {
                                        string backupBus = unitBackupBuses[unitNameFromLayout][0];
                                        cmdLine = cmdLine.Replace("%%CAN_BU%%", backupBus);
                                    }
                                }
                                cmdLine = cmdLine.Replace("%%AVX3PATH%%", LauncherConfig.AVX3Path);
                                cmdLine = cmdLine.Replace("%%HWEMULATORSPATH%%", LauncherConfig.HWEMULATORSPath);
                                cmdLine = cmdLine.Replace("%%NVPATH%%", LauncherConfig.NVPath);
                                cmdLine = cmdLine.Replace("%%VESSEL%%", VesselName);
                                if (propLineLocations.ContainsKey(refKey.Value) && cmdLine.Contains("%%PLINELOCATION%%"))
                                {
                                    cmdLine = cmdLine.Replace("%%PLINELOCATION%%", propLineLocations[refKey.Value]);
                                }
                                //if there are %%CAN_A%% or %%CAN_B%%'s left, remove the argument completely
                                if (cmdLine.Contains("%%CAN_A%%"))
                                {
                                    string argument = cmdLine.Split(' ').FirstOrDefault(a => a.Contains("%%CAN_A%%"));
                                    cmdLine = cmdLine.Replace(argument, "");
                                }
                                if (cmdLine.Contains("%%CAN_B%%"))
                                {
                                    string argument = cmdLine.Split(' ').FirstOrDefault(a => a.Contains("%%CAN_B%%"));
                                    cmdLine = cmdLine.Replace(argument, "");
                                }
                                PlannedProgram plannedProgram = new PlannedProgram(program.Name, fullName, programPath.Type, cmdLine);
                                plannedUnit.Programs.Add(plannedProgram);
                            }
                            result.Add(plannedUnit);
                        }
                    }
                    catch (Exception e)
                    {
                        string msg = e.Message;
                    }
                }
            }
        }



    }

    private static IEnumerable<string> Split(string? tags) =>
        (tags ?? string.Empty).Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries);
}
