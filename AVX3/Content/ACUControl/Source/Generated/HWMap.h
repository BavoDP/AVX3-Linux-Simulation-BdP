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
///     -t ../../Platform/HJHAL/Templates/HWMap.h.tmpl -o Source/Generated/HWMap.h ../../Platform/HJHardwareDefinitions/ACUacF405h100HAL.xml Source/ACUacF405h100HALoverride.xml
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
        InputMON_S_INT = 0x80000002,    // GPIOA.2
        InputMON_N_INT = 0x80000003,    // GPIOA.3
        InputBNOTA = 0x0002000D,    // GPIOC.13
        InputIMU_X_DRDY = 0x00040001,    // GPIOE.1
        InputIMU_I_INT1 = 0x00040003,    // GPIOE.3
        InputIMU_I_INT2 = 0x00040006,    // GPIOE.6
        InputISO_IN = 0x8004000E,    // GPIOE.14
        InputAnonymous = 0x0004000F,    // GPIOE.15
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Input pins
        InputNone = ChannelNone
    };
    static const uint32_t InputPinCount = 8;
    /// The available GPIO Output Pins (with netname bindings)
    enum OutputPin : uint32_t
    {
        OutputDBG_GPIO = 0x00010007,    // GPIOB.7
        OutputMEM_HOLD = 0x8001000A,    // GPIOB.10
        OutputMEM_WP = 0x8001000B,    // GPIOB.11
        OutputMEM_CS = 0x8001000C,    // GPIOB.12
        OutputPWR_5VC_ON = 0x80020003,    // GPIOC.3
        OutputPWR_N_ON = 0x80020004,    // GPIOC.4
        OutputPWR_S_ON = 0x80020005,    // GPIOC.5
        OutputPWR_SHDN_B = 0x80020008,    // GPIOC.8
        OutputPWR_SHDN_A = 0x80020009,    // GPIOC.9
        OutputLED_GRN_C = 0x8002000E,    // GPIOC.14
        OutputLED_RED_C = 0x0002000F,    // GPIOC.15
        OutputIMU_X_SYNC = 0x00030000,    // GPIOD.0
        OutputIMU_X_CS = 0x80030001,    // GPIOD.1
        OutputLED_GRN_D = 0x80030003,    // GPIOD.3
        OutputLED_RED_D = 0x00030004,    // GPIOD.4
        OutputSER_2_RX_SRC = 0x0003000A,    // GPIOD.10
        OutputSER_D_TX_SRC = 0x0003000B,    // GPIOD.11
        OutputSER_B_TX_SRC = 0x0003000C,    // GPIOD.12
        OutputSER_B_TX_EN = 0x8003000D,    // GPIOD.13
        OutputIMU_X_RESET = 0x00040000,    // GPIOE.0
        OutputIMU_I_CS1 = 0x80040002,    // GPIOE.2
        OutputIMU_I_SYNC = 0x00040004,    // GPIOE.4
        OutputIMU_I_CS2 = 0x80040005,    // GPIOE.5
        OutputSER_S_SHDN = 0x80040007,    // GPIOE.7
        OutputSER_D_SHDN = 0x80040008,    // GPIOE.8
        OutputSER_S_MODE = 0x00040009,    // GPIOE.9
        OutputSER_D_MODE = 0x0004000A,    // GPIOE.10
        OutputIMU_C_RESET = 0x8004000B,    // GPIOE.11
        OutputIMU_C_ISP = 0x0004000C,    // GPIOE.12
        OutputISO_OUT = 0x0004000D,    // GPIOE.13
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Output pins
        OutputNone = ChannelNone
    };
    static const uint32_t OutputPinCount = 30;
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
        ADC1_VTS = 0x00000010,     // ADC1.16
        ADC1_VREFINT = 0x00000011,     // ADC1.17
        ADCMON_48V_C = 0x0001000A,     // ADC2.10
        ADCMON_5V_C = 0x0001000B,     // ADC2.11
        ADCMON_5V_M = 0x0001000C,     // ADC2.12
        ADCMON_NMEA2K_VBUS_12V_N2 = 0x00020000,     // MON_NMEA2K.0
        ADCMON_NMEA2K_VSENSE_12V_N2 = 0x00020001,     // MON_NMEA2K.1
        ADCMON_NMEA2K_VBUS_12V_N = 0x00020002,     // MON_NMEA2K.2
        ADCMON_NMEA2K_VBUS_5V_N = 0x00020003,     // MON_NMEA2K.3
        ADCMON_NMEA2K_TEMP = 0x00020004,     // MON_NMEA2K.4
        ADCMON_SER_VBUS_12V_S2 = 0x00030000,     // MON_SER.0
        ADCMON_SER_VSENSE_12V_S2 = 0x00030001,     // MON_SER.1
        ADCMON_SER_VBUS_12V_S = 0x00030002,     // MON_SER.2
        ADCMON_SER_VBUS_5V_S = 0x00030003,     // MON_SER.3
        ADCMON_SER_TEMP = 0x00030004,     // MON_SER.4
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC channels
        ADCNone = ChannelNone
    };
    static const uint32_t ADCChannelCount = 15;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// DAC channels
        DACNone = ChannelNone
    };
    static const uint32_t DACChannelCount = 0;
    /// The available External Interrupt Channels (with netname bindings)
    enum ExternalInterruptChannel : uint32_t
    {
        ExternalInterruptIMU_X_DRDY = 0x00000001,     // Internal.1
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ExternalInterrupt channels
        ExternalInterruptNone = ChannelNone
    };
    static const uint32_t ExternalInterruptChannelCount = 1;
    /// The available Pulse In Channels (with netname bindings)
    enum PulseInChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PulseIn channels
        PulseInNone = ChannelNone
    };
    static const uint32_t PulseInChannelCount = 0;
    /// The available Potentiometer Channels (with netname bindings)
    enum PotentiometerChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Potentiometer channels
        PotentiometerNone = ChannelNone
    };
    static const uint32_t PotentiometerChannelCount = 0;
    /// The available PWM Channels (with netname bindings)
    enum PWMChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM channels
        PWMNone = ChannelNone
    };
    static const uint32_t PWMChannelCount = 0;
    /// The available I2C Addresses (with netname bindings) (pre Read/Write split)
    enum I2CAddress : uint16_t
    {
        I2CNMEA2K = 0x040,     // MON.NMEA2K = 0b1000 000x
        I2CSER = 0x050,     // MON.SER = 0b1010 000x
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C channels
        I2CNone = AddressNone
    };
    static const uint16_t I2CAddressCount = 2;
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
        MON_NMEA2K = 2,
        MON_SER = 3,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC Ports
        None = PortNone
    };
    static const uint32_t ADCPortCount = 4;
    /// The available VRU port(s)
    enum class VRUPort : uint32_t
    {
        CHIMU = 0,
        Xsens = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// VRU Ports
        None = PortNone
    };
    static const uint32_t VRUPortCount = 2;
    /// The available CAN port(s)
    enum class CANPort : uint32_t
    {
        NMEA2000 = 0,
        MainAMicroLink = 1,
        MainBMicroLink = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// CAN Ports
        None = PortNone
    };
    static const uint32_t CANPortCount = 3;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// DAC Ports
        None = PortNone
    };
    static const uint32_t DACPortCount = 0;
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
        GPIOH = 0x0005,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// GPIO Ports
        None = PortNone
    };
    static const uint32_t GPIOPortCount = 6;
    /// The available GPS port(s)
    enum class GPSPort : uint32_t
    {
        GPS = 0x0000,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// GPS Ports
        None = PortNone
    };
    static const uint32_t GPSPortCount = 1;
    /// The available I2C port(s)
    enum class I2CPort : uint32_t
    {
        MON = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C Ports
        None = PortNone
    };
    static const uint32_t I2CPortCount = 1;
    /// The available IMU port(s)
    enum class IMUPort : uint32_t
    {
        CHIMU = 0,
        Xsens = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// IMU Ports
        None = PortNone
    };
    static const uint32_t IMUPortCount = 2;
    /// The available NIL port(s)
    enum class NILPort : uint32_t
    {
        MainAMicroLink = 0,
        MainBMicroLink = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// NIL Ports
        None = PortNone
    };
    static const uint32_t NILPortCount = 2;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Potentiometer Ports
        None = PortNone
    };
    static const uint32_t PotentiometerPortCount = 0;
    /// The available Pulse In port(s)
    enum class PulseInPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Pulse In Ports
        None = PortNone
    };
    static const uint32_t PulseInPortCount = 0;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM Ports
        None = PortNone
    };
    static const uint32_t PWMPortCount = 0;
    /// The available SPI port(s)
    enum class SPIPort : uint32_t
    {
        IMU_X = 0,
        Mem = 1,
        IMU_I = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// SPI Ports
        None = PortNone
    };
    static const uint32_t SPIPortCount = 3;
    /// The available USART port(s)
    enum class USARTPort : uint32_t
    {
        MainBMicroLink = 0,
        Debug = 1,
        SER_2 = 2,
        SER_1 = 3,
        IMU_C = 4,
        MainAMicroLink = 5,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// USART Ports
        None = PortNone
    };
    static const uint32_t USARTPortCount = 6;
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
