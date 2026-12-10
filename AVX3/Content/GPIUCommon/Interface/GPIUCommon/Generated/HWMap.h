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
///     -t ../../Platform/HJHAL/Templates/HWMap.h.tmpl -o Interface/GPIUCommon/Generated/HWMap.h ../../Platform/HJHardwareDefinitions/GPIUmainF405h100HAL.xml Source/GPIUmainF405h100HALoverride.xml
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
        InputIPWR_ISON_A = 0x80000000,    // GPIOA.0
        InputIPWR_ISON_B = 0x80000001,    // GPIOA.1
        InputPWR_GD = 0x0000000A,    // GPIOA.10
        InputUNUSED2 = 0x00010000,    // GPIOB.0
        InputUNUSED1 = 0x00020005,    // GPIOC.5
        InputMICRO_RX = 0x00020007,    // GPIOC.7
        InputBNOTA = 0x0002000D,    // GPIOC.13
        InputMUX_IS_REQ = 0x0003000D,    // GPIOD.13
        InputMUX_MON = 0x0003000E,    // GPIOD.14
        InputDIO_IN_A = 0x80070006,    // GPIOD2.6
        InputDIO_IN_B = 0x80070007,    // GPIOD2.7
        InputDIO_IN_C = 0x80070008,    // GPIOD2.8
        InputDIO_IN_D = 0x80070009,    // GPIOD2.9
        InputDIO_IN_E = 0x8007000A,    // GPIOD2.10
        InputDIO_IN_F = 0x8007000B,    // GPIOD2.11
        InputDIO_IN_G = 0x8007000C,    // GPIOD2.12
        InputDIO_IN_H = 0x8007000D,    // GPIOD2.13
        InputDIO_IN_I = 0x8007000E,    // GPIOD2.14
        InputDIO_IN_J = 0x8007000F,    // GPIOD2.15
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Input pins
        InputNone = ChannelNone
    };
    static const uint32_t InputPinCount = 19;
    /// The available GPIO Output Pins (with netname bindings)
    enum OutputPin : uint32_t
    {
        OutputMEM_HOLD = 0x80000002,    // GPIOA.2
        OutputMEM_WP = 0x80000003,    // GPIOA.3
        OutputMEM_CS = 0x80000004,    // GPIOA.4
        OutputIPWR_EN_A = 0x80010001,    // GPIOB.1
        OutputDBG_GPIO = 0x00010007,    // GPIOB.7
        OutputAIO_A_IN_EN = 0x8001000C,    // GPIOB.12
        OutputIPWR_EN_B = 0x80020004,    // GPIOC.4
        OutputMICRO_TX = 0x00020006,    // GPIOC.6
        OutputLED_GRN = 0x8002000E,    // GPIOC.14
        OutputLED_RED = 0x0002000F,    // GPIOC.15
        OutputAIO_B_IN_EN = 0x80030002,    // GPIOD.2
        OutputAIO_B_OUT_SYNC = 0x80030003,    // GPIOD.3
        OutputAIO_B_DAC_SYNC = 0x80030004,    // GPIOD.4
        OutputLED_4_GRN = 0x00030008,    // GPIOD.8
        OutputLED_4_RED = 0x00030009,    // GPIOD.9
        OutputLED_3_GRN = 0x0003000A,    // GPIOD.10
        OutputLED_3_RED = 0x0003000B,    // GPIOD.11
        OutputMUX_REQ = 0x0003000F,    // GPIOD.15
        OutputAIO_B_OUT_EN = 0x80040000,    // GPIOE.0
        OutputAIO_B_PWR_EN = 0x80040001,    // GPIOE.1
        OutputAIO_B_IN2_CRNT = 0x00040002,    // GPIOE.2
        OutputAIO_B_IN1_CRNT = 0x00040003,    // GPIOE.3
        OutputAIO_B_ADC_CS = 0x80040004,    // GPIOE.4
        OutputAIO_B_BRKDET = 0x00040006,    // GPIOE.6
        OutputAIO_A_IN1_CRNT = 0x00040007,    // GPIOE.7
        OutputAIO_A_IN2_CRNT = 0x00040008,    // GPIOE.8
        OutputAIO_A_ADC_CS = 0x8004000A,    // GPIOE.10
        OutputAIO_A_BRKDET = 0x0004000B,    // GPIOE.11
        OutputAIO_A_PWR_EN = 0x8004000C,    // GPIOE.12
        OutputAIO_A_OUT_EN = 0x8004000D,    // GPIOE.13
        OutputAIO_A_DAC_SYNC = 0x8004000E,    // GPIOE.14
        OutputAIO_A_OUT_SYNC = 0x8004000F,    // GPIOE.15
        OutputDIO_DIR_A = 0x00060000,    // GPIOD1.0
        OutputDIO_OUT_A = 0x80060001,    // GPIOD1.1
        OutputDIO_DIR_B = 0x00060002,    // GPIOD1.2
        OutputDIO_OUT_B = 0x80060003,    // GPIOD1.3
        OutputDIO_DIR_C = 0x00060004,    // GPIOD1.4
        OutputDIO_OUT_C = 0x80060005,    // GPIOD1.5
        OutputDIO_DIR_D = 0x00060006,    // GPIOD1.6
        OutputDIO_OUT_D = 0x80060007,    // GPIOD1.7
        OutputDIO_DIR_E = 0x00060008,    // GPIOD1.8
        OutputDIO_OUT_E = 0x80060009,    // GPIOD1.9
        OutputDIO_DIR_F = 0x0006000A,    // GPIOD1.10
        OutputDIO_OUT_F = 0x8006000B,    // GPIOD1.11
        OutputDIO_DIR_G = 0x0006000C,    // GPIOD1.12
        OutputDIO_OUT_G = 0x8006000D,    // GPIOD1.13
        OutputDIO_DIR_H = 0x0006000E,    // GPIOD1.14
        OutputDIO_OUT_H = 0x8006000F,    // GPIOD1.15
        OutputDIO_DIR_I = 0x00070000,    // GPIOD2.0
        OutputDIO_OUT_I = 0x80070001,    // GPIOD2.1
        OutputDIO_DIR_J = 0x00070002,    // GPIOD2.2
        OutputDIO_OUT_J = 0x80070003,    // GPIOD2.3
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Output pins
        OutputNone = ChannelNone
    };
    static const uint32_t OutputPinCount = 52;
    /// The available AAC Channels (with netname bindings)
    enum AACChannel : uint32_t
    {
        AACAIO_A_xOUT_DRIVE = 0x00000000,     // AIO_A_OUT.0
        AACAIO_B_xOUT_DRIVE = 0x00010000,     // AIO_B_OUT.0
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// AAC channels
        AACNone = ChannelNone
    };
    static const uint32_t AACChannelCount = 2;
    /// The available ADC Channels (with netname bindings)
    enum ADCChannel : uint32_t
    {
        ADCMON_48V = 0x0000000A,     // ADC1.10
        ADCMON_5V = 0x0000000B,     // ADC1.11
        ADCUNUSED_ADC = 0x0000000C,     // ADC1.12
        ADCMON_3V3_M = 0x0000000D,     // ADC1.13
        ADC1_VTS = 0x00000010,     // ADC1.16
        ADC1_VREFINT = 0x00000011,     // ADC1.17
        ADCAIO_A_MON_REF = 0x00010000,     // AIO_A_ADC.0
        ADCAIO_A_MON_OUT_L = 0x00010001,     // AIO_A_ADC.1
        ADCAIO_A_MON_IN1 = 0x00010002,     // AIO_A_ADC.2
        ADCAIO_A_MON_IN2 = 0x00010003,     // AIO_A_ADC.3
        ADCAIO_A_MON_14V7 = 0x00010004,     // AIO_A_ADC.4
        ADCAIO_A_MON_5V = 0x00010005,     // AIO_A_ADC.5
        ADCAIO_A_MON_OUT_H = 0x00010006,     // AIO_A_ADC.6
        ADCAIO_B_MON_REF = 0x00020000,     // AIO_B_ADC.0
        ADCAIO_B_MON_OUT_L = 0x00020001,     // AIO_B_ADC.1
        ADCAIO_B_MON_IN1 = 0x00020002,     // AIO_B_ADC.2
        ADCAIO_B_MON_IN2 = 0x00020003,     // AIO_B_ADC.3
        ADCAIO_B_MON_14V7 = 0x00020004,     // AIO_B_ADC.4
        ADCAIO_B_MON_5V = 0x00020005,     // AIO_B_ADC.5
        ADCAIO_B_MON_OUT_H = 0x00020006,     // AIO_B_ADC.6
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC channels
        ADCNone = ChannelNone
    };
    static const uint32_t ADCChannelCount = 20;
    /// The available Capture Channels
    enum CaptureChannel : uint32_t
    {
        CapturePULSE_IN = 0x00000003,     // TIM4_CH3
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Capture channels
        CaptureNone = ChannelNone
    };
    static const uint32_t CaptureChannelCount = 1;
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
        DACAIO_A_DAC1 = 0x00000000,     // AIO_A_DAC.0
        DACAIO_A_DAC2 = 0x00000001,     // AIO_A_DAC.1
        DACAIO_B_DAC1 = 0x00010000,     // AIO_B_DAC.0
        DACAIO_B_DAC2 = 0x00010001,     // AIO_B_DAC.1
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
        PWMAIO_A_DAC_SW = 0x00000001,     // AIO_A_PWM.1
        PWMAIO_B_DAC_SW = 0x00010001,     // AIO_B_PWM.1
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM channels
        PWMNone = ChannelNone
    };
    static const uint32_t PWMChannelCount = 2;
    /// The available I2C Addresses (with netname bindings) (pre Read/Write split)
    enum I2CAddress : uint16_t
    {
        I2CD1 = 0x020,     // D1.D1 = 0b0100 000x
        I2CD2 = 0x020,     // D2.D2 = 0b0100 000x
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C channels
        I2CNone = AddressNone
    };
    static const uint16_t I2CAddressCount = 2;
    /// The available AAC port(s)
    enum class AACPort : uint32_t
    {
        AIO_A_OUT = 0,
        AIO_B_OUT = 1,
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
        AIO_A_ADC = 1,
        AIO_B_ADC = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC Ports
        None = PortNone
    };
    static const uint32_t ADCPortCount = 3;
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
        Cross = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// CAN Ports
        None = PortNone
    };
    static const uint32_t CANPortCount = 1;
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
        TIM4 = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Capture Ports
        None = PortNone
    };
    static const uint32_t CapturePortCount = 1;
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
        AIO_A_DAC = 0,
        AIO_B_DAC = 1,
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
        GPIOD1 = 0x0006,
        GPIOD2 = 0x0007,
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
        D1 = 0,
        D2 = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C Ports
        None = PortNone
    };
    static const uint32_t I2CPortCount = 2;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// NIL Ports
        None = PortNone
    };
    static const uint32_t NILPortCount = 0;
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
        AIO_A_PWM = 0,
        AIO_B_PWM = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM Ports
        None = PortNone
    };
    static const uint32_t PWMPortCount = 2;
    /// The available SPI port(s)
    enum class SPIPort : uint32_t
    {
        MEM = 0,
        AIO_A = 1,
        AIO_B = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// SPI Ports
        None = PortNone
    };
    static const uint32_t SPIPortCount = 3;
    /// The available USART port(s)
    enum class USARTPort : uint32_t
    {
        PeerMicroLink = 0,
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
