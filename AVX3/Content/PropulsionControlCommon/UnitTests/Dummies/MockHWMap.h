/// Mock HardwareMap for the propulsion line common unit tests
/// This is based off the PCU V2
///

#pragma once
// Includes
#include <stdint.h>
#include "HJHAL/HAL.h"


// Defines & Macros


// Types
namespace HamJet {
namespace Drivers {
        /// Node specific HAL definitions.  Defines all of the pins, channels, ports,
        /// and other devices for this node.
        ///
namespace HWMap
        {
            /// The available GPIO Input Pins (with netname bindings)
            enum InputPin : uint32_t
            {
                InputOVERRIDE = 0x00000000,    // GPIOA.0
                InputMUX_MON = 0x00000001,    // GPIOA.1
                InputBUS_PWR_FLT = 0x80020000,    // GPIOC.0
                InputBNOTA = 0x0002000D,    // GPIOC.13
                InputMUX_IS_REQD = 0x00030007,    // GPIOD.7
                InputPWR_INT_A = 0x8003000B,    // GPIOD.11
                InputPWR_INT_B = 0x8003000C,    // GPIOD.12
                InputRELAY1_ISON = 0x80050004,    // GPIOGB.4
                InputRELAY2_ISON = 0x80050005,    // GPIOGB.5
                InputGB_BACK_FB = 0x00050008,    // GPIOGB.8
                InputGB_NEUT_FB = 0x00050009,    // GPIOGB.9
                InputGB_DRV_FB = 0x0005000A,    // GPIOGB.10
                InputSHIFT_INHIBIT2 = 0x0005000E,    // GPIOGB.14
                InputSHIFT_INHIBIT1 = 0x0005000F,    // GPIOGB.15
                InputENG_START_FB = 0x00060005,    // GPIOTH.5
                InputENG_LOCAL = 0x00060008,    // GPIOTH.8
                InputENG_RUN = 0x00060009,    // GPIOTH.9
                InputENG_DISENGAGE = 0x0006000A,    // GPIOTH.10
                InputROLLOVER = 0x0006000B,    // GPIOTH.11
                InputPWR_SW_MON = 0x00070003,    // GPIOPWR.3
                InputLC_CABLE_ON = 0x00070004,    // GPIOPWR.4
                InputKEY_SW_ON = 0x80070008,    // GPIOPWR.8
                InputLC_PWR_OVRD = 0x80070009,    // GPIOPWR.9
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Input pins
                InputNone = ChannelNone
            };


