using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;
using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;

namespace HamJet.Models.Support
{
    public class BaseMetricProvider
    {
        private Dictionary<string, MethodInfo> _lookup;


        ////////////////////////////////////////////////////////////////////////
        // Public Properties
        ////////////////////////////////////////////////////////////////////////
        public virtual string Name { get; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public bool MetricHasArguments( string metricName )
        // We prefer to use the term 'Argument' wherever possible, to refer to code parameters,
        // in order to differentiate them from SystemOptions parameters ... in this case
        // we are checking if the metric method's C# implementation has any arguments or not,
        // Hence it is called MetricHasArguments() and not MetricHasParameters()
        {
            if ( _lookup.TryGetValue( metricName, out MethodInfo method ) )
            {
                return method.GetParameters().Any();
            }
            else
            {
                Record.Error( $"Unsupported metric '{metricName}' in ({this.Name}){this.MethodName()}", "SystemLayoutMetric", outputToDebug: true );
                return false;
            }
        }

        // The name is the name of the metric, which will usually be a Method of the Provider
        // The context dictionary must contain values for all method arguments for the Metric Provider.
        // The type of the parameter must match the "canonical" type of the object, which is up for agreement
        // between the MetricProvider and the user.
        public string GetMetric( string metricName, Dictionary<string, object> context )
        {
            if ( _lookup.TryGetValue( metricName, out MethodInfo method ) )
            {
                var methodParameters = new List<object>();
                foreach ( var parameterInfo in method.GetParameters() )
                {
                    if ( context.TryGetValue( parameterInfo.Name, out object value ) )
                    {
                        methodParameters.Add( value );
                    }
                    else
                    {
                        Record.Error( $"Unsupported parameter name '{parameterInfo.Name}' in {this}.{method.Name}", "SystemLayout", outputToDebug: true );
                    }
                }

                var result = method.Invoke( this, methodParameters.ToArray() );

                return result.ToString();
            }
            else
            {
                Record.Error( $"Unsupported metric '{metricName}' in ({this.Name}){this.MethodName()}", "SystemLayoutMetric", outputToDebug: true );
                return string.Empty;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Protected & Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected void InitialiseLookup( IEnumerable<Type> supportedParameterTypes )
        {
            // This is where we filter the method names that are to be exposed via GetMetric()
            // the !CustomAttributes.Any() filters out the 'built-in' method names on this class - GetType(), GetHashCode(), etc.
            // while MethodIsSupported() checks we support the method's argument list
            _lookup = this.GetType().GetMethods().Where( m => m.IsPublic )
                                                 .Where( m => !m.CustomAttributes.Any() )
                                                 .Where( m => MethodIsMetric( m, supportedParameterTypes ) )
                                                 .ToDictionary( m => m.Name, m => m );
        }

        private static bool MethodIsMetric( MethodInfo method, IEnumerable<Type> supportedParameterTypes )
        {
            // A Method is currently assumed to be a Metric when it has either:
            //            - no parameters, or
            //            - a distinct set of Parameters, each one of a supported type
            //  e.g.
            //     int func()
            //     bool func()
            //     bool func( string layoutLocation )
            //     bool func( PropulsionLineLocation propulsionLineLocation )
            //     bool func( ElectricalSystemScope electricalSystemScope )
            //     etc ...
            // The result is always passed through .ToString() for reporting via GetMetric, so the return type should have a sensible
            // ToString implementation.

            var parameters = method.GetParameters();
            return ( ( parameters.Count() == 0 ) ||
                     ( parameters.Count() == parameters.Select( p => p.ParameterType ).Distinct().Count() ) &&
                     ( parameters.All( parameter => supportedParameterTypes.Contains( parameter.ParameterType ) ) ) );
        }

    }

}
