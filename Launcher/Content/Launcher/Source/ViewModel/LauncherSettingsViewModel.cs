using HamJet.MVVM.ViewModel;
using Launcher.ViewModel;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Launcher.ViewModel
{
    public class LauncherSettingsViewModel
    {
        private UserEnvironment _savedUserEnvironment;
        private string _userEnvironment;
        public delegate void CloseDelegate();

        private CloseDelegate _closeDelegate;

        public LauncherSettingsViewModel( UserEnvironment userEnvironment, CloseDelegate closeDelegate )
        {
            _savedUserEnvironment = userEnvironment;
            _userEnvironment = userEnvironment.Environment;
            _savedUserEnvironment.HandleEnvironmentChanged += OnEnvironmnetChanged;

            _closeDelegate = closeDelegate;

            this.OKCommand = new CommandViewModel( "OK", new RelayCommand( param => this.HandleOKCommand() ) );
        }

        private void OnEnvironmnetChanged( object sender, EventArgs e )
        {
            this.UserEnvironment = _savedUserEnvironment.Environment;
        }

        //public UserEnvironment UserEnvironment { get; private set; }

        public string UserEnvironment
        {
            get => _userEnvironment;

            set
            {
                _userEnvironment = value;
            }
        }

        public CommandViewModel OKCommand { get; private set; }

        private void HandleOKCommand()
        {
            _savedUserEnvironment.Environment = _userEnvironment;
            _closeDelegate?.Invoke();
        }
    }
}