            static const uint32_t InputPinCount = 23;
            /// The available GPIO Output Pins (with netname bindings)
            enum OutputPin : uint32_t
            {
                OutputMEM_HOLD = 0x80000002,    // GPIOA.2
                OutputMEM_WP = 0x80000003,    // GPIOA.3
                OutputMEM_CS = 0x80000004,    // GPIOA.4
                OutputDBG_GPIO = 0x00010007,    // GPIOB.7
                OutputT_P_BIAS_SYNC = 0x8001000C,    // GPIOB.12
                OutputBUS_PWR_EN = 0x00020001,    // GPIOC.1
                OutputPWR_EN = 0x00020008,    // GPIOC.8
                OutputLED_GRN = 0x8002000E,    // GPIOC.14
                OutputLED_RED = 0x0002000F,    // GPIOC.15
                OutputT_P_PWR_EN = 0x80030000,    // GPIOD.0
                OutputT_S_PWR_EN = 0x80030001,    // GPIOD.1
                OutputT_S_BIAS_SYNC = 0x80030002,    // GPIOD.2
                OutputT_S_OUT_SYNC = 0x80030003,    // GPIOD.3
                OutputT_S_DAC_SYNC = 0x80030004,    // GPIOD.4
                OutputSYS_PWR_ON = 0x8003000E,    // GPIOD.14
                OutputMUX_REQ = 0x0003000F,    // GPIOD.15
                OutputT_S_OUT_EN = 0x00040000,    // GPIOE.0
                OutputT_S_BIAS_RST = 0x80040001,    // GPIOE.1
                OutputT_S_IDLE_SW = 0x80040002,    // GPIOE.2
                OutputT_S_ALT_EN = 0x00040003,    // GPIOE.3
                OutputT_S_ADC_CS = 0x80040004,    // GPIOE.4
                OutputT_P_BIAS_RST = 0x80040007,    // GPIOE.7
                OutputT_P_ALT_EN = 0x00040008,    // GPIOE.8
                OutputT_P_IDLE_SW = 0x8004000A,    // GPIOE.10
                OutputT_P_OUT_EN = 0x0004000B,    // GPIOE.11
                OutputT_P_ADC_CS = 0x8004000C,    // GPIOE.12
                OutputT_P_DAC_SYNC = 0x8004000D,    // GPIOE.13
                OutputT_P_OUT_SYNC = 0x8004000F,    // GPIOE.15
                OutputGB_NEUT = 0x00050000,    // GPIOGB.0
                OutputGB_DRV = 0x80050001,    // GPIOGB.1
                OutputGB_BACK = 0x80050002,    // GPIOGB.2
                OutputRELAY1_ON = 0x80050006,    // GPIOGB.6
                OutputRELAY2_ON = 0x80050007,    // GPIOGB.7
                OutputTH_SELECT = 0x80060000,    // GPIOTH.0
                OutputT_DEC_SW = 0x80060001,    // GPIOTH.1
                OutputT_INC_SW = 0x80060002,    // GPIOTH.2
                OutputENG_START_EN = 0x80060004,    // GPIOTH.4
                OutputPWR_SHDN_GB = 0x80070000,    // GPIOPWR.0
                OutputPWR_SHDN_LC = 0x80070001,    // GPIOPWR.1
                OutputPWR_SW_TO_B = 0x00070006,    // GPIOPWR.6
                OutputPWR_SW_OVRD = 0x00070007,    // GPIOPWR.7
                OutputPWR_SHDN_B = 0x8007000A,    // GPIOPWR.10
                OutputPWR_SHDN_A = 0x8007000B,    // GPIOPWR.11
                OutputPWR_SHDN_VSL = 0x8007000D,    // GPIOPWR.13
                OutputPWR_SHDN_JET_A = 0x8007000E,    // GPIOPWR.14
                OutputPWR_SHDN_JET_B = 0x8007000F,    // GPIOPWR.15
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Output pins
                OutputNone = ChannelNone
            };


            static const uint32_t OutputPinCount = 46;
            /// The available AAC Channels (with netname bindings)
            enum AACChannel : uint32_t
            {
                AACT_P_xOUT_DRIVE = 0x00000000,     // T_P_OUT.0
                AACT_S_xOUT_DRIVE = 0x00010000,     // T_S_OUT.0
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// AAC channels
                AACNone = ChannelNone
            };


