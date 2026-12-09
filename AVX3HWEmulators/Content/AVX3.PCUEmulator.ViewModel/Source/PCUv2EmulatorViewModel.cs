using System;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.HWEmulation.ViewModel.HelperClasses;
using System.Collections.Generic;

namespace AVX3.PCUEmulator.ViewModel
{
    public class PCUv2EmulatorViewModel : BasePCUEmulatorViewModel
    {

        private IPCInputManager _inputManager;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCUv2EmulatorViewModel( UInt32 unitInstance, string uiPipeName, int location, string guiDir )
        {
            string PCUUmainV2HALFilePath = base.GetHALFilePath( "PCUmain", "h200" );
            string PCUbackupV2HALFilePath = base.GetHALFilePath( "PCUbackup", "h200" );

            string LCUmainHALFilePath = base.GetHALFilePath( "LCUmain" );

            try
            {
                // PCUmain micro A
                base.InitialisePCUmainMicros( PCUUmainV2HALFilePath, unitInstance );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );

                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );

                // PWR_IN_A/B_24V are also used by the battery input changes may affect that code as well.
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR_IN_A_24V", this.MainAMicro.ADCChannel( "PWR", "PWR_IN_A_VBUS_24V_S2" ),
                                                                                        36, Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR_IN_B_24V", this.MainAMicro.ADCChannel( "PWR", "PWR_IN_B_VBUS_24V_S2" ),
                                                                                        36, Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );

