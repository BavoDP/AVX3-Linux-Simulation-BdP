using HamJet.Data.Utilities;
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    /// <summary>
    /// Provides access to a Vessel's data files from a repository. Note that most applications should be using the full
    /// interface located in HamJet.Repositories.Support.AVX3Local.
    /// </summary>
    public class VesselIteration
    {
        public static string DefaultVesselsRepo = Path.Combine( "CWF_Hamilton_&_Co_Ltd", "LocalRepositories", "Vessels" );
        // If the user name is longer than 12 characters, it will be truncated (else, it will be extended with '-').
        // For a wildcard match, we truncate the windows user name to the same length, so that we can still match.
        private static readonly int _maximumAFSUserNameLength = 12;

        /// <summary>
        /// Create a VesselIteration in-memory only.
        /// </summary>
        public VesselIteration()
        {
            this.VesselIterationPath = null;
            this.VesselPath = null;
        }

        /// <summary>
        /// Create a VesselIteration with a complete path to a vessel iteration.
        /// </summary>
        public VesselIteration( string iterationPath )
        {
            this.VesselIterationPath = iterationPath;
            this.VesselPath = null;
        }

        /// <summary>
        /// Create a VesselIteration using one or more components of the vessel iteration path.
        /// If only the vesselGUID argument is provided, the vessel data is loaded from the DefaultVesselsRepo and the
        /// newest iteration used. A path to an alternative vesselsRepo may be provided with the vesselsRepo argument.
        /// The iteration argument may be provided to specify the folder name of the iteration instead of the newest.
        /// </summary>
        public VesselIteration( string vesselGUID, string vesselsRepo, string iteration, string afsUserHint )
        {
            ( this.VesselPath, this.VesselIterationPath ) = BuildPaths( vesselsRepo, vesselGUID, iteration, afsUserHint );

            if ( this.VesselIterationPath == null )
            {
                throw new Exception( $"Failed to find vessel iteration for {vesselGUID}" );
            }
        }

        public string VesselIterationPath { get; }
        public string VesselPath { get; }

        public ObjectDictionary ItemSet { get; } = new ObjectDictionary();

        public void SetFromFile<T>( string filename )
        {
            if ( this.VesselIterationPath == null )
            {
                throw new Exception( $"Vessel iteration path not set" );
            }

            string pathAndFileName = Path.Combine( this.VesselIterationPath, filename );
            this.ItemSet.Set( LoadFromFile<T>( pathAndFileName ) );
        }

        public void SaveToFile<T>( T item, string filename )
        {
            string pathAndFileName = Path.Combine( VesselIterationPath, filename );
            if ( File.Exists( pathAndFileName ) )
            {
                File.Move( pathAndFileName, $"{pathAndFileName}.{DateTime.Now.ToString("yyyyMMddHHmmss")}.bak" );
            }

            using ( var file = new FileStream( pathAndFileName, FileMode.Create ) )
            {
                XmlSerializer serializer = new XmlSerializer( typeof( T ) );
                serializer.Serialize( file, item );
            }
        }

        // The full path returned will usually look something like:
        // C:\Users\username\AppData\Local\CWF_Hamilton_&_Co_Ltd\LocalRepositories\Vessels\f0ef207f-4fc4-41fa-b5a0-4d5d83739222\IterationArchive\2020_01_21_214301_v4
        // or it could be some arbitrary path eg "C:\SimRoot\F1234VesselData\"
        // Breaking the former into tokens:
        // <vessels_repo>\<vessel_GUID>\IterationArchive\<iteration>
        //
        // To this end, the following input combinations produce the following outputs:
        // null, null, null => null
        // null, <vessel_GUID>, null => <default_vessels_repo>\<vessel_GUID>\IterationArchive\<latest_iteration>
        // null, <vessel_GUID>, <iteration> => <default_vessels_repo>\<vessel_GUID>\IterationArchive\<iteration>
        // <vesselsrepo>, <vessel_GUID>, null => <vessels_repo>\<vessel_GUID>\IterationArchive\<latest_iteration>
        // <vesselsrepo>, <vessel_GUID>, <iteration> => <vessels_repo>\<vessel_GUID>\IterationArchive\<iteration>
        private static (string, string) BuildPaths( string vesselsRepo, string vesselGUID, string iteration, string afsUserHint )
        {
            // Otherwise, we can fill in the vessels repo and even the iteration, but we do need a vessel GUIID
            if ( vesselGUID == null )
            {
                return (null, null);
            }

            if ( vesselsRepo == null )
            {
                var localAppData = Environment.ExpandEnvironmentVariables( "%localappdata%" );
                vesselsRepo = FindVesselsRepo( localAppData, afsUserHint );
            }

            var vesselPath = Path.Combine( vesselsRepo, vesselGUID );
            var iterationArchivePath = FindIterationPath( vesselPath );
            if ( iteration != null )
            {
                // Simple case: Just tack it on and we're done
                return (vesselPath, Path.Combine( iterationArchivePath, iteration ));
            }
            else
            {
                // No iteration supplied, find the latest one:
                var iterations = Directory.GetDirectories( iterationArchivePath );
                Array.Sort( iterations );
                // Sorted in order from earliest->most recent, as the iteration folder name starts with a timestamp and the sort is lexicographical.
                // The values here are absolute paths, not just the final folder name, so we can return the last (most recent) directly.
                // If it is null, that means that the set of vessel iterations is empty, and returning null is the correct behaviour here.
                return (vesselPath, iterations.LastOrDefault());
            }
        }

        private static T LoadFromFile<T>( string pathAndFileName )
        {
            if ( !File.Exists( pathAndFileName ) )
            {
                throw new FileNotFoundException( $"Load failed - {pathAndFileName} does not exist" );
            }

            using ( var file = new FileStream( pathAndFileName, FileMode.Open, FileAccess.Read ) )
            {
                XmlSerializer serializer = new XmlSerializer( typeof( T ) );
                return (T)serializer.Deserialize( file );
            }
        }

        private static string FindVesselsRepo( string localAppData, string afsUserHint )
        {
            if ( string.IsNullOrEmpty( afsUserHint ) )
            {
                return Path.Combine( localAppData, DefaultVesselsRepo );
            }
            // Best match algorithm, based on the user hint.
            // Firstly, if there are no users, there's nothing we can do.
            // Secondly, if there is one user, and the hint is a wildcard, that's the one. Hopefully this is the case most of the time.
            // If not, apply the hint to find a match from the set of users. If it is a wildcard, this path defaults to the current
            // logged in username, which is (usually?) correct for HamiltonJet PCs. The hint (wildcard or not) needs to be a unique
            // (but not complete) match.
            var hjfs = Path.Combine( localAppData, "HJFS" );
            var allUsers = Directory.GetDirectories( hjfs ).ToList();
            string windowsUserName = Environment.UserName;
            return Path.Combine( BestMatchingUserPath( afsUserHint, windowsUserName, allUsers, hjfs ), "Vessels" ); ;
        }

        private static string BestMatchingUserPath( string afsUserHint, string windowsUserName, List<string> allUsers, string hjfsPath )
        {
            if ( allUsers.Count == 0 )
            {
                throw new FileNotFoundException( $"Load failed - {hjfsPath} contains no users" );
            }
            else if ( allUsers.Count == 1 && IsWildcard( afsUserHint ) )
            {
                // Forget about doing anything else. A wildcard match with only one user ALWAYS succeeds.
                return allUsers.First();
            }
            else
            {
                // If the user hint is a wildcard, and there is more than one to choose from, apply the Windows user-name as the hint.
                var actualHint = afsUserHint;
                var hintDiagnostic = afsUserHint;
                if ( IsWildcard( afsUserHint ) )
                {
                    actualHint = windowsUserName.Truncate( _maximumAFSUserNameLength );
                    hintDiagnostic = $"{afsUserHint} ({actualHint})";
                }

                var matchingUsers = allUsers.Where( u => UserMatchesHint( u, actualHint ) ).ToList();
                if ( matchingUsers.Count == 0 )
                {
                    throw new FileNotFoundException( $"Load failed - {hjfsPath} contains no users matching '{hintDiagnostic}'\n" +
                                                     $"Found users:\n{string.Join( "\n", allUsers.Select( UserName ) )}" );
                }
                else if ( matchingUsers.Count > 1 )
                {
                    // We could be permissive here and just take the first, but to avoid unexpected surprises, force the user to
                    // clarify the hint to a more explicit match.
                    throw new FileNotFoundException( $"Load failed - {hjfsPath} contains multiple ({matchingUsers.Count}) users matching " +
                                                     $"'{hintDiagnostic}':\n{string.Join( "\n", matchingUsers.Select( UserName ) )}" );
                }
                else
                {
                    // Unique match
                    return matchingUsers.First();
                }
            }
        }

        private static bool IsWildcard( string hint ) => ( hint == "*" );

        private static string UserName( string path ) => path
            .TrimEnd( Path.DirectorySeparatorChar )
            .Split( Path.DirectorySeparatorChar )
            .LastOrDefault();

        private static bool UserMatchesHint( string user, string hint ) => UserName( user )
            .ToLowerInvariant()
            .Contains( hint.ToLowerInvariant() );

        private static string FindIterationPath( string vesselPath )
        {
            // The name of this folder changed with AFS. We could be smart and check for "HJFS", but that could break
            // for users who are using a custom vesselsRepo with a different name. So don't be smart, just take what we can find.
            // If both are present for some reason (they shouldn't be), this prefers the AFS version.
            var afsPath = Path.Combine( vesselPath, "Iterations" );
            if ( Directory.Exists( afsPath ) )
            {
                return afsPath;
            }
            else
            {
                // Default to the old path. If this doesn't exist, it will throw an exception later, no need to check here.
                return Path.Combine( vesselPath, "IterationArchive" );
            }
        }
    }
}