            static const uint32_t AACChannelCount = 2;
            /// The available ADC Channels (with netname bindings)
            enum ADCChannel : uint32_t
            {
                ADCMON_3V3_T_C = 0x0000000F,     // ADC1.15
                ADCMON_5V = 0x0000000C,     // ADC1.12
                ADC1_VTS = 0x00000010,     // ADC1.16
                ADC1_VREFINT = 0x00000011,     // ADC1.17
                ADCGB_DRIVE_VBUS = 0x00010000,     // GBMonitorDrive.0
                ADCGB_DRIVE_VSENSE = 0x00010001,     // GBMonitorDrive.1
                ADCGB_DRIVE_VBUS_3V8_GI = 0x00010002,     // GBMonitorDrive.2
                ADCGB_DRIVE_TEMP = 0x00010004,     // GBMonitorDrive.4
                ADCGB_NEUTRAL_VBUS = 0x00020000,     // GBMonitorNeutral.0
                ADCGB_NEUTRAL_VSENSE = 0x00020001,     // GBMonitorNeutral.1
                ADCGB_NEUTRAL_VBUS_3V8_GI = 0x00020002,     // GBMonitorNeutral.2
                ADCGB_NEUTRAL_TEMP = 0x00020004,     // GBMonitorNeutral.4
                ADCGB_BACKFLUSH_VBUS = 0x00030000,     // GBMonitorBackflush.0
                ADCGB_BACKFLUSH_VSENSE = 0x00030001,     // GBMonitorBackflush.1
                ADCGB_BACKFLUSH_VBUS_3V8_GI = 0x00030002,     // GBMonitorBackflush.2
                ADCGB_BACKFLUSH_TEMP = 0x00030004,     // GBMonitorBackflush.4
                ADCGB_POWER_VBUS_24V_G_INT = 0x00040000,     // GBMonitorPower.0
                ADCGB_POWER_VSENSE_24V_G_INT = 0x00040001,     // GBMonitorPower.1
                ADCGB_POWER_VBUS_24V_G_E = 0x00040002,     // GBMonitorPower.2
                ADCGB_POWER_TEMP = 0x00040004,     // GBMonitorPower.4
                ADCMON_5V_G = 0x00050000,     // GBMonitorControl.0
                ADCMON_3V3_G = 0x00050002,     // GBMonitorControl.2
                ADCJET_BUS_A_VBUS_48V_J2 = 0x00060000,     // JetBusAMonitor.0
                ADCJET_BUS_A_VSENSE_48V_J3 = 0x00060001,     // JetBusAMonitor.1
                ADCJET_BUS_A_VBUS_24V_S = 0x00060002,     // JetBusAMonitor.2
                ADCJET_BUS_A_VSENSE_5V_J = 0x00060003,     // JetBusAMonitor.3
                ADCJET_BUS_A_TEMP = 0x00060004,     // JetBusAMonitor.4
                ADCJET_BUS_B_VBUS_48V_J2 = 0x00070000,     // JetBusBMonitor.0
                ADCJET_BUS_B_VSENSE_48V_J3 = 0x00070001,     // JetBusBMonitor.1
                ADCJET_BUS_B_VBUS_24V_S = 0x00070002,     // JetBusBMonitor.2
                ADCJET_BUS_B_VSENSE_5V_J = 0x00070003,     // JetBusBMonitor.3
                ADCJET_BUS_B_TEMP = 0x00070004,     // JetBusBMonitor.4
                ADCVESSEL_BUS_VBUS_48V_V2 = 0x00080000,     // VesselBusMonitor.0
                ADCVESSEL_BUS_VSENSE_48V_V3 = 0x00080001,     // VesselBusMonitor.1
                ADCVESSEL_BUS_VBUS_24V_S = 0x00080002,     // VesselBusMonitor.2
                ADCVESSEL_BUS_TEMP = 0x00080004,     // VesselBusMonitor.4
                ADCPWR_IN_A_VBUS_24V_S2 = 0x00090000,     // PwrInAMonitor.0
                ADCPWR_IN_A_VSENSE_24V_S3 = 0x00090001,     // PwrInAMonitor.1
                ADCPWR_IN_A_VBUS_24V_S4 = 0x00090002,     // PwrInAMonitor.2
                ADCPWR_IN_A_VSENSE_3V8_PWR = 0x00090003,     // PwrInAMonitor.3
                ADCPWR_IN_A_TEMP = 0x00090004,     // PwrInAMonitor.4
                ADCPWR_IN_B_VBUS_24V_S2 = 0x000A0000,     // PwrInBMonitor.0
                ADCPWR_IN_B_VSENSE_24V_S3 = 0x000A0001,     // PwrInBMonitor.1
                ADCPWR_IN_B_VBUS_24V_S4 = 0x000A0002,     // PwrInBMonitor.2
                ADCPWR_IN_B_VSENSE_3V8_PWR = 0x000A0003,     // PwrInBMonitor.3
                ADCPWR_IN_B_TEMP = 0x000A0004,     // PwrInBMonitor.4
                ADCMON_3V3_M = 0x000B0000,     // MicroPowerMonitor.0
                ADCMON_5V_M = 0x000B0001,     // MicroPowerMonitor.1
                ADCMON_5V_I_B = 0x000B0002,     // MicroPowerMonitor.2
                ADCMON_5V_I_A = 0x000B0003,     // MicroPowerMonitor.3
                ADCT_P_MON_REF = 0x000C0000,     // T_P_ADC.0
                ADCT_P_MON_OUT_L = 0x000C0001,     // T_P_ADC.1
                ADCT_P_MON_3V4 = 0x000C0002,     // T_P_ADC.2
                ADCT_P_MON_BREF = 0x000C0003,     // T_P_ADC.3
                ADCT_P_MON_14V7 = 0x000C0004,     // T_P_ADC.4
                ADCT_P_MON_4V5 = 0x000C0005,     // T_P_ADC.5
                ADCT_P_MON_BIAS = 0x000C0006,     // T_P_ADC.6
                ADCT_P_MON_OUT_H = 0x000C0007,     // T_P_ADC.7
                ADCT_S_MON_REF = 0x000D0000,     // T_S_ADC.0
                ADCT_S_MON_OUT_L = 0x000D0001,     // T_S_ADC.1
                ADCT_S_MON_3V4 = 0x000D0002,     // T_S_ADC.2
                ADCT_S_MON_BREF = 0x000D0003,     // T_S_ADC.3
                ADCT_S_MON_14V7 = 0x000D0004,     // T_S_ADC.4
                ADCT_S_MON_4V5 = 0x000D0005,     // T_S_ADC.5
                ADCT_S_MON_BIAS = 0x000D0006,     // T_S_ADC.6
                ADCT_S_MON_OUT_H = 0x000D0007,     // T_S_ADC.7
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// ADC channels
                ADCNone = ChannelNone
            };


