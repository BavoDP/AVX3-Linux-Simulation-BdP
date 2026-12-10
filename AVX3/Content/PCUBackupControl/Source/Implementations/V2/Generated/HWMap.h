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
///     -t ../../Platform/HJHAL/Templates/HWMap.h.tmpl -o Source/Implementations/V2/Generated/HWMap.h ../../Platform/HJHardwareDefinitions/PCUbackupF405h200HAL.xml Source/PCUbackupF405h200HALoverride.xml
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
        InputBUS_BK_FLT = 0x00000001,    // GPIOA.1
        InputBNOTA = 0x0002000D,    // GPIOC.13
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Input pins
        InputNone = ChannelNone
    };
    static const uint32_t InputPinCount = 2;
    /// The available GPIO Output Pins (with netname bindings)
    enum OutputPin : uint32_t
    {
        OutputBUS_BK_EN = 0x00000000,    // GPIOA.0
        OutputMEM_HOLD_BK = 0x80000002,    // GPIOA.2
        OutputMEM_WP_BK = 0x80000003,    // GPIOA.3
        OutputMEM_CS_BK = 0x80000004,    // GPIOA.4
        OutputDBG_GPIO_BK = 0x00010007,    // GPIOB.7
        OutputLED_GRN_BK = 0x8002000E,    // GPIOC.14
        OutputLED_RED_BK = 0x0002000F,    // GPIOC.15
        OutputPWR_SHDN_BK = 0x80030000,    // GPIOD.0
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Output pins
        OutputNone = ChannelNone
    };
    static const uint32_t OutputPinCount = 8;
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
        ADCMON_5V_I_A = 0x0000000B,     // ADC1.11
        ADCMON_5V_I_B = 0x0000000C,     // ADC1.12
        ADCMON_5V_BK = 0x0000000D,     // ADC1.13
        ADC1_VTS = 0x00000010,     // ADC1.16
        ADC1_VREFINT = 0x00000011,     // ADC1.17
        ADCBACKUP_BUS_VBUS_48V_BK2 = 0x00010000,     // BackupBusMonitor.0
        ADCBACKUP_BUS_VSENSE_48V_BK2 = 0x00010001,     // BackupBusMonitor.1
        ADCBACKUP_BUS_VBUS_5V_BKI = 0x00010002,     // BackupBusMonitor.2
        ADCBACKUP_BUS_TEMP = 0x00010004,     // BackupBusMonitor.4
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC channels
        ADCNone = ChannelNone
    };
    static const uint32_t ADCChannelCount = 9;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ExternalInterrupt channels
        ExternalInterruptNone = ChannelNone
    };
    static const uint32_t ExternalInterruptChannelCount = 0;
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
        I2CBackupBus = 0x041,     // PWR_BK.BackupBus = 0b1000 001x
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C channels
        I2CNone = AddressNone
    };
    static const uint16_t I2CAddressCount = 1;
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
        BackupBusMonitor = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC Ports
        None = PortNone
    };
    static const uint32_t ADCPortCount = 2;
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
        Backup = 0,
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// GPIO Ports
        None = PortNone
    };
    static const uint32_t GPIOPortCount = 5;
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
        PWR_BK = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C Ports
        None = PortNone
    };
    static const uint32_t I2CPortCount = 1;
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
        Mem = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// SPI Ports
        None = PortNone
    };
    static const uint32_t SPIPortCount = 1;
    /// The available USART port(s)
    enum class USARTPort : uint32_t
    {
        Debug = 0,
        MainBMicroLink = 1,
        MainAMicroLink = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// USART Ports
        None = PortNone
    };
    static const uint32_t USARTPortCount = 3;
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
