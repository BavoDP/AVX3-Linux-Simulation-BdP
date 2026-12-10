///
/// Override:
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/HALGen/Source/HALGen.py
/// XML Model:
///     BuildTools/CodeGen/HALGen/Source/HALModel.py
/// Generator Command Line:
///     -t ../../Platform/HJHAL/Templates/HWMap.h.tmpl -o Source/Generated/HWMap.h ../../Platform/HJHardwareDefinitions/CCUmainF469h100HAL.xml Source/CCUmainF469h100HALoverride.xml
///
/// $generated
///


#pragma once
// Includes
#include <stdint.h>
#include "HJHAL/HAL.h"


// Types
namespace HamJet::Drivers::HWMap
{
    ///
    /// Node specific HAL definitions. Defines all of the pins, channels, ports,
    /// and other devices for this node.
    ///


    /// The available GPIO Input Pins (with netname bindings)
    enum InputPin : uint32_t
    {
        InputENG_START_FB = 0x0000000C,    // GPIOA.12
        InputBOOT1 = 0x00010002,    // GPIOB.2
        InputDBG_GPIO = 0x00010005,    // GPIOB.5
        InputBNOTA = 0x0002000D,    // GPIOC.13
        InputIMU_INT = 0x0002000E,    // GPIOC.14
        InputJET_POS4 = 0x80030003,    // GPIOD.3
        InputJET_POS2 = 0x80030004,    // GPIOD.4
        InputJET_POS1 = 0x80030005,    // GPIOD.5
        InputT_S_UNUSED = 0x00030009,    // GPIOD.9
        InputKEY_SW_ON = 0x80040002,    // GPIOE.2
        InputENG_RUN = 0x00040003,    // GPIOE.3
        InputMUX_MON = 0x00040008,    // GPIOE.8
        InputGB_FB1 = 0x80050002,    // GPIOF.2
        InputSHIFT_INHIBIT = 0x80050003,    // GPIOF.3
        InputMUX_IS_REQD = 0x00060001,    // GPIOG.1
        InputT_P_UNUSED = 0x00060003,    // GPIOG.3
        InputPWR_INT_A = 0x80070002,    // GPIOH.2
        InputPWR_INT_B = 0x80070003,    // GPIOH.3
        InputPWR_GD = 0x00070004,    // GPIOH.4
        InputSTN_ON = 0x80070005,    // GPIOH.5
        InputSOL_FAULT = 0x80080001,    // GPIOI.1
        InputENG_DISEN = 0x80080008,    // GPIOI.8
        InputENG_LOCAL = 0x80080009,    // GPIOI.9
        InputGB_FB2 = 0x8008000B,    // GPIOI.11
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Input pins
        InputNone = ChannelNone
    };
    static const uint32_t InputPinCount = 24;
    /// The available GPIO Output Pins (with netname bindings)
    enum OutputPin : uint32_t
    {
        OutputSPWR_STR_EN = 0x00020007,    // GPIOC.7
        OutputSPWR_REV_EN = 0x00020008,    // GPIOC.8
        OutputSOL_CS = 0x8002000C,    // GPIOC.12
        OutputSOL_EN = 0x00030002,    // GPIOD.2
        OutputPWR_EN = 0x00030007,    // GPIOD.7
        OutputT_S_PWR_EN = 0x80030008,    // GPIOD.8
        OutputT_S_DAC_SYNC = 0x8003000A,    // GPIOD.10
        OutputT_S_ALT_EN = 0x8003000B,    // GPIOD.11
        OutputT_S_BIAS_ON = 0x0003000D,    // GPIOD.13
        OutputT_S_ADC_CS = 0x8003000E,    // GPIOD.14
        OutputT_S_BIAS_SYNC = 0x8003000F,    // GPIOD.15
        OutputMUX_REQ = 0x00040007,    // GPIOE.7
        OutputT_P_OUT_EN = 0x8004000A,    // GPIOE.10
        OutputT_P_ALT_EN = 0x8004000B,    // GPIOE.11
        OutputT_P_BIAS_ON = 0x0004000F,    // GPIOE.15
        OutputMEM_HOLD = 0x80050005,    // GPIOF.5
        OutputMEM_CS = 0x80050006,    // GPIOF.6
        OutputMEM_WP = 0x8005000A,    // GPIOF.10
        OutputLED_RED = 0x0005000E,    // GPIOF.14
        OutputLED_GRN = 0x8005000F,    // GPIOF.15
        OutputT_P_PWR_EN = 0x80060002,    // GPIOG.2
        OutputT_P_DAC_SYNC = 0x80060004,    // GPIOG.4
        OutputT_P_BIAS_SYNC = 0x80060005,    // GPIOG.5
        OutputT_P_ADC_CS = 0x80060006,    // GPIOG.6
        OutputSNS_EN = 0x0006000A,    // GPIOG.10
        OutputSNS_CS = 0x8006000B,    // GPIOG.11
        OutputT_S_OUT_EN = 0x80070007,    // GPIOH.7
        OutputSOL_PHASE = 0x00080000,    // GPIOI.0
        OutputSOL_RESET = 0x80080003,    // GPIOI.3
        OutputPOS_PWR_12V = 0x00080004,    // GPIOI.4
        OutputPOS_4TO20 = 0x80080007,    // GPIOI.7
        OutputSTN_PWR_EN = 0x0008000A,    // GPIOI.10
        OutputSNS_PWR_12V_D = 0x00090000,    // GPIOSNS.0
        OutputSNS_PWR_12V_C = 0x00090001,    // GPIOSNS.1
        OutputSNS_PWR_12V_B = 0x00090002,    // GPIOSNS.2
        OutputSNS_PWR_12V_A = 0x00090003,    // GPIOSNS.3
        OutputSNS_PULLDOWN_C = 0x80090004,    // GPIOSNS.4
        OutputSNS_PULLDOWN_B = 0x80090005,    // GPIOSNS.5
        OutputSNS_PULLDOWN_A = 0x80090006,    // GPIOSNS.6
        OutputSNS_PULLUP_C = 0x00090007,    // GPIOSNS.7
        OutputSNS_PWR_12V_RPM = 0x80090008,    // GPIOSNS.8
        OutputSNS_PULLUP_B = 0x00090009,    // GPIOSNS.9
        OutputSNS_PULLUP_A = 0x0009000A,    // GPIOSNS.10
        OutputSNS_PULLDOWN_D = 0x8009000B,    // GPIOSNS.11
        OutputSNS_PULLUP_D = 0x0009000C,    // GPIOSNS.12
        OutputSNS_PWR_EN = 0x8009000F,    // GPIOSNS.15
        OutputGB_BACK = 0x800A0000,    // GPIOEG.0
        OutputGB_NEUT = 0x000A0001,    // GPIOEG.1
        OutputGB_DRV = 0x800A0002,    // GPIOEG.2
        OutputENG_START_EN = 0x800A0003,    // GPIOEG.3
        OutputTH_SELECT = 0x800A0004,    // GPIOEG.4
        OutputTH_IDLE_SW = 0x800A0005,    // GPIOEG.5
        OutputTH_DEC_SW = 0x800A0006,    // GPIOEG.6
        OutputTH_INC_SW = 0x800A0007,    // GPIOEG.7
        OutputINLED_BLUE = 0x800A0008,    // GPIOEG.8
        OutputINLED_WHITE = 0x800A0009,    // GPIOEG.9
        OutputOUTLED_BLUE = 0x800A000A,    // GPIOEG.10
        OutputOUTLED_WHITE = 0x800A000B,    // GPIOEG.11
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Output pins
        OutputNone = ChannelNone
    };
    static const uint32_t OutputPinCount = 58;
    /// The available AAC Channels (with netname bindings)
    enum AACChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// AAC channels
        AACNone = ChannelNone
    };
    static const uint32_t AACChannelCount = 0;
    /// The available ADC Channels (with netname bindings)
    enum ADCChannel : uint32_t
    {
        ADCMON_24V = 0x00000000,     // ADC1.0
        ADCMON_9V_REV = 0x00000006,     // ADC1.6
        ADCMON_9V_STR = 0x00000007,     // ADC1.7
        ADCMON_3V3_J = 0x00000008,     // ADC1.8
        ADCMON_3V3_EG = 0x00000009,     // ADC1.9
        ADCMON_5V = 0x0000000D,     // ADC1.13
        ADCMON_13V2_J = 0x0000000E,     // ADC1.14
        ADCMON_5V_J = 0x0000000F,     // ADC1.15
        ADC1_VREFINT = 0x00000011,     // ADC1.17
        ADC1_VTS = 0x00000012,     // ADC1.18
        ADCSNS_VOUT = 0x00010001,     // ADC2.1
        ADCMON_POS_PWR = 0x0002000A,     // ADC3.10
        ADCSTR = 0x0002000B,     // ADC3.11
        ADCREV = 0x0002000C,     // ADC3.12
        ADCEG_DRIVE_VBUS = 0x00030000,     // EGMonitorDrive.0
        ADCEG_DRIVE_VSENSE = 0x00030001,     // EGMonitorDrive.1
        ADCEG_DRIVE_VBUS_3V8_GI = 0x00030002,     // EGMonitorDrive.2
        ADCEG_DRIVE_TEMP = 0x00030004,     // EGMonitorDrive.4
        ADCEG_NEUTRAL_VBUS = 0x00040000,     // EGMonitorNeutral.0
        ADCEG_NEUTRAL_VSENSE = 0x00040001,     // EGMonitorNeutral.1
        ADCEG_NEUTRAL_VBUS_3V8_GI = 0x00040002,     // EGMonitorNeutral.2
        ADCEG_NEUTRAL_TEMP = 0x00040004,     // EGMonitorNeutral.4
        ADCEG_BACKFLUSH_VBUS = 0x00050000,     // EGMonitorBackflush.0
        ADCEG_BACKFLUSH_VSENSE = 0x00050001,     // EGMonitorBackflush.1
        ADCEG_BACKFLUSH_VBUS_3V8_GI = 0x00050002,     // EGMonitorBackflush.2
        ADCEG_BACKFLUSH_TEMP = 0x00050004,     // EGMonitorBackflush.4
        ADCPWR_BATTERY_A_VBUS = 0x00060000,     // PWRPowerInputA.0
        ADCPWR_BATTERY_A_VSENSE = 0x00060001,     // PWRPowerInputA.1
        ADCPWR_BATTERY_A_VBUS_3V8_GI = 0x00060002,     // PWRPowerInputA.2
        ADCPWR_BATTERY_A_TEMP = 0x00060004,     // PWRPowerInputA.4
        ADCPWR_BATTERY_B_VBUS = 0x00070000,     // PWRPowerInputB.0
        ADCPWR_BATTERY_B_VSENSE = 0x00070001,     // PWRPowerInputB.1
        ADCPWR_BATTERY_B_VBUS_3V8_GI = 0x00070002,     // PWRPowerInputB.2
        ADCPWR_BATTERY_B_TEMP = 0x00070004,     // PWRPowerInputB.4
        ADCPWR_STATION_A_VBUS_48V_SS = 0x00080000,     // PWRStationA.0
        ADCPWR_STATION_A_VSENSE_48V_SS = 0x00080001,     // PWRStationA.1
        ADCPWR_STATION_A_VBUS_5V_SS = 0x00080002,     // PWRStationA.2
        ADCPWR_STATION_A_TEMP = 0x00080004,     // PWRStationA.4
        ADCPWR_STATION_B_VBUS_48V_SS = 0x00090000,     // PWRStationB.0
        ADCPWR_STATION_B_VSENSE_48V_SS = 0x00090001,     // PWRStationB.1
        ADCPWR_STATION_B_VBUS_5V_SS = 0x00090002,     // PWRStationB.2
        ADCPWR_STATION_B_TEMP = 0x00090004,     // PWRStationB.4
        ADCT_P_DRV_FAULT = 0x000A0000,     // T_P_ADC.0
        ADCT_P_MON_OUT_L = 0x000A0001,     // T_P_ADC.1
        ADCT_P_BIAS = 0x000A0002,     // T_P_ADC.2
        ADCT_P_MON_BREF = 0x000A0003,     // T_P_ADC.3
        ADCT_P_MON_OUT_H = 0x000A0004,     // T_P_ADC.4
        ADCT_P_MON_14V7 = 0x000A0005,     // T_P_ADC.5
        ADCT_P_MON_REF = 0x000A0006,     // T_P_ADC.6
        ADCT_P_MON_5V = 0x000A0007,     // T_P_ADC.7
        ADCT_S_DRV_FAULT = 0x000B0000,     // T_S_ADC.0
        ADCT_S_MON_OUT_L = 0x000B0001,     // T_S_ADC.1
        ADCT_S_BIAS = 0x000B0002,     // T_S_ADC.2
        ADCT_S_MON_BREF = 0x000B0003,     // T_S_ADC.3
        ADCT_S_MON_OUT_H = 0x000B0004,     // T_S_ADC.4
        ADCT_S_MON_14V7 = 0x000B0005,     // T_S_ADC.5
        ADCT_S_MON_REF = 0x000B0006,     // T_S_ADC.6
        ADCT_S_MON_5V = 0x000B0007,     // T_S_ADC.7
        ADCSNS_PWR_MON_A = 0x000C0000,     // SNS.0
        ADCSNS_FILT_A = 0x000C0010,     // SNS.16
        ADCSNS_PWR_MON_B = 0x000C0020,     // SNS.32
        ADCSNS_FILT_B = 0x000C0030,     // SNS.48
        ADCSNS_PWR_MON_C = 0x000C0040,     // SNS.64
        ADCSNS_FILT_C = 0x000C0050,     // SNS.80
        ADCSNS_PWR_MON_D = 0x000C0060,     // SNS.96
        ADCSNS_FILT_D = 0x000C0070,     // SNS.112
        ADCSNS_PT100_B = 0x000C0080,     // SNS.128
        ADCSNS_PT100_A = 0x000C0090,     // SNS.144
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC channels
        ADCNone = ChannelNone
    };
    static const uint32_t ADCChannelCount = 68;
    /// The available Capture Channels
    enum CaptureChannel : uint32_t
    {
        CaptureENG_RUN = 0x00000001,     // TIM8_CH1
        CaptureSNS_RPM = 0x00000002,     // TIM8_CH2
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Capture channels
        CaptureNone = ChannelNone
    };
    static const uint32_t CaptureChannelCount = 2;
    /// The available ConstantCurrent Channels (with netname bindings)
    enum ConstantCurrentChannel : uint32_t
    {
        ConstantCurrentSTR_PORT = 0x00000000,     // SOL.0 Steering Port
        ConstantCurrentSTR_STBD = 0x00000001,     // SOL.1 Steering Starboard
        ConstantCurrentREV_UP = 0x00000002,     // SOL.2 Bucket Up
        ConstantCurrentREV_DN = 0x00000003,     // SOL.3 Bucket Down
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ConstantCurrent channels
        ConstantCurrentNone = ChannelNone
    };
    static const uint32_t ConstantCurrentCount = 4;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ExternalInterrupt channels
        ExternalInterruptNone = ChannelNone
    };
    static const uint32_t ExternalInterruptChannelCount = 0;
    /// The available Pulse In Channels (with netname bindings)
    enum PulseInChannel : uint32_t
    {
        PulseInT_P_MON_FREQ = 0x00000001,     // ThrottleMonitor_P.1
        PulseInT_S_MON_FREQ = 0x00010001,     // ThrottleMonitor_S.1
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PulseIn channels
        PulseInNone = ChannelNone
    };
    static const uint32_t PulseInChannelCount = 2;
    /// The available Potentiometer Channels (with netname bindings)
    enum PotentiometerChannel : uint32_t
    {
        PotentiometerT_P_BIAS_OUT = 0x00000000,     // T_P_BIAS.0
        PotentiometerT_P_BIAS_MODE = 0x00000001,     // T_P_BIAS.1
        PotentiometerT_S_BIAS_OUT = 0x00010000,     // T_S_BIAS.0
        PotentiometerT_S_BIAS_MODE = 0x00010001,     // T_S_BIAS.1
        PotentiometerPWR_VLS_A_OUT = 0x00020000,     // PWR_VLS_A.0
        PotentiometerPWR_VLS_B_OUT = 0x00030000,     // PWR_VLS_B.0
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Potentiometer channels
        PotentiometerNone = ChannelNone
    };
    static const uint32_t PotentiometerChannelCount = 6;
    /// The available PWM Channels (with netname bindings)
    enum PWMChannel : uint32_t
    {
        PWMT_P_DAC_SW = 0x00000004,     // T_P_PWM.4
        PWMT_S_DAC_SW = 0x00010001,     // T_S_PWM.1
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM channels
        PWMNone = ChannelNone
    };
    static const uint32_t PWMChannelCount = 2;
    /// The available I2C Addresses (with netname bindings) (pre Read/Write split)
    enum I2CAddress : uint16_t
    {
        I2CIMU = 0x069,     // SNS.IMU = 0b1101 001x
        I2CJetSensor = 0x020,     // SNS.JetSensor = 0b0100 000x
        I2CStationA = 0x041,     // PWR.StationA = 0b1000 001x
        I2CStationB = 0x044,     // PWR.StationB = 0b1000 100x
        I2CPowerInputA = 0x054,     // PWR.PowerInputA = 0b1010 100x
        I2CPowerInputB = 0x055,     // PWR.PowerInputB = 0b1010 101x
        I2CVoltageLevelA = 0x02F,     // PWR.VoltageLevelA = 0b0101 111x
        I2CVoltageLevelB = 0x02C,     // PWR.VoltageLevelB = 0b0101 100x
        I2CControl = 0x020,     // EG.Control = 0b0100 000x
        I2CDrive = 0x041,     // EG.Drive = 0b1000 001x
        I2CNeutral = 0x044,     // EG.Neutral = 0b1000 100x
        I2CBackflush = 0x050,     // EG.Backflush = 0b1010 000x
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C channels
        I2CNone = AddressNone
    };
    static const uint16_t I2CAddressCount = 12;
    /// The available AAC port(s)
    enum class AACPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// AAC Ports
        None = PortNone
    };
    static const uint32_t AACPortCount = 0;
    /// The available ADC port(s)
    enum class ADCPort : uint32_t
    {
        ADC1 = 0,
        ADC2 = 1,
        ADC3 = 2,
        EGMonitorDrive = 3,
        EGMonitorNeutral = 4,
        EGMonitorBackflush = 5,
        PWRPowerInputA = 6,
        PWRPowerInputB = 7,
        PWRStationA = 8,
        PWRStationB = 9,
        T_P_ADC = 10,
        T_S_ADC = 11,
        SNS = 12,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC Ports
        None = PortNone
    };
    static const uint32_t ADCPortCount = 13;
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
        CrossBus = 0,
        PeerMicroLinkTunnelA = 1,
        PeerMicroLinkTunnelB = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// CAN Ports
        None = PortNone
    };
    static const uint32_t CANPortCount = 3;
    /// The available Ring port(s)
    enum class RingPort : uint32_t
    {
        CrossBus = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Ring Ports
        None = PortNone
    };
    static const uint32_t RingPortCount = 1;
    /// The available Capture port(s)
    enum class CapturePort : uint32_t
    {
        Engine = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Capture Ports
        None = PortNone
    };
    static const uint32_t CapturePortCount = 1;
    /// The available ConstantCurrents device(s)
    enum class ConstantCurrentDevice : uint32_t
    {
        SOL = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ConstantCurrent Devices
        None = PortNone
    };
    static const uint32_t ConstantCurrentDeviceCount = 1;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ExternalInterrupt Devices
        None = PortNone
    };
    static const uint32_t ExternalInterruptDeviceCount = 0;
    /// The available GPIO port(s)
    enum class GPIOPort : uint32_t
    {
        GPIOA = 0x0000,
        GPIOB = 0x0001,
        GPIOC = 0x0002,
        GPIOD = 0x0003,
        GPIOE = 0x0004,
        GPIOF = 0x0005,
        GPIOG = 0x0006,
        GPIOH = 0x0007,
        GPIOI = 0x0008,
        GPIOSNS = 0x0009,
        GPIOEG = 0x000A,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// GPIO Ports
        None = PortNone
    };
    static const uint32_t GPIOPortCount = 11;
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
        SNS = 0,
        PWR = 1,
        EG = 2,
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// NIL Ports
        None = PortNone
    };
    static const uint32_t NILPortCount = 1;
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
        PWR_VLS_A = 2,
        PWR_VLS_B = 3,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Potentiometer Ports
        None = PortNone
    };
    static const uint32_t PotentiometerPortCount = 4;
    /// The available Pulse In port(s)
    enum class PulseInPort : uint32_t
    {
        ThrottleMonitor_P = 0,
        ThrottleMonitor_S = 1,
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
        T_S = 0,
        SOL = 1,
        T_P = 2,
        Mem = 3,
        SNS = 4,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// SPI Ports
        None = PortNone
    };
    static const uint32_t SPIPortCount = 5;
    /// The available USART port(s)
    enum class USARTPort : uint32_t
    {
        MicroLink = 0,
        Debug = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// USART Ports
        None = PortNone
    };
    static const uint32_t USARTPortCount = 2;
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
// namespace HamJet::Drivers::HWMap
