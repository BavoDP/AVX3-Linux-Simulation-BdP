using System;
using HamJet.MVVM;
using HJDataUtilities;

namespace Launcher.ViewModel
{
    public class UserEnvironment
    {
        public event EventHandler<EventArgs> HandleEnvironmentChanged;

        private readonly LauncherSettings _settings;

        public UserEnvironment()
        {
            _settings = ProcessHelpers.LoadSettings<LauncherSettings>().Value;

            this.Environment = _settings.Environment ?? string.Empty;
        }

        public string Environment
        {
            get => _settings.Environment;

            set
            {
                if ( _settings.Environment != value )
                {
                    _settings.Environment = value;
                    JsonHelpers.SaveAppSetting( _settings );
                    this.HandleEnvironmentChanged?.Invoke( this, EventArgs.Empty );
                }
            }
        }
    }
}
