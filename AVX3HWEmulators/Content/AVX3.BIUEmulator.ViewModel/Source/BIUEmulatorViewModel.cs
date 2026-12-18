using System;
using System.Windows;
using System.Windows.Input;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

using System.Collections.ObjectModel;
using AVX3.BIUEmulator.Model;

namespace AVX3.BIUEmulator.ViewModel
{
    public class BIUEmulatorViewModel : HWEmulatorViewModel
    {
        private Collection<KeyBinding> _keyBindings;

        private BIUEmulatorModel _model;
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public BIUEmulatorViewModel( UInt32 unitInstance, string uiPipeName )
        {
            _model = new BIUEmulatorModel( unitInstance, uiPipeName );
            if ( _model.InitialisationException != null )
            {
                base.Exception = new ExceptionViewModel();
                base.Exception.PopulateWith( _model.InitialisationException );
            }

            var backupActiveLampLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP1_A" ) );
            var backupActiveLampLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP1_B" ) );
            this.BackupActiveLamp = new DoubleLEDLampViewModel( "Active", backupActiveLampLEDA, backupActiveLampLEDB );

            var faultLampLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP3_A" ) );
            var faultLampLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP3_B" ) );
            this.FaultLamp = new DoubleLEDLampViewModel( "Fault", faultLampLEDA, faultLampLEDB );

            var inLocalLampLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP4_A" ) );
            var inLocalLampLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP4_B" ) );
            this.InLocalLamp = new DoubleLEDLampViewModel( "Local", inLocalLampLEDA, inLocalLampLEDB );

            var backupOnOffButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC1", "BTN1" ), null, HMISymbolDatabase.PowerSymbol );
            var backupOnOffButtonLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN1_A" ) );
            var backupOnOffButtonLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN1_B" ) );
            var backupOnOffAvailability = new DoubleLEDLampViewModel( String.Empty, backupOnOffButtonLEDA, backupOnOffButtonLEDB );
            this.BackupOnOffButton = new SharedDoubleLEDIlluminatedButtonViewModel( backupOnOffButton, backupOnOffAvailability );

            var incrementRPMButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC1", "BTN2" ), null, HMISymbolDatabase.PlusSymbol );
            var incrementRPMButtonLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN2_A" ) );
            var incrementRPMButtonLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN2_B" ) );
            var incrementRPMAvailability = new DoubleLEDLampViewModel( String.Empty, incrementRPMButtonLEDA, incrementRPMButtonLEDB );
            this.IncrementRPMButton = new SharedDoubleLEDIlluminatedButtonViewModel( incrementRPMButton, incrementRPMAvailability );

            var decrementRPMButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC1", "BTN3" ), null, HMISymbolDatabase.MinusSymbol );
            var decrementRPMButtonLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN3_A" ) );
            var decrementRPMButtonLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN3_B" ) );
            var decrementRPMAvailability = new DoubleLEDLampViewModel( String.Empty, decrementRPMButtonLEDA, decrementRPMButtonLEDB );
            this.DecrementRPMButton = new SharedDoubleLEDIlluminatedButtonViewModel( decrementRPMButton, decrementRPMAvailability );

            var incrementSteeringButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN5" ), null, HMISymbolDatabase.RightArrow );
            var incrementSteeringButtonLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN5_A" ) );
            var incrementSteeringButtonLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN5_B" ) );
            var incrementSteeringAvailability = new DoubleLEDLampViewModel( String.Empty, incrementSteeringButtonLEDA, incrementSteeringButtonLEDB );
            this.IncrementSteeringButton = new SharedDoubleLEDIlluminatedButtonViewModel( incrementSteeringButton, incrementSteeringAvailability );

            var decrementSteeringButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC1", "BTN4" ), null, HMISymbolDatabase.LeftArrow );
            var decrementSteeringButtonLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN4_A" ) );
            var decrementSteeringButtonLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN4_B" ) );
            var decrementSteeringAvailability = new DoubleLEDLampViewModel( String.Empty, decrementSteeringButtonLEDA, decrementSteeringButtonLEDB );
            this.DecrementSteeringButton = new SharedDoubleLEDIlluminatedButtonViewModel( decrementSteeringButton, decrementSteeringAvailability );

            var incrementReverseButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN6" ), null, HMISymbolDatabase.UpArrow );
            var incrementReverseButtonLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN6_A" ) );
            var incrementReverseButtonLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN6_B" ) );
            var incrementReverseAvailability = new DoubleLEDLampViewModel( String.Empty, incrementReverseButtonLEDA, incrementReverseButtonLEDB );
            this.IncrementReverseButton = new SharedDoubleLEDIlluminatedButtonViewModel( incrementReverseButton, incrementReverseAvailability );

            var decrementReverseButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN7" ), null, HMISymbolDatabase.DownArrow );
            var decrementReverseButtonLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN7_A" ) );
            var decrementReverseButtonLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN7_B" ) );
            var decrementReverseAvailability = new DoubleLEDLampViewModel( String.Empty, decrementReverseButtonLEDA, decrementReverseButtonLEDB );
            this.DecrementReverseButton = new SharedDoubleLEDIlluminatedButtonViewModel( decrementReverseButton, decrementReverseAvailability );

            var gearboxButton = new SharedButtonViewModel( this.MainMicro.ADCChannel( "ADC2", "BTN8" ), null, HMISymbolDatabase.GearSymbol );
            var gearboxButtonLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN8_A" ) );
            var gearboxButtonLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_BTN8_B" ) );
            var gearboxAvailability = new DoubleLEDLampViewModel( String.Empty, gearboxButtonLEDA, gearboxButtonLEDB );
            this.ChangeGearboxStateButton = new SharedDoubleLEDIlluminatedButtonViewModel( gearboxButton, gearboxAvailability );

            // PENDING: Currently only using the LED A. This can be updated to use LED B as well.
            _model.InputManager.Register( AutomationIdentifier.BIUBackupOnOffAvailabilityLED, backupOnOffButtonLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUIncrementRPMAvailabilityLED, incrementRPMButtonLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUDecrementRPMAvailabilityLED, decrementRPMButtonLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUIncrementSteeringAvailabilityLED, incrementSteeringButtonLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUDecrementSteeringAvailabilityLED, decrementSteeringButtonLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUIncrementReverseAvailabilityLED, incrementReverseButtonLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUDecrementReverseAvailabilityLED, decrementReverseButtonLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUGearboxAvailabilityLED, gearboxButtonLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUBackupActiveLamp, backupActiveLampLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUFaultLamp, faultLampLEDA );
            _model.InputManager.Register( AutomationIdentifier.BIUInLocalLamp, inLocalLampLEDA );

            // add buttons
            _model.InputManager.Register( AutomationIdentifier.BIUBackupOnOffButton, backupOnOffButton );
            _model.InputManager.Register( AutomationIdentifier.BIUIncrementRPMButton, incrementRPMButton );
            _model.InputManager.Register( AutomationIdentifier.BIUDecrementRPMButton, decrementRPMButton );
            _model.InputManager.Register( AutomationIdentifier.BIUIncrementSteeringButton, incrementSteeringButton );
            _model.InputManager.Register( AutomationIdentifier.BIUDecrementSteeringButton, decrementSteeringButton );
            _model.InputManager.Register( AutomationIdentifier.BIUIncrementReverseButton, incrementReverseButton );
            _model.InputManager.Register( AutomationIdentifier.BIUDecrementReverseButton, decrementReverseButton );
            _model.InputManager.Register( AutomationIdentifier.BIUGearboxButton, gearboxButton );


        }

