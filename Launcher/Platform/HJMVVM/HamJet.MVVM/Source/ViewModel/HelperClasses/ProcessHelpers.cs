using Microsoft.Extensions.DependencyInjection;
using Microsoft.Extensions.Hosting;
using Microsoft.Extensions.Options;

namespace HamJet.MVVM
{
    public static class ProcessHelpers
    {
        private static IHost _appHost;

        public static IHost LoadHost<SettingsT>() where SettingsT : class
        {
            if ( _appHost != null )
            {
                return _appHost;
            }

            _appHost = Microsoft.Extensions.Hosting.Host
                        .CreateDefaultBuilder()
                        .ConfigureServices( ( context, services ) =>
                        {
                            services.Configure<SettingsT>( context.Configuration.GetSection( typeof( SettingsT ).Name ) );
                        } ).Build();

            _appHost.Start();

            return _appHost;
        }

        public static IOptions<SettingsT> LoadSettings<SettingsT>() where SettingsT : class
        {
            if ( _appHost == null )
            {
                _ = LoadHost<SettingsT>();
            }

            return _appHost.Services.GetRequiredService<IOptions<SettingsT>>();
        }
    }
}
