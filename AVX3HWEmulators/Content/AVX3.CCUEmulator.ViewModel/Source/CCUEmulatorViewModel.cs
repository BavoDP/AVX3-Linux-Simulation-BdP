using System;
using System.ComponentModel;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.Types.HJTypes;
using HamJet.IPC.NamedPipes;
using System.Collections.Generic;


namespace AVX3.CCUEmulator.ViewModel
{
    public class CCUEmulatorViewModel : HWEmulatorViewModel
    {
        private PipeClient _jetLoomClient;
        private PipeClient _engineGearboxLoomClient;

        public CCUEmulatorViewModel( UInt32 unitInstance, JetLocationSwitchValue jetLocation, uint jetShaftFeatureCount,
                                     UInt16? filtAInitial, UInt16? powerAInitial, UInt16? filtBInitial, UInt16? powerBInitial, UInt16? filtCInitial, UInt16? powerCInitial,
                                     UInt16? filtDInitial, UInt16? powerDInitial, UInt16? pt100AInitial, UInt16? pt100BInitial )
        {
            string mainHALFilePath = base.GetHALFilePath( "CCUmain" );
            try
            {
                // CCUmain micro A
                this.MainAMicro = new MicroViewModel( mainHALFilePath, unitInstance, 0 );

                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOF", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOF", "LED_RED" ) );

                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON 24V", this.MainAMicro.ADCChannel( "ADC1", "MON_24V" ), 67.925, 3.3, 47000, 2400 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON 5V", this.MainAMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR BATTERY A", this.MainAMicro.ADCChannel( "PWR", "PWR_BATTERY_A_VBUS" ),
                                                                                        36, System.Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR BATTERY B", this.MainAMicro.ADCChannel( "PWR", "PWR_BATTERY_B_VBUS" ),
                                                                                        36, System.Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );

                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "T_P REF", this.MainAMicro.ADCChannel( "T_P", "T_P_MON_REF" ), 5.0, 20, 0, 1000 ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "T_S REF", this.MainAMicro.ADCChannel( "T_S", "T_S_MON_REF" ), 5.0, 20, 0, 1000 ) );

                // CCUmain micro B
                this.MainBMicro = new MicroViewModel( mainHALFilePath, unitInstance, 1 );
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOF", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOF", "LED_RED" ) );

                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON 24V", this.MainBMicro.ADCChannel( "ADC1", "MON_24V" ), 67.925, 3.3, 47000, 2400 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON 5V", this.MainBMicro.ADCChannel( "ADC1", "MON_5V" ), 6.6, 3.3, 1000, 1000 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR BATTERY A", this.MainBMicro.ADCChannel( "PWR", "PWR_BATTERY_A_VBUS" ),
                                                                                        36, System.Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "PWR BATTERY B", this.MainBMicro.ADCChannel( "PWR", "PWR_BATTERY_B_VBUS" ),
                                                                                        36, System.Convert.ToDouble( ADC.FSD ) / 1000.0, 0, 1 ) );

                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "T_P REF", this.MainBMicro.ADCChannel( "T_P", "T_P_MON_REF" ), 5.0, 20, 0, 1000 ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "T_S REF", this.MainBMicro.ADCChannel( "T_S", "T_S_MON_REF" ), 5.0, 20, 0, 1000 ) );

                // Link between PCUmain A and PCUmain B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART2" ), this.MainBMicro.USART( "USART2" ) );

                // MUX
                this.SinkMultiplexer = new SinkMultiplexerViewModel( this.MainAMicro.IOPin( "GPIOE", "MUX_REQ" ),
                                                                     this.MainAMicro.IOPin( "GPIOE", "MUX_MON" ),
                                                                     this.MainAMicro.IOPin( "GPIOG", "MUX_IS_REQD" ),
                                                                     this.MainBMicro.IOPin( "GPIOE", "MUX_REQ" ),
                                                                     this.MainBMicro.IOPin( "GPIOE", "MUX_MON" ),
                                                                     this.MainBMicro.IOPin( "GPIOG", "MUX_IS_REQD" ),
                                                                     false );

                // Power Supply
                this.PowerSupply = new PowerSupplyViewModel( this.SinkMultiplexer,
                                                             this.MainAMicro.IOPin( "GPIOD", "PWR_EN" ),
                                                             this.MainBMicro.IOPin( "GPIOD", "PWR_EN" ),
                                                             null, null );

                // Jet Location Lamp
                this.BlueOuterLocationLED = new DualLEDSinkViewModel( LEDColour.Blue,
                                                                      this.SinkMultiplexer,
                                                                      this.MainAMicro.IOPin( "EG", "OUTLED_BLUE" ),
                                                                      this.MainBMicro.IOPin( "EG", "OUTLED_BLUE" ) );
                this.WhiteOuterLocationLED = new DualLEDSinkViewModel( LEDColour.White,
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "EG", "OUTLED_WHITE" ),
                                                                       this.MainBMicro.IOPin( "EG", "OUTLED_WHITE" ) );
                this.BlueInnerLocationLED = new DualLEDSinkViewModel( LEDColour.Blue,
                                                                      this.SinkMultiplexer,
                                                                      this.MainAMicro.IOPin( "EG", "INLED_BLUE" ),
                                                                      this.MainBMicro.IOPin( "EG", "INLED_BLUE" ) );
                this.WhiteInnerLocationLED = new DualLEDSinkViewModel( LEDColour.White,
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "EG", "INLED_WHITE" ),
                                                                       this.MainBMicro.IOPin( "EG", "INLED_WHITE" ) );

                this.JetLocationSwitch = new JetLocationSwitchViewModel( this.MainAMicro.IOPin( "GPIOD", "JET_POS1" ),
                                                                         this.MainAMicro.IOPin( "GPIOD", "JET_POS2" ),
                                                                         this.MainAMicro.IOPin( "GPIOD", "JET_POS4" ),
                                                                         this.MainBMicro.IOPin( "GPIOD", "JET_POS1" ),
                                                                         this.MainBMicro.IOPin( "GPIOD", "JET_POS2" ),
                                                                         this.MainBMicro.IOPin( "GPIOD", "JET_POS4" ),
                                                                         jetLocation );

                this.KeySwitchInterface = new KeySwitchInterfaceViewModel( this.MainAMicro.IOPin( "GPIOE", "KEY_SW_ON" ),
                                                                           this.MainBMicro.IOPin( "GPIOE", "KEY_SW_ON" ) );
                // CCU has no Rollover I/P - only Engine Disengage...
                this.EmergencyDisengageInterface = new EmergencyDisengageInterfaceViewModel( null,
                                                                                             this.MainAMicro.IOPin( "GPIOI", "ENG_DISEN" ),
                                                                                             null,
                                                                                             this.MainBMicro.IOPin( "GPIOI", "ENG_DISEN" ) );

                // Engine Interface
                var throttleSelectControl = new DualGPIOSinkViewModel( "Throttle Select Control",
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "EG", "TH_SELECT" ),
                                                                       this.MainBMicro.IOPin( "EG", "TH_SELECT" ) );

                var primaryThrottle = new ThrottleInterfaceViewModel( "Primary Throttle",
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.DACChannel( "T_P", "T_P_DAC1" ),
                                                                       this.MainBMicro.DACChannel( "T_P", "T_P_DAC1" ),
                                                                       this.MainAMicro.DACChannel( "T_P", "T_P_DAC2" ),
                                                                       this.MainBMicro.DACChannel( "T_P", "T_P_DAC2" ),
                                                                       // We don't have AACChannels in the CCU - the AAC Mode is hardware-controlled
                                                                       null,
                                                                       null,
                                                                       this.MainAMicro.PWMChannel( "TIM2", "T_P_DAC_SW" ),
                                                                       this.MainBMicro.PWMChannel( "TIM2", "T_P_DAC_SW" ),
                                                                       // No Open-Drain Throttle Outputs in the CCU
                                                                       null,
                                                                       null,
                                                                       this.MainAMicro.IOPin( "GPIOE", "T_P_OUT_EN" ),
                                                                       this.MainBMicro.IOPin( "GPIOE", "T_P_OUT_EN" ),
                                                                       this.MainAMicro.IOPin( "EG", "TH_IDLE_SW" ),
                                                                       this.MainBMicro.IOPin( "EG", "TH_IDLE_SW" ),
                                                                       this.MainAMicro.IOPin( "GPIOG", "T_P_PWR_EN" ),
                                                                       this.MainBMicro.IOPin( "GPIOG", "T_P_PWR_EN" ),
                                                                       this.MainAMicro.ADCChannel( "T_P", "T_P_MON_OUT_L" ),
                                                                       this.MainBMicro.ADCChannel( "T_P", "T_P_MON_OUT_L" ),
                                                                       this.MainAMicro.ADCChannel( "T_P", "T_P_MON_OUT_H" ),
                                                                       this.MainBMicro.ADCChannel( "T_P", "T_P_MON_OUT_H" ),
                                                                       this.MainAMicro.PulseInChannel( "TIM1", "T_P_MON_FREQ" ),
                                                                       this.MainBMicro.PulseInChannel( "TIM1", "T_P_MON_FREQ" ),
                                                                       MonitorType.PCUv2AD7327 );

                var secondaryThrottle = new ThrottleInterfaceViewModel( "Secondary Throttle",
                                                                        this.SinkMultiplexer,
                                                                        this.MainAMicro.DACChannel( "T_S", "T_S_DAC1" ),
                                                                        this.MainBMicro.DACChannel( "T_S", "T_S_DAC1" ),
                                                                        this.MainAMicro.DACChannel( "T_S", "T_S_DAC2" ),
                                                                        this.MainBMicro.DACChannel( "T_S", "T_S_DAC2" ),
                                                                        // We don't have AACChannels in the CCU - the AAC Mode is hardware-controlled
                                                                        null,
                                                                        null,
                                                                        this.MainAMicro.PWMChannel( "TIM12", "T_S_DAC_SW" ),
                                                                        this.MainBMicro.PWMChannel( "TIM12", "T_S_DAC_SW" ),
                                                                        // No Open-Drain Throttle Outputs in the CCU
                                                                        null,
                                                                        null,
                                                                        this.MainAMicro.IOPin( "GPIOH", "T_S_OUT_EN" ),
                                                                        this.MainBMicro.IOPin( "GPIOH", "T_S_OUT_EN" ),
                                                                        // NO Idle Switch on Secondary Throttle for CCU - only on Primary
                                                                        null,
                                                                        null,
                                                                        this.MainAMicro.IOPin( "GPIOD", "T_S_PWR_EN" ),
                                                                        this.MainBMicro.IOPin( "GPIOD", "T_S_PWR_EN" ),
                                                                        this.MainAMicro.ADCChannel( "T_S", "T_S_MON_OUT_L" ),
                                                                        this.MainBMicro.ADCChannel( "T_S", "T_S_MON_OUT_L" ),
                                                                        this.MainAMicro.ADCChannel( "T_P", "T_S_MON_OUT_H" ),
                                                                        this.MainBMicro.ADCChannel( "T_P", "T_S_MON_OUT_H" ),
                                                                        this.MainAMicro.PulseInChannel( "TIM4", "T_S_MON_FREQ" ),
                                                                        this.MainBMicro.PulseInChannel( "TIM4", "T_S_MON_FREQ" ),
                                                                        MonitorType.PCUv2AD7327 );

                var incThrottle = new DualGPIOSinkViewModel( "Throttle INC",
                                                              this.SinkMultiplexer,
                                                              this.MainAMicro.IOPin( "EG", "TH_INC_SW" ),
                                                              this.MainBMicro.IOPin( "EG", "TH_INC_SW" ) );

                var decThrottle = new DualGPIOSinkViewModel( "Throttle DEC",
                                                             this.SinkMultiplexer,
                                                             this.MainAMicro.IOPin( "EG", "TH_DEC_SW" ),
                                                             this.MainBMicro.IOPin( "EG", "TH_DEC_SW" ) );

                var engineStartInterlock = new DualGPIOSinkViewModel( "Start Interlock",
                                                                      this.SinkMultiplexer,
                                                                      this.MainAMicro.IOPin( "EG", "ENG_START_EN" ),
                                                                      this.MainBMicro.IOPin( "EG", "ENG_START_EN" ) );

                var engineInLocal = new SharedGPIOInputViewModel( "In Local",
                                                                  this.MainAMicro.IOPin( "GPIOI", "ENG_LOCAL" ),
                                                                  this.MainBMicro.IOPin( "GPIOI", "ENG_LOCAL" ) );

                var engineRunning = new SharedGPIOInputViewModel( "Engine running",
                                                                  this.MainAMicro.IOPin( "GPIOE", "ENG_RUN" ),
                                                                  this.MainBMicro.IOPin( "GPIOE", "ENG_RUN" ) );

                var engine = new ShaftViewModel( "Engine RPM",
                                                  this.MainAMicro.CaptureChannel( "TIM8", "ENG_RUN" ),
                                                  this.MainBMicro.CaptureChannel( "TIM8", "ENG_RUN" ) );

                var engineShiftInhibitOrDisengage = new SharedGPIOInputViewModel( "Gearbox Shift Inhibit/Disengage",
                                                                                  this.MainAMicro.IOPin( "GPIOF", "SHIFT_INHIBIT" ),
                                                                                  this.MainBMicro.IOPin( "GPIOF", "SHIFT_INHIBIT" ) );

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
                                                                          this.MainAMicro.IOPin( "GPIOD", "T_S_ALT_EN" ),
                                                                          this.MainBMicro.IOPin( "GPIOD", "T_S_ALT_EN" ) );

                this.BiasModePotentiometers = new DualBiasPotentiometerViewModel( "Bias Potentiometers",
                                                                                  this.SinkMultiplexer,
                                                                                  this.MainAMicro.PotentiometerChannel( "T_P", "T_P_BIAS_MODE" ),
                                                                                  this.MainAMicro.PotentiometerChannel( "T_S", "T_S_BIAS_MODE" ),
                                                                                  this.MainBMicro.PotentiometerChannel( "T_P", "T_P_BIAS_MODE" ),
                                                                                  this.MainBMicro.PotentiometerChannel( "T_S", "T_S_BIAS_MODE" ) );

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

                // Gearbox Interface - same as PCU v2 but no 3-signal Feedback support...
                this.GearboxActuator = new V2GearboxActuatorViewModel( this.SinkMultiplexer,
                                                                       this.MainAMicro.IOPin( "EG", "GB_NEUT" ),
                                                                       this.MainAMicro.IOPin( "EG", "GB_DRV" ),
                                                                       this.MainAMicro.IOPin( "EG", "GB_BACK" ),
                                                                       this.MainBMicro.IOPin( "EG", "GB_NEUT" ),
                                                                       this.MainBMicro.IOPin( "EG", "GB_DRV" ),
                                                                       this.MainBMicro.IOPin( "EG", "GB_BACK" ) );

                this.GearboxInterface = new GearboxInterfaceViewModel( this.MainAMicro.IOPin( "GPIOF", "GB_FB1" ),
                                                                       null,
                                                                       this.MainAMicro.IOPin( "GPIOI", "GB_FB2" ),
                                                                       this.MainAMicro.IOPin( "GPIOF", "SHIFT_INHIBIT" ),
                                                                       null,
                                                                       this.MainAMicro.ADCChannel( "EG", "EG_DRIVE_VSENSE" ),
                                                                       this.MainAMicro.ADCChannel( "EG", "EG_NEUTRAL_VSENSE" ),
                                                                       this.MainAMicro.ADCChannel( "EG", "EG_BACKFLUSH_VSENSE" ),
                                                                       this.MainBMicro.IOPin( "GPIOF", "GB_FB1" ),
                                                                       null,
                                                                       this.MainBMicro.IOPin( "GPIOI", "GB_FB2" ),
                                                                       this.MainBMicro.IOPin( "GPIOF", "SHIFT_INHIBIT" ),
                                                                       null,
                                                                       this.MainBMicro.ADCChannel( "EG", "EG_DRIVE_VSENSE" ),
                                                                       this.MainBMicro.ADCChannel( "EG", "EG_NEUTRAL_VSENSE" ),
                                                                       this.MainBMicro.ADCChannel( "EG", "EG_BACKFLUSH_VSENSE" ),
                                                                       "F/B 1", "N/A", "F/B 2" );

                this.GearboxInterface.DriveFeedback.Set( false );
                this.GearboxInterface.BackflushFeedback.Set( false );

                // Steering Nozzle Axis - ALWAYS Fitted for CCU
                this.SteeringNozzleAxis = new HydraulicAxisViewModel( "Steering Nozzle", true,
                                                                       this.SinkMultiplexer,
                                                                       this.MainAMicro.ConstantCurrentChannel( "SOL", "STR_STBD" ),
                                                                       this.MainBMicro.ConstantCurrentChannel( "SOL", "STR_STBD" ),
                                                                       this.MainAMicro.ConstantCurrentChannel( "SOL", "STR_PORT" ),
                                                                       this.MainBMicro.ConstantCurrentChannel( "SOL", "STR_PORT" ),
                                                                       this.MainAMicro.ADCChannel( "ADC3", "STR" ),
                                                                       this.MainBMicro.ADCChannel( "ADC3", "STR" ),
                                                                       this.MainAMicro.ADCChannel( "ADC3", "MON_POS_PWR" ),
                                                                       this.MainBMicro.ADCChannel( "ADC3", "MON_POS_PWR" ),
                                                                       // These are correct at the time of writing - if we ever need to support
                                                                       // multiple board revisions we should add `AVX3MemoryStructures` to the
                                                                       // Platform and read these directly from the 'CCUmainEnvironmentHardwareTable.xml'
                                                                       12000, 12000 );

                // Reverse Duct Axis - ALWAYS Fitted for CCU
                this.ReverseDuctAxis = new HydraulicAxisViewModel( "Reverse Duct", true,
                                                                    this.SinkMultiplexer,
                                                                    this.MainAMicro.ConstantCurrentChannel( "SOL", "REV_UP" ),
                                                                    this.MainBMicro.ConstantCurrentChannel( "SOL", "REV_UP" ),
                                                                    this.MainAMicro.ConstantCurrentChannel( "SOL", "REV_DN" ),
                                                                    this.MainBMicro.ConstantCurrentChannel( "SOL", "REV_DN" ),
                                                                    this.MainAMicro.ADCChannel( "ADC3", "REV" ),
                                                                    this.MainBMicro.ADCChannel( "ADC3", "REV" ),
                                                                    this.MainAMicro.ADCChannel( "ADC3", "MON_POS_PWR" ),
                                                                    this.MainBMicro.ADCChannel( "ADC3", "MON_POS_PWR" ),
                                                                    // These are correct at the time of writing - if we ever need to support
                                                                    // multiple board revisions we should add `AVX3MemoryStructures` to the
                                                                    // Platform and read these directly from the 'CCUmainEnvironmentHardwareTable.xml'
                                                                    12000, 12000 );

                this.Shaft = new ShaftViewModel( "Jet Shaft RPM", this.MainAMicro.CaptureChannel( "TIM8", "SNS_RPM" ),
                                                                  this.MainBMicro.CaptureChannel( "TIM8", "SNS_RPM" ),
                                                                  jetShaftFeatureCount );

                this.JetSensors = new JetSensorsViewModel( "Jet Sensors",
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_FILT_A" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_FILT_A" ),
                                                            filtAInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_PWR_MON_A" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_PWR_MON_A" ),
                                                            powerAInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_FILT_B" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_FILT_B" ),
                                                            filtBInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_PWR_MON_B" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_PWR_MON_B" ),
                                                            powerBInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_FILT_C" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_FILT_C" ),
                                                            filtCInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_PWR_MON_C" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_PWR_MON_C" ),
                                                            powerCInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_FILT_D" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_FILT_D" ),
                                                            filtDInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_PWR_MON_D" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_PWR_MON_D" ),
                                                            powerDInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_PT100_A" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_PT100_A" ),
                                                            pt100AInitial,
                                                            this.MainAMicro.ADCChannel( "SNS", "SNS_PT100_B" ),
                                                            this.MainBMicro.ADCChannel( "SNS", "SNS_PT100_B" ),
                                                            pt100BInitial );

                // Translate to the Propulsion-Line Location value (as used by the PLE + Emulator)
                // If the jetLocation is 'None', this will return 'PropulsionLineLocation.Unknown' (7)
                int location = JetPositionSwitchToLocation( jetLocation );
                // Note that the AVX3 HWEmulators are Clients to the PLE HWEmulator's Server.

                if ( !OperatingSystem.IsWindows() )
                {
                    throw new PlatformNotSupportedException( "PipeTransmissionMode is only supported on Windows OS." );
                }

                _jetLoomClient = new PipeClient( $"HJ.Jet.{location}", readMode: System.IO.Pipes.PipeTransmissionMode.Message );

                var jetLoomWires = new List<LoomWire>();

                // Steering/Bearing/Shaft Speed - ALWAYS Fitted for CCU
                // PENDING: Hook up Bearing Sensors and remove from View
                jetLoomWires.AddRange( new List<LoomWire>
                {
                    new VoltageSinkWire( WireIdentifier.SteeringFeedbackA,
                                            ( value ) => this.SteeringNozzleAxis.Axis.SensorA.InputVoltage = value ),
                    new VoltageSinkWire( WireIdentifier.SteeringFeedbackB,
                                            ( value ) => this.SteeringNozzleAxis.Axis.SensorB.InputVoltage = value ),
                    new CurrentSourceWire( WireIdentifier.SteeringPortSolenoid, this.SteeringNozzleAxis.SolenoidMinus,
                                            () => this.SteeringNozzleAxis.SolenoidMinus.Current ),
                    new CurrentSourceWire( WireIdentifier.SteeringStbdSolenoid, this.SteeringNozzleAxis.SolenoidPlus,
                                            () => this.SteeringNozzleAxis.SolenoidPlus.Current ),
                    new PulseSinkWire( WireIdentifier.JetShaftRPM,
                                        (value) => this.Shaft.Frequency = value ),
                } );
                // Reverse/Hydraulic - ALWAYS Fitted for CCU
                // PENDING: Hook up Hydraulic Sensors and remove from View
                jetLoomWires.AddRange( new List<LoomWire>
                {
                    new VoltageSinkWire( WireIdentifier.ReverseFeedbackA,
                                            ( value ) => this.ReverseDuctAxis.Axis.SensorA.InputVoltage = value ),
                    new VoltageSinkWire( WireIdentifier.ReverseFeedbackB,
                                            ( value ) => this.ReverseDuctAxis.Axis.SensorB.InputVoltage = value ),
                    new CurrentSourceWire( WireIdentifier.ReverseDownSolenoid, this.ReverseDuctAxis.SolenoidMinus,
                                            () => this.ReverseDuctAxis.SolenoidMinus.Current ),
                    new CurrentSourceWire( WireIdentifier.ReverseUpSolenoid, this.ReverseDuctAxis.SolenoidPlus,
                                            () => this.ReverseDuctAxis.SolenoidPlus.Current )
                } );

                this.JetLoom = new LoomViewModel( _jetLoomClient, jetLoomWires );

                // Note that the AVX3 HWEmulators are Clients to the PLE HWEmulator's Server.
                // ALWAYS the same location number as the Jet...
                _engineGearboxLoomClient = new PipeClient( $"HJ.ENGB.{location}", readMode: System.IO.Pipes.PipeTransmissionMode.Message );
                this.EngineGearboxLoom = new LoomViewModel( _engineGearboxLoomClient,
                    new List<LoomWire>
                    {
                    new LevelSinkWire( WireIdentifier.EngineRunning,
                                       (value) => this.EngineInterface.EngineRunning.Set( value ) ),

                    new PulseSinkWire( WireIdentifier.EngineRPM,
                                       (value) => this.EngineInterface.Engine.Frequency = value ),

                    new LevelSinkWire( WireIdentifier.GearboxDriveFeedback,
                                       (value) => this.GearboxInterface.DriveFeedback.Set( value ) ),

                    new LevelSinkWire( WireIdentifier.GearboxNeutralFeedback,
                                       (value) => this.GearboxInterface.NeutralFeedback.Set( value ) ),

                    new LevelSinkWire( WireIdentifier.GearboxBackflushFeedback,
                                       (value) => this.GearboxInterface.BackflushFeedback.Set( value ) ),

                    new LevelSinkWire( WireIdentifier.ShiftInhibit1,
                                       (value) => this.GearboxInterface.ShiftInhibit1.Set( value ) ),

                    new VoltageSourceWire( WireIdentifier.VoltageThrottle, this.EngineInterface.PrimaryThrottle.Throttle,
                                           () => this.EngineInterface.PrimaryThrottle.Throttle.AnalogueVoltageOutput ),

                    new CurrentSourceWire( WireIdentifier.CurrentThrottle, this.EngineInterface.PrimaryThrottle.Throttle,
                                           () => this.EngineInterface.PrimaryThrottle.Throttle.AnalogueCurrentOutput ),

                    new LevelSourceWire( WireIdentifier.GearboxDriveSolenoid, this.GearboxActuator,
                                         () => this.GearboxActuator.DriveSolenoid ),

                    new LevelSourceWire( WireIdentifier.GearboxNeutralSolenoid, this.GearboxActuator,
                                         () => this.GearboxActuator.NeutralSolenoid ),

                    new LevelSourceWire( WireIdentifier.GearboxBackflushSolenoid, this.GearboxActuator,
                                         () => this.GearboxActuator.BackflushSolenoid ),

                    new LevelSourceWire( WireIdentifier.ThrottleInc, this.EngineInterface,
                                         () => this.EngineInterface.IncThrottle.IsActive ),

                    new LevelSourceWire( WireIdentifier.ThrottleDec, this.EngineInterface,
                                         () => this.EngineInterface.DecThrottle.IsActive ),
                    } );
            }
            catch ( Exception e )
            {
                base.Exception = new ExceptionViewModel();
                base.Exception.PopulateWith( e );
            }
        }


        private int JetPositionSwitchToLocation( JetLocationSwitchValue position )
        {
            switch ( position )
            {
                case JetLocationSwitchValue.StbdOuter:
                    return (int)PropulsionLineLocation.StarboardOuter;
                case JetLocationSwitchValue.StbdInner:
                    return (int)PropulsionLineLocation.StarboardInner;
                case JetLocationSwitchValue.Centre:
                case JetLocationSwitchValue.Single:
                    return (int)PropulsionLineLocation.Centre;
                case JetLocationSwitchValue.PortInner:
                    return (int)PropulsionLineLocation.PortInner;
                case JetLocationSwitchValue.PortOuter:
                    return (int)PropulsionLineLocation.PortOuter;
                case JetLocationSwitchValue.None:
                    return (int)PropulsionLineLocation.Unknown;
            }
            return (int)PropulsionLineLocation.Unknown;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MicroViewModel MainAMicro { get; private set; }
        public MicroViewModel MainBMicro { get; private set; }

        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }
        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public LEDViewModel MainAGreenStatusLED { get; protected set; }
        public LEDViewModel MainARedStatusLED { get; protected set; }
        public LEDViewModel MainBGreenStatusLED { get; protected set; }
        public LEDViewModel MainBRedStatusLED { get; protected set; }

        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }

        public SinkMultiplexerViewModel SinkMultiplexer { get; private set; }

        public PowerSupplyViewModel PowerSupply { get; protected set; }

        public DualLEDSinkViewModel BlueOuterLocationLED { get; private set; }
        public DualLEDSinkViewModel WhiteOuterLocationLED { get; private set; }
        public DualLEDSinkViewModel BlueInnerLocationLED { get; private set; }
        public DualLEDSinkViewModel WhiteInnerLocationLED { get; private set; }

        public JetLocationSwitchViewModel JetLocationSwitch { get; private set; }
        public KeySwitchInterfaceViewModel KeySwitchInterface { get; protected set; }
        public EmergencyDisengageInterfaceViewModel EmergencyDisengageInterface { get; protected set; }

        public EngineInterfaceViewModel EngineInterface { get; protected set; }

        public V2GearboxActuatorViewModel GearboxActuator { get; private set; }
        public GearboxInterfaceViewModel GearboxInterface { get; protected set; }

        public DualBiasPotentiometerViewModel BiasModePotentiometers { get; protected set; }

        public HydraulicAxisViewModel SteeringNozzleAxis { get; private set; }
        public HydraulicAxisViewModel ReverseDuctAxis { get; private set; }
        public JetSensorsViewModel JetSensors { get; private set; }
        public ShaftViewModel Shaft { get; private set; }

        public LoomViewModel JetLoom { get; private set; }

        public LoomViewModel EngineGearboxLoom { get; private set; }
    }
}
