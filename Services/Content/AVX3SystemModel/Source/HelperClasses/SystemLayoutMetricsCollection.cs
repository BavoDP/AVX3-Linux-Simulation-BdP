using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SystemLayoutMetricsCollection
    {
        private readonly List<BaseMetricProvider> _metrics = new();
        private readonly SystemLayout _layout;
        public static readonly char ProviderNameDelimiter = '.';

        public SystemLayoutMetricsCollection( SystemLayout layout )
        {
            _layout = layout;
        }

        public void AddMetricProvider( BaseMetricProvider provider ) => _metrics.Add( provider );

        public bool MetricHasArguments( string metric )
        {
            var (providerName, metricName) = SplitProviderAndMetricNames( metric, "AVX" );
            var metricProvider = _metrics.FirstOrDefault( provider => provider.Name == providerName );
            if ( metricProvider == null )
            {
                Record.Error( $"Unsupported metric '{metric}' (parsed as '{providerName}.{metricName}')", "ParameterEnabler", outputToDebug: true );
                return false;
            }
            else
            {
                return metricProvider.MetricHasArguments( metricName );
            }
        }

        public string GetMetric( string metric, string layoutLocation )
        {
            var (providerName, metricName) = SplitProviderAndMetricNames( metric, "AVX" );
            var metricProvider = _metrics.FirstOrDefault( provider => provider.Name == providerName );
            if ( metricProvider == null )
            {
                Record.Error( $"Unsupported metric '{metric}' (parsed as '{providerName}.{metricName}')", "ParameterEnabler", outputToDebug: true );
            }
            else
            {
                // PENDING: If any Metric is added to any of the MetricProviders that has a new argument name, the value must be provided here.
                var context = new Dictionary<string, object>
                {
                    { "layoutLocation", layoutLocation },
                    { "propulsionLineLocation", Parameter.ConvertToPropulsionLineLocation( layoutLocation ) },
                    { "electricalSystemScope", _layout.ExtractElectricalSystemScope( layoutLocation ) },
                    { "electricalSystemInterfaceIndex", _layout.ExtractElectricalSystemInterfaceIndex( layoutLocation ) }
                };

                return metricProvider.GetMetric( metricName, context );
            }

            return null;
        }

        private static (string, string) SplitProviderAndMetricNames( string metric, string defaultProviderName )
        {
            if ( string.IsNullOrEmpty( metric ) ||
                 metric.StartsWith( ProviderNameDelimiter.ToString() ) ||
                 metric.EndsWith( ProviderNameDelimiter.ToString() ) )
            {
                // Bad format: empty, or empty provider name, or empty metric name.
                // Unspecified provider name (no . at all) is not the same as an empty provider name.
                return (string.Empty, string.Empty);
            }

            string[] tokens = metric.Split( ProviderNameDelimiter );
            if ( tokens.Length > 2 )
            {
                // Bad format: Too many '.'s
                return (string.Empty, string.Empty);
            }
            else if ( tokens.Length == 2 )
            {
                // 2: [providerName, metricName]
                return (tokens[0], tokens[1]);
            }
            else
            {
                // 1: [metricName] (use the defaultProviderName)
                return (defaultProviderName, tokens[0]);
            }
        }
    }
}