            static const uint32_t ADCChannelCount = 66;
            /// The available Capture Channels
            enum CaptureChannel : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Capture channels
                CaptureNone = ChannelNone
            };


            static const uint32_t CaptureChannelCount = 0;
            /// The available ConstantCurrent Channels (with netname bindings)
            enum ConstantCurrentChannel : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// ConstantCurrent channels
                ConstantCurrentNone = ChannelNone
            };


            static const uint32_t ConstantCurrentCount = 0;
            /// The available DAC Channels (with netname bindings)
            enum DACChannel : uint32_t
            {
                DACT_P_DAC1 = 0x00000000,     // T_P_DAC.0
                DACT_P_DAC2 = 0x00000001,     // T_P_DAC.1
                DACT_S_DAC1 = 0x00010000,     // T_S_DAC.0
                DACT_S_DAC2 = 0x00010001,     // T_S_DAC.1
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// DAC channels
                DACNone = ChannelNone
            };


            static const uint32_t DACChannelCount = 4;
            /// The available External Interrupt Channels (with netname bindings)
            enum ExternalInterruptChannel : uint32_t
            {
                ExternalInterruptPWR_INT_A = 0x0000000B,     // Internal.11
                ExternalInterruptPWR_INT_B = 0x0000000C,     // Internal.12
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// ExternalInterrupt channels
                ExternalInterruptNone = ChannelNone
            };


            static const uint32_t ExternalInterruptChannelCount = 2;
            /// The available Pulse In Channels (with netname bindings)
            enum PulseInChannel : uint32_t
            {
                PulseInENG_RUNNING = 0x00000002,     // Engine.2
                PulseInT_S_MON_FREQ = 0x00010003,     // ThrottleMonitor.3
                PulseInT_P_MON_FREQ = 0x00010004,     // ThrottleMonitor.4
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// PulseIn channels
                PulseInNone = ChannelNone
            };


            static const uint32_t PulseInChannelCount = 3;
            /// The available Potentiometer Channels (with netname bindings)
            enum PotentiometerChannel : uint32_t
            {
                PotentiometerT_P_BIAS_OUT = 0x00000000,     // T_P_BIAS.0
                PotentiometerT_S_BIAS_OUT = 0x00010000,     // T_S_BIAS.0
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Potentiometer channels
                PotentiometerNone = ChannelNone
            };