        public void UpdateArrowKeyBindings()
        {
            // Map the buttons to keyboard keys so we can do multiple button presses in simulation.
            // BIU <-> NumPad Key
            // |--------------- -----|
            // |                [*]  |
            // |                     |
            // |   [7]               |
            // |                [9]  |
            // |                     |
            // |                     |
            // |                     |
            // |                     |
            // |         [8]         |
            // |                     |
            // |    [4]  [5]  [6]    |
            // |                     |
            // |         [2]         |
            // |---------------------|

            Application.Current.Dispatcher.Invoke( new Action( () =>
            {
                _keyBindings = new Collection<KeyBinding>()
                    {
                        new KeyBinding( this.BackupOnOffButton.BTN.KeyboardPressCommand.Command, Key.NumPad7, ModifierKeys.None ),
                        new KeyBinding( this.IncrementRPMButton.BTN.KeyboardPressCommand.Command, Key.Multiply, ModifierKeys.None ),
                        new KeyBinding( this.DecrementRPMButton.BTN.KeyboardPressCommand.Command, Key.NumPad9, ModifierKeys.None ),
                        new KeyBinding( this.IncrementReverseButton.BTN.KeyboardPressCommand.Command, Key.NumPad8, ModifierKeys.None ),
                        new KeyBinding( this.DecrementReverseButton.BTN.KeyboardPressCommand.Command, Key.NumPad2, ModifierKeys.None ),
                        new KeyBinding( this.IncrementSteeringButton.BTN.KeyboardPressCommand.Command, Key.NumPad6, ModifierKeys.None ),
                        new KeyBinding( this.DecrementSteeringButton.BTN.KeyboardPressCommand.Command, Key.NumPad4, ModifierKeys.None ),
                        new KeyBinding( this.ChangeGearboxStateButton.BTN.KeyboardPressCommand.Command, Key.NumPad5, ModifierKeys.None ),
                    };

                foreach ( var keyBinding in _keyBindings )
                {
                    Application.Current.MainWindow.InputBindings.Add( keyBinding );
                }
            } ) );
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public MicroViewModel MainMicro => _model.MainMicro;


        public LEDViewModel MainGreenStatusLED => _model.MainGreenStatusLED;

        public LEDViewModel MainRedStatusLED => _model.MainRedStatusLED;


        public MicroAndInterfacesViewModel MainMicroAndInterfaces => _model.MainMicroAndInterfaces;



        public SharedDoubleLEDIlluminatedButtonViewModel BackupOnOffButton { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel IncrementRPMButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel DecrementRPMButton { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel IncrementSteeringButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel DecrementSteeringButton { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel IncrementReverseButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel DecrementReverseButton { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel ChangeGearboxStateButton { get; private set; }


        public PWMLEDViewModel DriveLED => _model.DriveLED;

        public PWMLEDViewModel NeutralLED => _model.NeutralLED;

        public PWMLEDViewModel BackflushLED => _model.BackflushLED;


        public DualTrackbarViewModel FeedbackTrackbar => _model.FeedbackTrackbar;


        public DoubleLEDLampViewModel BackupActiveLamp { get; private set; }

        public DoubleLEDLampViewModel FaultLamp { get; private set; }

        public DoubleLEDLampViewModel InLocalLamp { get; private set; }
    }
}
