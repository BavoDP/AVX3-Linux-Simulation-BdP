using System;
using System.Collections.Generic;
using System.Linq;
using System.Text.RegularExpressions;

using HamJet.Diagnostics.App;

namespace Launcher.ViewModel
{
    public class Environment
    {
        private Dictionary<string, string> _rawEnvironment = new Dictionary<string, string>();
        private Dictionary<string, string> _resolvedEnvironment = new Dictionary<string, string>();

        ///////////////////////////////////////////////////////////////////////
        // Public Methods
        ///////////////////////////////////////////////////////////////////////

        // Add an environment string in the form "VAR1=VALUE1 VAR2=VALUE2 ..."
        // The variables may be separated by newlines or multiple white spaces
        public void AddEnvironmentString( string environment )
        {
            // Split Environment Strings at ANY white-space - this allows more betterer readability...
            char[] whitespaceDelimiter = null;
            string[] environmentVariables = environment.Split( whitespaceDelimiter, StringSplitOptions.RemoveEmptyEntries );

            foreach ( string environmentVariable in environmentVariables )
            {
                string[] environmentVariableParts = environmentVariable.Split( '=' );
                if ( environmentVariableParts.Length == 2 )
                {
                    _rawEnvironment[environmentVariableParts[0]] = environmentVariableParts[1];
                }
            }
            // Set the resolved environment to null so that it will be re-resolved
            // the next time it is needed
            _resolvedEnvironment = null;
        }

        // Add a single environment variable
        public void Set( string key, string value )
        {
            _rawEnvironment[key] = value;
            // Set the resolved environment to null so that it will be re-resolved
            // the next time it is needed
            _resolvedEnvironment = null;
        }

        // Replace environment variables in a string
        // Environment variables are in the form %%VAR1%%, %%VAR2%%, etc.
        public string ReplaceVariables( string input )
        {
            string output = input;

            if ( _resolvedEnvironment == null )
            {
                ResolveEnvironment();
            }

            foreach ( KeyValuePair<string, string> environmentVariable in _resolvedEnvironment )
            {
                output = output.Replace( $"%%{environmentVariable.Key}%%", environmentVariable.Value );
            }
            return output;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Methods
        ///////////////////////////////////////////////////////////////////////
        private void ResolveEnvironment()
        {
            _resolvedEnvironment = new Dictionary<string, string>();
            var unresolved = new Dictionary<string, string>( _rawEnvironment );

            while ( unresolved.Count > 0 )
            {
                // Find all the variables that don't contain any tokens and
                // mark these as "newly resolved"
                var newlyResolved = new Dictionary<string, string>();
                foreach ( var variable in unresolved )
                {
                    if ( TokenCount( variable.Value ) == 0 )
                    {
                        newlyResolved[variable.Key] = variable.Value;
                    }
                }
                // ... and remove them from the unresolved list
                newlyResolved.Keys.ToList().ForEach( key => unresolved.Remove( key ) );

                // If we haven't found any newly resolved variable, this means that ether there is a circular
                // dependency or an environment variable that depends on another that hasn't been defined,
                // so we might as well give up now. This will only happen after we've resolved
                // everything that it is possible to resolve.
                if ( newlyResolved.Count == 0 )
                {
                    Record.Error( "Circular dependency or undefined reference in Environment Variables", "Environment" );
                    foreach ( var variable in _rawEnvironment )
                    {
                        Record.Error( $"Variable: {variable.Key} Value: {variable.Value}", "Environment" );
                    }
                    break;
                }
                // Now substitute the newly resolved variables into the unresolved ones
                foreach ( var key in unresolved.Keys.ToList() )
                {
                    foreach ( var resolvedVariable in newlyResolved )
                    {
                        unresolved[key] = unresolved[key].Replace( $"%%{resolvedVariable.Key}%%", resolvedVariable.Value );
                    }
                }
                // And finally copy the fully resolved variables into the resolved environment
                foreach ( var variable in newlyResolved )
                {
                    _resolvedEnvironment[variable.Key] = variable.Value;
                }
            }
        }

        private int TokenCount( string variable )
        {
            var regex = new Regex( @"%%(.*?)%%" );
            var matches = regex.Matches( variable );
            return matches.Count;
        }
    }
}
