using System;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;

namespace AVX3.PCUEmulator.ViewModel
{
    public class PCUEmulatorViewModel : BasePCUEmulatorViewModel
    {
        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCUEmulatorViewModel( UInt32 unitInstance, string uiPipeName, int location )
        {
            string PCUUmainHALFilePath = base.GetHALFilePath( "PCUmain" );
            string PCUbackupHALFilePath = base.GetHALFilePath( "PCUbackup" );

            string LCUmainHALFilePath = base.GetHALFilePath( "LCUmain" );

            try
            {
                // PCUmain micro A
                base.InitialisePCUmainMicros( PCUUmainHALFilePath, unitInstance );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR_IN_A_24V", this.MainAMicro.ADCChannel( "PWR", "PWR_IN_A_VBUS_24V_F4" ),
                                                                                        36, Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR_IN_B_24V", this.MainAMicro.ADCChannel( "PWR", "PWR_IN_B_VBUS_24V_F4" ),
                                                                                        36, Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );

                // PCUmain micro B
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR_IN_A_24V", this.MainBMicro.ADCChannel( "PWR", "PWR_IN_A_VBUS_24V_F4" ),
                                                                                        36, Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR_IN_B_24V", this.MainBMicro.ADCChannel( "PWR", "PWR_IN_B_VBUS_24V_F4" ),
                                                                                        36, Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );

                // Link between PCUmain A and PCUmain B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART3" ), this.MainBMicro.USART( "USART3" ) );

                // PCUbackup micro
                base.InitialisePCUbackupMicro( PCUbackupHALFilePath, unitInstance );

                // Link between PCUbackup and PCUmain
                this.BackupMainAUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART1" ), this.BackupMicro.USART( "USART3" ) );
                this.BackupMainBUSARTLink = new USARTLinkViewModel( this.MainBMicro.USART( "USART1" ), this.BackupMicro.USART( "USART6" ) );

                this.BackupGreenStatusLED = new LEDViewModel( LEDColour.Green, this.BackupMicro.IOPin( "GPIOC", "LED_GRN_BK" ) );
                this.BackupRedStatusLED = new LEDViewModel( LEDColour.Red, this.BackupMicro.IOPin( "GPIOC", "LED_RED_BK" ) );

