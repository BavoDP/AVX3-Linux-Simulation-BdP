using HamJet.Models.Simulation;

namespace LauncherLinux;

public sealed record PlannedProgram( string Name, string FullName, ProgramType Type, string Tags, string CommandLine )
{
    // Same start order as the Win32 Launcher: DevTools, then BusEmulators, HWEmulators and finally NodeApps
    public int StartOrder => ProgramType.DevTool - Type;
}

public sealed class Selection
{
    public List<string> Groups { get; } = new();
    public List<string> Tags { get; } = new();
    public List<ProgramType> Types { get; } = new();

    // Filters of different kinds are ANDed; values within one kind are ORed.
    public bool Matches( IReadOnlyList<string> groupPath, string programName, ProgramType type, HashSet<string> tags )
    {
        if ( Groups.Count > 0 && !Groups.Any( g => MatchesGroup( g, groupPath ) ) )
        {
            return false;
        }
        if ( Tags.Count > 0 && !Tags.Any( t => tags.Contains( t ) ) )
        {
            return false;
        }
        if ( Types.Count > 0 && !Types.Contains( type ) )
        {
            return false;
        }
        return true;
    }

    // "Name" matches any ancestor group with that name; "A/B" matches a contiguous chain of ancestor groups.
    private static bool MatchesGroup( string filter, IReadOnlyList<string> groupPath )
    {
        string[] wanted = filter.Split( '/', StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries );
        for ( int start = 0; start + wanted.Length <= groupPath.Count; start++ )
        {
            bool all = true;
            for ( int i = 0; i < wanted.Length && all; i++ )
            {
                all = string.Equals( groupPath[start + i], wanted[i], StringComparison.OrdinalIgnoreCase );
            }
            if ( all )
            {
                return true;
            }
        }
        return false;
    }
}

public static class LaunchPlan
{
    public static List<PlannedProgram> Build( ProgramGroupModel root, Selection selection, string userEnvironment, string workingDirectory )
    {
        var programs = new List<PlannedProgram>();
        Walk( root, new List<ProgramGroupModel>(), selection, userEnvironment, workingDirectory, programs );

        // OrderBy is stable, so XML order is kept within a category
        return programs.Where( p => p.Type != ProgramType.Invalid ).OrderBy( p => p.StartOrder ).ToList();
    }

    private static void Walk( ProgramGroupModel group, List<ProgramGroupModel> ancestors, Selection selection,
                              string userEnvironment, string workingDirectory, List<PlannedProgram> result )
    {
        ancestors.Add( group );

        foreach ( ProgramModel program in group.ChildPrograms )
        {
            var tags = new HashSet<string>( StringComparer.OrdinalIgnoreCase );
            foreach ( string tag in ancestors.Select( g => g.Tags ).Append( program.Tags ).SelectMany( Split ) )
            {
                tags.Add( tag );
            }

            var path = ancestors.Select( g => g.Name ).ToList();
            if ( !selection.Matches( path, program.Name, program.Type, tags ) )
            {
                continue;
            }

            var environment = new LaunchEnvironment();
            // Nearest group first, so that outer groups take precedence (as in the Win32 Launcher)
            foreach ( ProgramGroupModel ancestor in Enumerable.Reverse( ancestors ) )
            {
                environment.AddEnvironmentString( ancestor.Environment );
            }
            environment.AddEnvironmentString( userEnvironment );
            environment.Set( "WORKING_DIRECTORY", workingDirectory );

            string fullName = string.Join( "-", path.TakeLast( 2 ).Append( program.Name ) );
            result.Add( new PlannedProgram( program.Name, fullName, program.Type, string.Join( ' ', tags ),
                                            environment.ReplaceVariables( program.CommandLine.Trim() ) ) );
        }

        foreach ( ProgramGroupModel child in group.ChildGroups )
        {
            Walk( child, ancestors, selection, userEnvironment, workingDirectory, result );
        }

        ancestors.RemoveAt( ancestors.Count - 1 );
    }

    private static IEnumerable<string> Split( string? tags ) =>
        ( tags ?? string.Empty ).Split( (char[]?)null, StringSplitOptions.RemoveEmptyEntries );
}
