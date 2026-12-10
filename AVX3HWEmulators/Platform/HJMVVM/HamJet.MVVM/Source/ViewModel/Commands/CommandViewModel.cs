using System;
using System.ComponentModel;
using System.Windows;
using System.Windows.Input;
using System.Threading;

namespace HamJet.MVVM.ViewModel
{
    /// <summary>
    /// Represents an actionable item displayed by a View.
    /// </summary>
    public class CommandViewModel : BaseViewModel
    {
        private string _initialToolTipText;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CommandViewModel( string displayName, ICommand command, string automationID = "", string initialToolTipText = "" )
            : base( displayName, automationID )
        {
            this.Command = command ?? throw new ArgumentNullException( "ICommand command argument can not be null" );

            _initialToolTipText = string.IsNullOrEmpty( initialToolTipText ) ? displayName : initialToolTipText;

            this.ToolTipText = _initialToolTipText;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public bool IsEnabled
        {
            get => field;
            set => base.SetProperty( ref field, value );
        } = true;

        public bool IsVisible
        {
            get => field;
            set => base.SetProperty( ref field, value );
        } = true;

        public ICommand Command { get; private set; }

        public string ToolTipText
        {
            get => field;
            set
            {
                if ( base.SetProperty( ref field, value ) )
                {
                    base.SignalPropertyChanged( nameof( this.ToolTipText ) );
                    base.SignalPropertyChanged( nameof( this.ToolTipVisibility ) );
                }
            }
        }

        public Visibility ToolTipVisibility => ( string.IsNullOrEmpty( this.ToolTipText ) ? Visibility.Hidden : Visibility.Visible );

        public void SetEnableWithDisableTooltip( bool enabled, string disableToolTip )
        {
            this.IsEnabled = enabled;
            this.ToolTipText = enabled ? _initialToolTipText : disableToolTip;
        }
    }

    public class IconCommandViewModel : CommandViewModel
    {
        private readonly string _enabledIconPath;
        private readonly string _disabledIconPath;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public IconCommandViewModel( string displayName,
                                     ICommand command,
                                     string iconPathRoot,
                                     string automationID = "",
                                     string initialToolTipText = "",
                                     bool useSingleIcon = false ) :
                                     base( displayName, command, automationID, initialToolTipText )
        {
            _enabledIconPath = useSingleIcon ? $"{iconPathRoot}.png" : $"{iconPathRoot}Enabled.png";
            _disabledIconPath = useSingleIcon ? $"{iconPathRoot}.png" : $"{iconPathRoot}Disabled.png";

            base.PropertyChanged += this.OnBasePropertyChanged;
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public virtual string IconPath => this.IsEnabled ? _enabledIconPath : _disabledIconPath;

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////

        private void OnBasePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == nameof( CommandViewModel.IsEnabled ) )
            {
                this.SignalPropertyChanged( nameof( this.IconPath ) );
            }
        }
    }


    public class HighlightableCommandViewModel : CommandViewModel
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public HighlightableCommandViewModel( string displayName,
                                              ICommand command,
                                              string automationID = "",
                                              string initialToolTipText = "" ) :
                                              base( displayName, command, automationID, initialToolTipText )
        {}

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public bool IsHighlighted
        {
            get => field;
            set => base.SetProperty( ref field, value );
        } = false;
    }

    public class ToggleCommandViewModel : IconCommandViewModel
    {
        private readonly string _iconPathRoot;
        private string _selectedIconPath;
        private bool _inTransition;
        private readonly Timer _tickTimer;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ToggleCommandViewModel( string displayName, ICommand command, string iconPathRoot = "",
                                       string automationID = "", string initialTooltipText = "" )
            : base( displayName, command, iconPathRoot, automationID, initialTooltipText )
        {
            _iconPathRoot = iconPathRoot;
            _selectedIconPath = $"{iconPathRoot}Selected.png";

            _tickTimer = new Timer( this.OnTick, null, Timeout.Infinite, Timeout.Infinite );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public override string IconPath => this.IsSelected || _inTransition ? _selectedIconPath : base.IconPath;

        public bool IsSelected
        {
            get => field;
            set
            {
                if ( base.SetProperty( ref field, value ) )
                {
                    base.SignalPropertyChanged( nameof( this.IconPath ) );
                }
            }
        } = false;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void StartTransition()
        {
            _inTransition = true;
            _tickTimer.Change( 0, 500 );
        }

        public void StopTransition()
        {
            _inTransition = false;
            _tickTimer.Change( Timeout.Infinite, Timeout.Infinite );
            _selectedIconPath = $"{_iconPathRoot}Selected.png";
            base.SignalPropertyChanged( nameof( this.IconPath ) );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void OnTick( object state )
        {
            if ( _selectedIconPath.ToLowerInvariant().Contains( "enabled" ) )
            {
                _selectedIconPath = $"{_iconPathRoot}Selected.png";
            }
            else
            {
                _selectedIconPath = $"{_iconPathRoot}Enabled.png";
            }

            base.SignalPropertyChanged( nameof( this.IconPath ) );
        }
    }
}