                this.BackupMicroAndInterfaces = new MicroAndInterfacesViewModel( this.BackupMicro );
                this.BackupMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.BackupGreenStatusLED, this.BackupRedStatusLED ) );
                this.BackupMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_BK", this.BackupMicro.ADCChannel( "ADC1", "MON_5V_BK" ), 6.6, 3.3, 1000, 1000 ) );

                // LCU Local Control
                base.InitialiseLCULocalControl( LCUmainHALFilePath, unitInstance, "USART6", this );

                this.SinkMultiplexer = new SinkMultiplexerViewModel( this.MainAMicro.IOPin( "GPIOD", "MUX_REQ" ),
                                                                     this.MainAMicro.IOPin( "GPIOD", "MUX_MON" ),
                                                                     this.MainAMicro.IOPin( "GPIOD", "MUX_NOREQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOD", "MUX_REQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOD", "MUX_MON" ),
                                                                     this.MainBMicro.IOPin( "GPIOD", "MUX_NOREQ" ) );

                this.GearboxActuator = new V1GearboxActuatorViewModel( this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "G", "G_SEL_X" ),
                                                                       this.MainAMicro.IOPin( "G", "G_SEL_Y" ),
                                                                       this.MainBMicro.IOPin( "G", "G_SEL_X" ),
                                                                       this.MainBMicro.IOPin( "G", "G_SEL_Y" ) );

                this.GearboxInterface = new GearboxInterfaceViewModel( this.MainAMicro.IOPin( "G", "GB_DRV_FB" ),
                                                                       this.MainAMicro.IOPin( "G", "GB_NEUT_FB" ),
                                                                       this.MainAMicro.IOPin( "G", "GB_BACK_FB" ),
                                                                       this.MainAMicro.IOPin( "G", "SHIFT_INHIBIT1" ),
                                                                       this.MainAMicro.IOPin( "G", "SHIFT_INHIBIT2" ),
                                                                       this.MainAMicro.ADCChannel( "G", "GB_DRV_VSENSE" ),
                                                                       this.MainAMicro.ADCChannel( "G", "GB_NEUT_VSENSE" ),
                                                                       this.MainAMicro.ADCChannel( "G", "GB_BACK_VSENSE" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_DRV_FB" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_NEUT_FB" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_BACK_FB" ),
                                                                       this.MainBMicro.IOPin( "G", "SHIFT_INHIBIT1" ),
                                                                       this.MainBMicro.IOPin( "G", "SHIFT_INHIBIT2" ),
                                                                       this.MainBMicro.ADCChannel( "G", "GB_DRV_VSENSE" ),
                                                                       this.MainBMicro.ADCChannel( "G", "GB_NEUT_VSENSE" ),
                                                                       this.MainBMicro.ADCChannel( "G", "GB_BACK_VSENSE" ) );

                // Engine Interface
                var throttleSelectControl = new DualGPIOSinkViewModel( "Throttle Select Control",
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "T", "TH_SELECT" ),
                                                                       this.MainBMicro.IOPin( "T", "TH_SELECT" ) );

                var primaryThrottle = new ThrottleInterfaceViewModel( "Primary Throttle",
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.DACChannel( "T_P", "T_P_DAC1" ),
                                                                       this.MainBMicro.DACChannel( "T_P", "T_P_DAC1" ),
                                                                       this.MainAMicro.DACChannel( "T_P", "T_P_DAC2" ),
                                                                       this.MainBMicro.DACChannel( "T_P", "T_P_DAC2" ),
                                                                       this.MainAMicro.AACChannel( "T_P", "T_P_xOUT_DRIVE" ),
                                                                       this.MainBMicro.AACChannel( "T_P", "T_P_xOUT_DRIVE" ),
                                                                       this.MainAMicro.PWMChannel( "TIM1", "T_P_DAC_SW" ),
                                                                       this.MainBMicro.PWMChannel( "TIM1", "T_P_DAC_SW" ),
                                                                       this.MainAMicro.PWMChannel( "TIM1", "T_P_OPEN_D" ),
                                                                       this.MainBMicro.PWMChannel( "TIM1", "T_P_OPEN_D" ),
                                                                       this.MainAMicro.IOPin( "GPIOE", "T_P_OUT_EN" ),
                                                                       this.MainBMicro.IOPin( "GPIOE", "T_P_OUT_EN" ),
                                                                       this.MainAMicro.IOPin( "GPIOE", "T_P_IDLE_SW" ),
                                                                       this.MainBMicro.IOPin( "GPIOE", "T_P_IDLE_SW" ),
                                                                       this.MainAMicro.IOPin( "GPIOE", "T_P_PWR_EN" ),
                                                                       this.MainBMicro.IOPin( "GPIOE", "T_P_PWR_EN" ),
                                                                       this.MainAMicro.ADCChannel( "T_P", "T_P_MON_VOUT" ),
                                                                       this.MainBMicro.ADCChannel( "T_P", "T_P_MON_VOUT" ),
                                                                       null, null, null, null,
                                                                       MonitorType.PCUv1AD7327 );

                var secondaryThrottle = new ThrottleInterfaceViewModel( "Secondary Throttle",
                                                                        this.SinkMultiplexer,
                                                                        this.MainAMicro.DACChannel( "T_S", "T_S_DAC1" ),
                                                                        this.MainBMicro.DACChannel( "T_S", "T_S_DAC1" ),
                                                                        this.MainAMicro.DACChannel( "T_S", "T_S_DAC2" ),
                                                                        this.MainBMicro.DACChannel( "T_S", "T_S_DAC2" ),
                                                                        this.MainAMicro.AACChannel( "T_S", "T_S_xOUT_DRIVE" ),
                                                                        this.MainBMicro.AACChannel( "T_S", "T_S_xOUT_DRIVE" ),
                                                                        this.MainAMicro.PWMChannel( "TIM9", "T_S_DAC_SW" ),
                                                                        this.MainBMicro.PWMChannel( "TIM9", "T_S_DAC_SW" ),
                                                                        this.MainAMicro.PWMChannel( "TIM9", "T_S_OPEN_D" ),
                                                                        this.MainBMicro.PWMChannel( "TIM9", "T_S_OPEN_D" ),
                                                                        this.MainAMicro.IOPin( "GPIOE", "T_S_OUT_EN" ),
                                                                        this.MainBMicro.IOPin( "GPIOE", "T_S_OUT_EN" ),
                                                                        this.MainAMicro.IOPin( "GPIOE", "T_S_IDLE_SW" ),
                                                                        this.MainBMicro.IOPin( "GPIOE", "T_S_IDLE_SW" ),
                                                                        this.MainAMicro.IOPin( "GPIOE", "T_S_PWR_EN" ),
                                                                        this.MainBMicro.IOPin( "GPIOE", "T_S_PWR_EN" ),
                                                                        this.MainAMicro.ADCChannel( "T_S", "T_S_MON_VOUT" ),
                                                                        this.MainBMicro.ADCChannel( "T_S", "T_S_MON_VOUT" ),
                                                                        null, null, null, null,
                                                                        MonitorType.PCUv1AD7327 );

                var incThrottle = new DualGPIOSinkViewModel( "Throttle INC",
                                                              this.SinkMultiplexer,
                                                              this.MainAMicro.IOPin( "T", "T_INC_SW" ),
                                                              this.MainBMicro.IOPin( "T", "T_INC_SW" ) );

                var decThrottle = new DualGPIOSinkViewModel( "Throttle DEC",
                                                             this.SinkMultiplexer,
                                                             this.MainAMicro.IOPin( "T", "T_DEC_SW" ),
                                                             this.MainBMicro.IOPin( "T", "T_DEC_SW" ) );

                var engineStartInterlock = new DualGPIOSinkViewModel( "Start Interlock",
                                                                      this.SinkMultiplexer,
                                                                      this.MainAMicro.IOPin( "T", "ENG_START_EN" ),
                                                                      this.MainBMicro.IOPin( "T", "ENG_START_EN" ) );

                var engineInLocal = new SharedGPIOInputViewModel( "In Local",
                                                                  this.MainAMicro.IOPin( "T", "ENG_LOCAL" ),
                                                                  this.MainBMicro.IOPin( "T", "ENG_LOCAL" ) );

                var engineRunning = new SharedGPIOInputViewModel( "Engine running",
                                                                    this.MainAMicro.IOPin( "T", "ENG_RUN" ),
                                                                    this.MainBMicro.IOPin( "T", "ENG_RUN" ) );

                var engine = new ShaftViewModel( "Engine RPM",
                                                  this.MainAMicro.CaptureChannel( "TIM4", "ENG_RUNNING" ),
                                                  this.MainBMicro.CaptureChannel( "TIM4", "ENG_RUNNING" ) );

                var engineShiftInhibitOrDisengage = new SharedGPIOInputViewModel( "Gearbox Shift Inhibit/Disengage",
                                                                                  this.MainAMicro.IOPin( "G", "SHIFT_INHIBIT2" ),
                                                                                  this.MainBMicro.IOPin( "G", "SHIFT_INHIBIT2" ) );

                var biasPotentiometers = new DualBiasPotentiometerViewModel( "Bias Potentiometers",
                                                                             this.SinkMultiplexer,
                                                                             this.MainAMicro.PotentiometerChannel( "T_P", "T_P_BIAS_OUT" ),
                                                                             this.MainAMicro.PotentiometerChannel( "T_S", "T_S_BIAS_OUT" ),
                                                                             this.MainBMicro.PotentiometerChannel( "T_P", "T_P_BIAS_OUT" ),
                                                                             this.MainBMicro.PotentiometerChannel( "T_S", "T_S_BIAS_OUT" ) );

                this.EngineInterface = new EngineInterfaceViewModel( throttleSelectControl,
                                                                     primaryThrottle,
                                                                     secondaryThrottle,
                                                                     incThrottle,
                                                                     decThrottle,
                                                                     engineStartInterlock,
                                                                     engineInLocal,
                                                                     engineRunning,
                                                                     engine,
                                                                     engineShiftInhibitOrDisengage,
                                                                     biasPotentiometers,
                                                                     // PCU-v1 does not have Enable Alternate pins
                                                                     null, null );

                this.KeySwitchInterface = new KeySwitchInterfaceViewModel( this.MainAMicro.IOPin( "GPIOD", "KEY_ON" ),
                                                                           this.MainBMicro.IOPin( "GPIOD", "KEY_ON" ) );

                this.InterlocksOverride = new SharedGPIOInputViewModel( "Interlocks Override",
                                                                        this.MainAMicro.IOPin( "GPIOD", "OVERRIDE" ),
                                                                        this.MainBMicro.IOPin( "GPIOD", "OVERRIDE" ) );

                this.PowerSupply = new PowerSupplyViewModel( this.SinkMultiplexer,
                                                             this.MainAMicro.IOPin( "GPIOC", "PWR_EN" ),
                                                             this.MainBMicro.IOPin( "GPIOC", "PWR_EN" ),
                                                             null, null );

                this.EmergencyDisengageInterface = new EmergencyDisengageInterfaceViewModel( this.MainAMicro.IOPin( "T", "ROLLOVER" ),
                                                                                             this.MainAMicro.IOPin( "T", "ENG_DISENGAGE" ),
                                                                                             this.MainBMicro.IOPin( "T", "ROLLOVER" ),
                                                                                             this.MainBMicro.IOPin( "T", "ENG_DISENGAGE" ) );
                this.ConnectEngineGearboxLoom( location );

                _inputManager = new IPCInputManager( uiPipeName );

            }
            catch ( Exception e )
            {
                base.Exception.PopulateWith( e );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        // NOTE: BK - THE V1 PCU Emulator does not currently support Power Override
        // public SharedGPIOInputViewModel LocalPowerOverride { get; private set; }
    }
}