                // PCUmain micro B
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );

                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR_IN_A_24V", this.MainBMicro.ADCChannel( "PWR", "PWR_IN_A_VBUS_24V_S2" ),
                                                                                        36, Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR_IN_B_24V", this.MainBMicro.ADCChannel( "PWR", "PWR_IN_B_VBUS_24V_S2" ),
                                                                                        36, Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );

                // Link between PCUmain-v2 A and PCUmain-v2 B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART3" ), this.MainBMicro.USART( "USART3" ) );

                // PCUbackup-v2 micro
                base.InitialisePCUbackupMicro( PCUbackupV2HALFilePath, unitInstance );

                // Link between PCUbackup and PCUmain
                this.BackupMainAUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART1" ), this.BackupMicro.USART( "USART3" ) );
                this.BackupMainBUSARTLink = new USARTLinkViewModel( this.MainBMicro.USART( "USART1" ), this.BackupMicro.USART( "USART6" ) );

                this.BackupGreenStatusLED = new LEDViewModel( LEDColour.Green, this.BackupMicro.IOPin( "GPIOC", "LED_GRN_BK" ) );
                this.BackupRedStatusLED = new LEDViewModel( LEDColour.Red, this.BackupMicro.IOPin( "GPIOC", "LED_RED_BK" ) );

                this.BackupMicroAndInterfaces = new MicroAndInterfacesViewModel( this.BackupMicro );
                this.BackupMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.BackupGreenStatusLED, this.BackupRedStatusLED ) );
                this.BackupMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_BK", this.BackupMicro.ADCChannel( "ADC1", "MON_5V_BK" ), 6.6, 3.3, 1000, 1000 ) );

                // LCU Local Control
                base.InitialiseLCULocalControl( LCUmainHALFilePath, unitInstance, "USART6", this, guiDir, uiPipeName );

                this.SinkMultiplexer = new SinkMultiplexerViewModel( this.MainAMicro.IOPin( "GPIOD", "MUX_REQ" ),
                                                                     this.MainAMicro.IOPin( "GPIOA", "MUX_MON" ),
                                                                     this.MainAMicro.IOPin( "GPIOD", "MUX_IS_REQD" ),
                                                                     this.MainBMicro.IOPin( "GPIOD", "MUX_REQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOA", "MUX_MON" ),
                                                                     this.MainBMicro.IOPin( "GPIOD", "MUX_IS_REQD" ),
                                                                     false );

                this.GearboxActuator = new V2GearboxActuatorViewModel( this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "G", "GB_NEUT" ),
                                                                       this.MainAMicro.IOPin( "G", "GB_DRV" ),
                                                                       this.MainAMicro.IOPin( "G", "GB_BACK" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_NEUT" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_DRV" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_BACK" ) );

                this.GearboxInterface = new GearboxInterfaceViewModel( this.MainAMicro.IOPin( "G", "GB_DRV_FB" ),
                                                                       this.MainAMicro.IOPin( "G", "GB_NEUT_FB" ),
                                                                       this.MainAMicro.IOPin( "G", "GB_BACK_FB" ),
                                                                       this.MainAMicro.IOPin( "G", "SHIFT_INHIBIT1" ),
                                                                       this.MainAMicro.IOPin( "G", "SHIFT_INHIBIT2" ),
                                                                       this.MainAMicro.ADCChannel( "G", "GB_DRIVE_VSENSE" ),
                                                                       this.MainAMicro.ADCChannel( "G", "GB_NEUTRAL_VSENSE" ),
                                                                       this.MainAMicro.ADCChannel( "G", "GB_BACKFLUSH_VSENSE" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_DRV_FB" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_NEUT_FB" ),
                                                                       this.MainBMicro.IOPin( "G", "GB_BACK_FB" ),
                                                                       this.MainBMicro.IOPin( "G", "SHIFT_INHIBIT1" ),
                                                                       this.MainBMicro.IOPin( "G", "SHIFT_INHIBIT2" ),
                                                                       this.MainBMicro.ADCChannel( "G", "GB_DRIVE_VSENSE" ),
                                                                       this.MainBMicro.ADCChannel( "G", "GB_NEUTRAL_VSENSE" ),
                                                                       this.MainBMicro.ADCChannel( "G", "GB_BACKFLUSH_VSENSE" ) );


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
                                                                       this.MainAMicro.IOPin( "GPIOD", "T_P_PWR_EN" ),
                                                                       this.MainBMicro.IOPin( "GPIOD", "T_P_PWR_EN" ),
                                                                       this.MainAMicro.ADCChannel( "T_P", "T_P_MON_OUT_L" ),
                                                                       this.MainBMicro.ADCChannel( "T_P", "T_P_MON_OUT_L" ),
                                                                       this.MainAMicro.ADCChannel( "T_P", "T_P_MON_OUT_H" ),
                                                                       this.MainBMicro.ADCChannel( "T_P", "T_P_MON_OUT_H" ),
                                                                       this.MainAMicro.PulseInChannel( "TIM3", "T_P_MON_FREQ" ),
                                                                       this.MainBMicro.PulseInChannel( "TIM3", "T_P_MON_FREQ" ),
                                                                       MonitorType.PCUv2AD7327 );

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
                                                                        this.MainAMicro.IOPin( "GPIOD", "T_S_PWR_EN" ),
                                                                        this.MainBMicro.IOPin( "GPIOD", "T_S_PWR_EN" ),
                                                                        this.MainAMicro.ADCChannel( "T_S", "T_S_MON_OUT_L" ),
                                                                        this.MainBMicro.ADCChannel( "T_S", "T_S_MON_OUT_L" ),
                                                                        this.MainAMicro.ADCChannel( "T_S", "T_S_MON_OUT_H" ),
                                                                        this.MainBMicro.ADCChannel( "T_S", "T_S_MON_OUT_H" ),
                                                                        this.MainAMicro.PulseInChannel( "TIM3", "T_S_MON_FREQ" ),
                                                                        this.MainBMicro.PulseInChannel( "TIM3", "T_S_MON_FREQ" ),
                                                                        MonitorType.PCUv2AD7327 );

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

                var primaryEnableAlternate = new DualGPIOSinkViewModel( "Primary Enable Alternate",
                                                                        this.SinkMultiplexer,
                                                                        this.MainAMicro.IOPin( "GPIOE", "T_P_ALT_EN" ),
                                                                        this.MainBMicro.IOPin( "GPIOE", "T_P_ALT_EN" ) );

                var secondaryEnableAlternate = new DualGPIOSinkViewModel( "Secondary Enable Alternate",
                                                                          this.SinkMultiplexer,
                                                                          this.MainAMicro.IOPin( "GPIOE", "T_S_ALT_EN" ),
                                                                          this.MainBMicro.IOPin( "GPIOE", "T_S_ALT_EN" ) );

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
                                                                     primaryEnableAlternate,
                                                                     secondaryEnableAlternate );

                this.KeySwitchInterface = new KeySwitchInterfaceViewModel( this.MainAMicro.IOPin( "PWR", "KEY_SW_ON" ),
                                                                           this.MainBMicro.IOPin( "PWR", "KEY_SW_ON" ) );

                this.RelayAndSwitchInterface = new RelayAndSwitchViewModel( this.SinkMultiplexer,
                                                                            this.MainAMicro.IOPin( "G", "RELAY1_ON" ),
                                                                            this.MainBMicro.IOPin( "G", "RELAY1_ON" ),
                                                                            this.MainAMicro.IOPin( "G", "RELAY2_ON" ),
                                                                            this.MainBMicro.IOPin( "G", "RELAY2_ON" ),
                                                                            this.MainAMicro.IOPin( "GPIOE", "T_P_IDLE_SW" ),
                                                                            this.MainBMicro.IOPin( "GPIOE", "T_P_IDLE_SW" ),
                                                                            this.MainAMicro.IOPin( "GPIOE", "T_S_IDLE_SW" ),
                                                                            this.MainBMicro.IOPin( "GPIOE", "T_S_IDLE_SW" ) );

                this.LocalPowerOverride = new SharedGPIOInputViewModel( "Local Power Override",
                                                                        this.MainAMicro.IOPin( "PWR", "LC_PWR_OVRD" ),
                                                                        this.MainBMicro.IOPin( "PWR", "LC_PWR_OVRD" ) );

                this.InterlocksOverride = new SharedGPIOInputViewModel( "Interlocks Override",
                                                                        this.MainAMicro.IOPin( "GPIOA", "OVERRIDE" ),
                                                                        this.MainBMicro.IOPin( "GPIOA", "OVERRIDE" ) );

                this.PowerSupply = new PowerSupplyViewModel( this.SinkMultiplexer,
                                                             this.MainAMicro.IOPin( "GPIOC", "PWR_EN" ),
                                                             this.MainBMicro.IOPin( "GPIOC", "PWR_EN" ),
                                                             this.MainAMicro.IOPin( "GPIOD", "SYS_PWR_ON" ),
                                                             this.MainBMicro.IOPin( "GPIOD", "SYS_PWR_ON" ) );

                this.EmergencyDisengageInterface = new EmergencyDisengageInterfaceViewModel( this.MainAMicro.IOPin( "T", "ROLLOVER" ),
                                                                                             this.MainAMicro.IOPin( "T", "ENG_DISENGAGE" ),
                                                                                             this.MainBMicro.IOPin( "T", "ROLLOVER" ),
                                                                                             this.MainBMicro.IOPin( "T", "ENG_DISENGAGE" ) );

                List<LoomWire> pcuv2SpecificLoomWires = new List<LoomWire>()
                {
                    new LevelSourceWire( WireIdentifier.AuxRelay1, this.RelayAndSwitchInterface.AuxiliaryRelay1,
                                         () => this.RelayAndSwitchInterface.AuxiliaryRelay1.IsClosed ),

                    new LevelSourceWire( WireIdentifier.AuxRelay2, this.RelayAndSwitchInterface.AuxiliaryRelay2,
                                         () => this.RelayAndSwitchInterface.AuxiliaryRelay2.IsClosed )
                };

                this.ConnectEngineGearboxLoom( location, pcuv2SpecificLoomWires );

                // Engine Interface

                this.BatteryInterruptA = new SharedGPIOInputViewModel( "Battery Interrupt A",
                                                                       this.MainAMicro.IOPin( "GPIOD", "PWR_INT_A" ),
                                                                       this.MainBMicro.IOPin( "GPIOD", "PWR_INT_A" ) );


                this.BatteryInterruptB = new SharedGPIOInputViewModel( "Battery Interrupt B",
                                                                       this.MainAMicro.IOPin( "GPIOD", "PWR_INT_B" ),
                                                                       this.MainBMicro.IOPin( "GPIOD", "PWR_INT_B" ) );

                var batteryOveride = new DualGPIOSinkViewModel( "Battery Override",
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "PWR", "PWR_SW_OVRD" ),
                                                                       this.MainBMicro.IOPin( "PWR", "PWR_SW_OVRD" ) );

                var batteryOverideSelect = new DualGPIOSinkViewModel( "Battery Override Select",
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "PWR", "PWR_SW_TO_B" ),
                                                                       this.MainBMicro.IOPin( "PWR", "PWR_SW_TO_B" ) );

                var batterySelected = new SharedGPIOInputViewModel( "Battery Selected",
                                                                       this.MainAMicro.IOPin( "PWR", "PWR_SW_MON" ),
                                                                       this.MainBMicro.IOPin( "PWR", "PWR_SW_MON" ) );

                this.BatteryInput = new BatteryInputViewModel( "Battery Input", this.SinkMultiplexer,
                                                                                this.MainAMicroAndInterfaces.VoltageInputs,
                                                                                this.MainBMicroAndInterfaces.VoltageInputs,
                                                                                this.BatteryInterruptA,
                                                                                this.BatteryInterruptB,
                                                                                batteryOveride,
                                                                                batteryOverideSelect,
                                                                                batterySelected );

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
        public SharedGPIOInputViewModel LocalPowerOverride { get; private set; }

        public BatteryInputViewModel BatteryInput { get; private set; }

        public SharedGPIOInputViewModel BatteryInterruptA { get; private set; }

        public SharedGPIOInputViewModel BatteryInterruptB { get; private set; }

        public RelayAndSwitchViewModel RelayAndSwitchInterface { get; protected set; }
    }
}