            static const uint32_t PotentiometerChannelCount = 2;
            /// The available PWM Channels (with netname bindings)
            enum PWMChannel : uint32_t
            {
                PWMT_P_DAC_SW = 0x00000001,     // T_P_PWM.1
                PWMT_P_OPEN_D = 0x00000004,     // T_P_PWM.4
                PWMT_S_DAC_SW = 0x00010001,     // T_S_PWM.1
                PWMT_S_OPEN_D = 0x00010002,     // T_S_PWM.2
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// PWM channels
                PWMNone = ChannelNone
            };


            static const uint32_t PWMChannelCount = 4;
            /// The available I2C Addresses (with netname bindings) (pre Read/Write split)
            enum I2CAddress : uint16_t
            {
                I2CENG = 0x020,     // T.ENG = 0b0100 000x
                I2CIO = 0x020,     // G.IO = 0b0100 000x
                I2CDrive = 0x041,     // G.Drive = 0b1000 001x
                I2CNeutral = 0x044,     // G.Neutral = 0b1000 100x
                I2CBackflush = 0x050,     // G.Backflush = 0b1010 000x
                I2CPwrMonG = 0x048,     // G.PwrMonG = 0b1001 000x
                I2CPower = 0x055,     // G.Power = 0b1010 101x
                I2CPWR = 0x020,     // PWR.PWR = 0b0100 000x
                I2CJetBusA = 0x041,     // PWR.JetBusA = 0b1000 001x
                I2CJetBusB = 0x044,     // PWR.JetBusB = 0b1000 100x
                I2CPwrMon = 0x048,     // PWR.PwrMon = 0b1001 000x
                I2CVesselBus = 0x050,     // PWR.VesselBus = 0b1010 000x
                I2CPwrInA = 0x054,     // PWR.PwrInA = 0b1010 100x
                I2CPwrInB = 0x055,     // PWR.PwrInB = 0b1010 101x
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// I2C channels
                I2CNone = AddressNone
            };


            static const uint16_t I2CAddressCount = 14;
            /// The available AAC port(s)
            enum class AACPort : uint32_t
            {
                T_P_OUT = 0,
                T_S_OUT = 1,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// AAC Ports
                None = PortNone
            };


            static const uint32_t AACPortCount = 2;
            /// The available ADC port(s)
            enum class ADCPort : uint32_t
            {
                ADC1 = 0,
                GBMonitorDrive = 1,
                GBMonitorNeutral = 2,
                GBMonitorBackflush = 3,
                GBMonitorPower = 4,
                GBMonitorControl = 5,
                JetBusAMonitor = 6,
                JetBusBMonitor = 7,
                VesselBusMonitor = 8,
                PwrInAMonitor = 9,
                PwrInBMonitor = 10,
                MicroPowerMonitor = 11,
                T_P_ADC = 12,
                T_S_ADC = 13,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// ADC Ports
                None = PortNone
            };


