using System;
using System.Windows;
using System.Windows.Input;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

using System.Collections.ObjectModel;

namespace AVX3.BIUEmulator.ViewModel
{
    public class BIUEmulatorViewModel : HWEmulatorViewModel
    {
        private Collection<KeyBinding> _keyBindings;

        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public BIUEmulatorViewModel( UInt32 unitInstance, string uiPipeName )
        {
            try
            {
                this.MainMicro = new MicroViewModel( base.GetHALFilePath( "BIUmain" ), unitInstance, 0 );

                this.MainGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainMicro.IOPin( "GPIOC", "LED_GREEN" ) );
                this.MainRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainMicro );
                this.MainMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "Micro Status", this.MainGreenStatusLED, this.MainRedStatusLED ) );
                this.MainMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );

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

                this.DriveLED = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP5" ) );
                this.NeutralLED = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP6" ) );
                this.BackflushLED = new PWMLEDViewModel( LEDColour.Orange, this.MainMicro.PWMChannel( "LED", "LED_LAMP7" ) );

                this.FeedbackTrackbar = new DualTrackbarViewModel( String.Empty, new PWMLEDViewModel( LEDColour.Orange, this.MainMicro.PWMChannel( "LED", "LED_LAMP2" ) ) );

                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR2_1" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR2_2" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR2_3" ) ) );
                this.FeedbackTrackbar.AddXPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR2_4" ) ) );

                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR1_1" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR1_2" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR1_3" ) ) );
                this.FeedbackTrackbar.AddXNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR1_4" ) ) );

                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR3_1" ) ) );
                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR3_2" ) ) );
                this.FeedbackTrackbar.AddYPLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR3_3" ) ) );

                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR4_1" ) ) );
                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR4_2" ) ) );
                this.FeedbackTrackbar.AddYNLED( new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_TRACKBAR4_3" ) ) );

                var backupActiveLampLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP1_A" ) );
                var backupActiveLampLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP1_B" ) );
                this.BackupActiveLamp = new DoubleLEDLampViewModel( "Active", backupActiveLampLEDA, backupActiveLampLEDB );

                var faultLampLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP3_A" ) );
                var faultLampLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP3_B" ) );
                this.FaultLamp = new DoubleLEDLampViewModel( "Fault", faultLampLEDA, faultLampLEDB );

                var inLocalLampLEDA = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP4_A" ) );
                var inLocalLampLEDB = new PWMLEDViewModel( LEDColour.White, this.MainMicro.PWMChannel( "LED", "LED_LAMP4_B" ) );
                this.InLocalLamp = new DoubleLEDLampViewModel( "Local", inLocalLampLEDA, inLocalLampLEDB );

                _inputManager = new IPCInputManager( uiPipeName );
                _inputManager.Register( AutomationIdentifier.MainAGreenLED, this.MainGreenStatusLED );
                _inputManager.Register( AutomationIdentifier.MainARedLED, this.MainRedStatusLED );
                _inputManager.Register( AutomationIdentifier.BIUDriveLED, this.DriveLED );
                _inputManager.Register( AutomationIdentifier.BIUNeutralLED, this.NeutralLED );
                _inputManager.Register( AutomationIdentifier.BIUBackflushLED, this.BackflushLED );

                // PENDING: Currently only using the LED A. This can be updated to use LED B as well.
                _inputManager.Register( AutomationIdentifier.BIUBackupOnOffAvailabilityLED, backupOnOffButtonLEDA );
                _inputManager.Register( AutomationIdentifier.BIUIncrementRPMAvailabilityLED, incrementRPMButtonLEDA );
                _inputManager.Register( AutomationIdentifier.BIUDecrementRPMAvailabilityLED, decrementRPMButtonLEDA );
                _inputManager.Register( AutomationIdentifier.BIUIncrementSteeringAvailabilityLED, incrementSteeringButtonLEDA );
                _inputManager.Register( AutomationIdentifier.BIUDecrementSteeringAvailabilityLED, decrementSteeringButtonLEDA );
                _inputManager.Register( AutomationIdentifier.BIUIncrementReverseAvailabilityLED, incrementReverseButtonLEDA );
                _inputManager.Register( AutomationIdentifier.BIUDecrementReverseAvailabilityLED, decrementReverseButtonLEDA );
                _inputManager.Register( AutomationIdentifier.BIUGearboxAvailabilityLED, gearboxButtonLEDA );
                _inputManager.Register( AutomationIdentifier.BIUBackupActiveLamp, backupActiveLampLEDA );
                _inputManager.Register( AutomationIdentifier.BIUFaultLamp, faultLampLEDA );
                _inputManager.Register( AutomationIdentifier.BIUInLocalLamp, inLocalLampLEDA );

                // add buttons
                _inputManager.Register( AutomationIdentifier.BIUBackupOnOffButton, backupOnOffButton );
                _inputManager.Register( AutomationIdentifier.BIUIncrementRPMButton, incrementRPMButton );
                _inputManager.Register( AutomationIdentifier.BIUDecrementRPMButton, decrementRPMButton );
                _inputManager.Register( AutomationIdentifier.BIUIncrementSteeringButton, incrementSteeringButton );
                _inputManager.Register( AutomationIdentifier.BIUDecrementSteeringButton, decrementSteeringButton );
                _inputManager.Register( AutomationIdentifier.BIUIncrementReverseButton, incrementReverseButton );
                _inputManager.Register( AutomationIdentifier.BIUDecrementReverseButton, decrementReverseButton );
                _inputManager.Register( AutomationIdentifier.BIUGearboxButton, gearboxButton );

            }
            catch ( Exception e )
            {
                base.Exception = new ExceptionViewModel();
                base.Exception.PopulateWith( e );
            }
        }

        public void UpdateArrowKeyBindings( )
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

        public MicroViewModel MainMicro { get; private set; }


        public LEDViewModel MainGreenStatusLED { get; private set; }

        public LEDViewModel MainRedStatusLED { get; private set; }


        public MicroAndInterfacesViewModel MainMicroAndInterfaces { get; private set; }



        public SharedDoubleLEDIlluminatedButtonViewModel BackupOnOffButton { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel IncrementRPMButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel DecrementRPMButton { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel IncrementSteeringButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel DecrementSteeringButton { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel IncrementReverseButton { get; private set; }

        public SharedDoubleLEDIlluminatedButtonViewModel DecrementReverseButton { get; private set; }


        public SharedDoubleLEDIlluminatedButtonViewModel ChangeGearboxStateButton { get; private set; }


        public PWMLEDViewModel DriveLED { get; private set; }

        public PWMLEDViewModel NeutralLED { get; private set; }

        public PWMLEDViewModel BackflushLED { get; private set; }


        public DualTrackbarViewModel FeedbackTrackbar { get; private set; }


        public DoubleLEDLampViewModel BackupActiveLamp { get; private set; }

        public DoubleLEDLampViewModel FaultLamp { get; private set; }

        public DoubleLEDLampViewModel InLocalLamp { get; private set; }
    }
}
