using HamJet.MVVM.ViewModel;

namespace HamJet.HWEmulation.ViewModel
{
    /// <summary>
    /// WPF-facing button: adds the UI commands on top of the portable button logic.
    /// </summary>
    public abstract class BaseButtonViewModel : ButtonEmulatorBase
    {
        public BaseButtonViewModel( string label, double fullScaleVoltage, double resolution )
            : base( fullScaleVoltage, resolution )
        {
            this.PressCommand = new CommandViewModel( label, new RelayCommand( param => this.PressFromPointer() ) );
            this.KeyboardPressCommand = new CommandViewModel( label, new RelayCommand( param => this.PressFromKeyboard() ) );
        }

        public CommandViewModel PressCommand { get; private set; }
        public CommandViewModel KeyboardPressCommand { get; private set; }
    }
}
