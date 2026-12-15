# LauncherLinux

Console launcher that starts/stops the Linux C++ simulators and C# emulators listed in a
SimGroups XML file - the same format the Win32 Launcher uses (`<group>`/`<env>`/`<program>`, `%%VAR%%` substitution,
program types, tags).

It is a plain `net10.0` console app. The XML model classes are compiled in directly from
`Platform/HJSimulationModels/HamJet.Models.Simulation` so the schema has a single source of truth, and the
environment resolution is a port of the Win32 Launcher's `Environment` class.

```
dotnet build Launcher/Content/LauncherLinux -c Release -o out
dotnet out/LauncherLinux.dll list  Samples/SimGroupsExample.xml --tag P-line   # dry run
dotnet out/LauncherLinux.dll start Samples/SimGroupsExample.xml --base-dir ~/avx3/bin --log-dir ~/avx3/logs
dotnet out/LauncherLinux.dll status      # from another shell
dotnet out/LauncherLinux.dll stop        # from another shell (Ctrl+C in the 'start' shell also works)
```

* `start` runs in the foreground, starting programs in the Win32 order (DevTool, BusEmulator, HWEmulator, NodeApp) with the delays
  from `appsettings.json`, then supervises them; Ctrl+C/SIGTERM sends SIGTERM to all (reverse order) and SIGKILL after `StopTimeoutMs`.
* Command lines are `<executable> <arguments>` like in the Win32 XML. Executables containing `/` (or `\`, converted to `/`) are
  resolved against `--base-dir`; bare names (e.g. `dotnet`) are looked up on `PATH`. Emulators are normally `dotnet X.dll ...`.
* Filters: `--group`, `--tag`, `--type`; `--env "K=V"` overrides group environments. `%%WORKING_DIRECTORY%%` is the base directory.
* Linux needs its own XML files (the existing ones reference `*-Win32.exe`).