            static const uint32_t ADCPortCount = 14;
            /// The available VRU port(s)
            enum class VRUPort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// VRU Ports
                None = PortNone
            };


            static const uint32_t VRUPortCount = 0;
            /// The available CAN port(s)
            enum class CANPort : uint32_t
            {
                PropulsionLine = 0,
                SystemRing = 1,
                PeerMicroLinkTunnelA = 2,
                PeerMicroLinkTunnelB = 3,
                BackupMicroLink = 4,
                LocalMicroLink = 5,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// CAN Ports
                None = PortNone
            };


            static const uint32_t CANPortCount = 6;
            /// The available Ring port(s)
            enum class RingPort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Ring Ports
                None = PortNone
            };


            static const uint32_t RingPortCount = 0;
            /// The available Capture port(s)
            enum class CapturePort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Capture Ports
                None = PortNone
            };


            static const uint32_t CapturePortCount = 0;
            /// The available ConstantCurrents device(s)
            enum class ConstantCurrentDevice : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// ConstantCurrent Devices
                None = PortNone
            };


            static const uint32_t ConstantCurrentDeviceCount = 0;
            /// The available DAC port(s)
            enum class DACPort : uint32_t
            {
                T_P_DAC = 0,
                T_S_DAC = 1,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// DAC Ports
                None = PortNone
            };


            static const uint32_t DACPortCount = 2;
            /// The available Ethernet port(s)
            enum class EthernetPort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Ethernet Ports
                None = PortNone
            };


            static const uint32_t EthernetPortCount = 0;
            /// The available ExternalInterrupt Device(s)
            enum class ExternalInterruptDevice : uint32_t
            {
                Internal = 0,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// ExternalInterrupt Devices
                None = PortNone
            };


            static const uint32_t ExternalInterruptDeviceCount = 1;
            /// The available GPIO port(s)
            enum class GPIOPort : uint32_t
            {
                GPIOA = 0x0000,
                GPIOB = 0x0001,
                GPIOC = 0x0002,
                GPIOD = 0x0003,
                GPIOE = 0x0004,
                GPIOGB = 0x0005,
                GPIOTH = 0x0006,
                GPIOPWR = 0x0007,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// GPIO Ports
                None = PortNone
            };


            static const uint32_t GPIOPortCount = 8;
            /// The available GPS port(s)
            enum class GPSPort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// GPS Ports
                None = PortNone
            };


            static const uint32_t GPSPortCount = 0;
            /// The available I2C port(s)
            enum class I2CPort : uint32_t
            {
                T = 0,
                G = 1,
                PWR = 2,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// I2C Ports
                None = PortNone
            };


            static const uint32_t I2CPortCount = 3;
            /// The available IMU port(s)
            enum class IMUPort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// IMU Ports
                None = PortNone
            };


            static const uint32_t IMUPortCount = 0;
            /// The available NIL port(s)
            enum class NILPort : uint32_t
            {
                PeerMicroLink = 0,
                BackupMicroLink = 1,
                LocalMicroLink = 2,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// NIL Ports
                None = PortNone
            };


            static const uint32_t NILPortCount = 3;
            /// The available NV port(s)
            enum class NVPort : uint32_t
            {
                FRAM = 0,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// NV Ports
                None = PortNone
            };


            static const uint32_t NVPortCount = 1;
            /// The available Pipe port(s)
            enum class PipePort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Pipe Ports
                None = PortNone
            };


            static const uint32_t PipePortCount = 0;
            /// The available Potentiometer port(s)
            enum class PotentiometerPort : uint32_t
            {
                T_P_BIAS = 0,
                T_S_BIAS = 1,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Potentiometer Ports
                None = PortNone
            };


            static const uint32_t PotentiometerPortCount = 2;
            /// The available Pulse In port(s)
            enum class PulseInPort : uint32_t
            {
                Engine = 0,
                ThrottleMonitor = 1,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Pulse In Ports
                None = PortNone
            };


            static const uint32_t PulseInPortCount = 2;
            /// The available Pulse Out port(s)
            enum class PulseOutPort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Pulse Out Ports
                None = PortNone
            };


            static const uint32_t PulseOutPortCount = 0;
            /// The available PWM port(s)
            enum class PWMPort : uint32_t
            {
                T_P_PWM = 0,
                T_S_PWM = 1,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// PWM Ports
                None = PortNone
            };


            static const uint32_t PWMPortCount = 2;
            /// The available SPI port(s)
            enum class SPIPort : uint32_t
            {
                Mem = 0,
                T_P = 1,
                T_S = 2,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// SPI Ports
                None = PortNone
            };


            static const uint32_t SPIPortCount = 3;
            /// The available USART port(s)
            enum class USARTPort : uint32_t
            {
                Debug = 0,
                PeerMicroLink = 1,
                BackupMicroLink = 2,
                LocalMicroLink = 3,
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// USART Ports
                None = PortNone
            };


            static const uint32_t USARTPortCount = 4;
            /// The available Graphic port(s)
            enum class GraphicPort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Graphic Ports
                None = PortNone
            };


            static const uint32_t GraphicPortCount = 0;
            /// The available Socket port(s)
            enum class SocketPort : uint32_t
            {
                /// The raison d'etre for this is so that there is at least ONE item
                /// in this enum - empty enums are illegal and we may validly have no
                /// Socket Ports
                None = PortNone
            };


            static const uint32_t SocketPortCount = 0;
        }


    }


}


