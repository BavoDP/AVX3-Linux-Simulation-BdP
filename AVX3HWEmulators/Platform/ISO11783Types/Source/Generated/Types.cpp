/// Protocol level ISO11783Types formats definition, version 5.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cpp.tmpl -o ./Source/Generated/Types.cpp -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

// Includes

#include <string.h>
#include "ISO11783Types/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::ISO11783Types {

    // Enums

    // Unique identifier for use in the NAME field in IOS11783
    const char* ToString(IndustryGroup myIndustryGroup, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myIndustryGroup)
        {
        case IndustryGroup::Global:
            return "Global";
        case IndustryGroup::OnHighway:
            return "On Highway";
        case IndustryGroup::AgricultureForestry:
            return "Agriculture Forestry";
        case IndustryGroup::Construction:
            return "Construction";
        case IndustryGroup::Marine:
            return "Marine";
        case IndustryGroup::IndustrialProcessControl:
            return "Industrial Process Control";
        case IndustryGroup::Reserved0:
            return "Reserved0";
        case IndustryGroup::Reserved1:
            return "Reserved1";
        default:
            return nullptr;
        }
    }

    IndustryGroup StringTo(const char* pinput, IndustryGroup fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Global" ) == 0)
           )
        {
            return IndustryGroup::Global;
        }
        if((strcmp(pinput, "On Highway" ) == 0)
           )
        {
            return IndustryGroup::OnHighway;
        }
        if((strcmp(pinput, "Agriculture Forestry" ) == 0)
           )
        {
            return IndustryGroup::AgricultureForestry;
        }
        if((strcmp(pinput, "Construction" ) == 0)
           )
        {
            return IndustryGroup::Construction;
        }
        if((strcmp(pinput, "Marine" ) == 0)
           )
        {
            return IndustryGroup::Marine;
        }
        if((strcmp(pinput, "Industrial Process Control" ) == 0)
           )
        {
            return IndustryGroup::IndustrialProcessControl;
        }
        if((strcmp(pinput, "Reserved0" ) == 0)
           )
        {
            return IndustryGroup::Reserved0;
        }
        if((strcmp(pinput, "Reserved1" ) == 0)
           )
        {
            return IndustryGroup::Reserved1;
        }
        return fallback;

    }

    // Provide a common NAME for a group of functions within a
    // connected network; when combined with an industry group can be correlated
    // to a common NAME, e.g. "planter" with "agricultural equipment"
    const char* ToString(DeviceClass myDeviceClass, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDeviceClass)
        {
        case DeviceClass::Reserved2000:
            return "Reserved 2000";
        case DeviceClass::SystemTools:
            return "System Tools";
        case DeviceClass::SafetySystems:
            return "Safety Systems";
        case DeviceClass::InternetworkDevice:
            return "Internetwork Device";
        case DeviceClass::PowerManagementLighting:
            return "Power Management Lighting";
        case DeviceClass::Steering:
            return "Steering";
        case DeviceClass::Propulsion:
            return "Propulsion";
        case DeviceClass::Navigation:
            return "Navigation";
        case DeviceClass::Communications:
            return "Communications";
        case DeviceClass::InstrumentationGeneral:
            return "Instrumentation General";
        case DeviceClass::HVAC:
            return "HVAC";
        case DeviceClass::DeckCargoFishing:
            return "Deck Cargo Fishing";
        default:
            return nullptr;
        }
    }

    DeviceClass StringTo(const char* pinput, DeviceClass fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Reserved 2000" ) == 0)
           )
        {
            return DeviceClass::Reserved2000;
        }
        if((strcmp(pinput, "System Tools" ) == 0)
           )
        {
            return DeviceClass::SystemTools;
        }
        if((strcmp(pinput, "Safety Systems" ) == 0)
           )
        {
            return DeviceClass::SafetySystems;
        }
        if((strcmp(pinput, "Internetwork Device" ) == 0)
           )
        {
            return DeviceClass::InternetworkDevice;
        }
        if((strcmp(pinput, "Power Management Lighting" ) == 0)
           )
        {
            return DeviceClass::PowerManagementLighting;
        }
        if((strcmp(pinput, "Steering" ) == 0)
           )
        {
            return DeviceClass::Steering;
        }
        if((strcmp(pinput, "Propulsion" ) == 0)
           )
        {
            return DeviceClass::Propulsion;
        }
        if((strcmp(pinput, "Navigation" ) == 0)
           )
        {
            return DeviceClass::Navigation;
        }
        if((strcmp(pinput, "Communications" ) == 0)
           )
        {
            return DeviceClass::Communications;
        }
        if((strcmp(pinput, "Instrumentation General" ) == 0)
           )
        {
            return DeviceClass::InstrumentationGeneral;
        }
        if((strcmp(pinput, "HVAC" ) == 0)
           )
        {
            return DeviceClass::HVAC;
        }
        if((strcmp(pinput, "Deck Cargo Fishing" ) == 0)
           )
        {
            return DeviceClass::DeckCargoFishing;
        }
        return fallback;

    }

    // When value is 0-127, it is independent of any other field.
    // When value is 128-253, definition depends on device class.
    // When combined with industry group and device class, can be
    // correlated to a common NAME for specific hardware.
    const char* ToString(Function myFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFunction)
        {
        case Function::InternetworkGateway:
            return "Internetwork Gateway";
        case Function::InternetworkRouter:
            return "Internetwork Router";
        case Function::InternetworkBridge:
            return "Internetwork Bridge";
        case Function::InternetworkRepeater:
            return "Internetwork Repeater";
        default:
            return nullptr;
        }
    }

    Function StringTo(const char* pinput, Function fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Internetwork Gateway" ) == 0)
           )
        {
            return Function::InternetworkGateway;
        }
        if((strcmp(pinput, "Internetwork Router" ) == 0)
           )
        {
            return Function::InternetworkRouter;
        }
        if((strcmp(pinput, "Internetwork Bridge" ) == 0)
           )
        {
            return Function::InternetworkBridge;
        }
        if((strcmp(pinput, "Internetwork Repeater" ) == 0)
           )
        {
            return Function::InternetworkRepeater;
        }
        return fallback;

    }

    // Indicates manufacturer of ECU for which the NAME is being
    // referenced; independent of any other NAME field
    const char* ToString(ManufacturerCode myManufacturerCode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myManufacturerCode)
        {
        case ManufacturerCode::FWMurphy:
            return "FWMurphy";
        case ManufacturerCode::HemisphereGPS:
            return "HemisphereGPS";
        case ManufacturerCode::Airmar:
            return "Airmar";
        case ManufacturerCode::Maretron:
            return "Maretron";
        case ManufacturerCode::LowranceElectronics:
            return "LowranceElectronics";
        case ManufacturerCode::MercuryMarine:
            return "MercuryMarine";
        case ManufacturerCode::NautibusElectronic:
            return "NautibusElectronic";
        case ManufacturerCode::BlueWaterData:
            return "BlueWaterData";
        case ManufacturerCode::Westerbeke:
            return "Westerbeke";
        case ManufacturerCode::OffshoreSystemsUK:
            return "OffshoreSystemsUK";
        case ManufacturerCode::Bombardier:
            return "Bombardier";
        case ManufacturerCode::CPacSystemsAB:
            return "CPacSystemsAB";
        case ManufacturerCode::XantrexTechnology:
            return "XantrexTechnology";
        case ManufacturerCode::Yanmar:
            return "Yanmar";
        case ManufacturerCode::ABVolvoVolvoPenta:
            return "ABVolvoVolvoPenta";
        case ManufacturerCode::MoritzAerospace:
            return "MoritzAerospace";
        case ManufacturerCode::BeedeElectrical:
            return "BeedeElectrical";
        case ManufacturerCode::FloscanInstrument:
            return "FloscanInstrument";
        case ManufacturerCode::JeppesenMarine:
            return "JeppesenMarine";
        case ManufacturerCode::MysticValleyCommunications:
            return "MysticValleyCommunications";
        case ManufacturerCode::ActiaCorporation:
            return "ActiaCorporation";
        case ManufacturerCode::DisenosYTechnologia:
            return "DisenosYTechnologia";
        case ManufacturerCode::DNAGroup:
            return "DNAGroup";
        case ManufacturerCode::AetnaEngineering:
            return "AetnaEngineering";
        case ManufacturerCode::EMMINetwork:
            return "EMMINetwork";
        case ManufacturerCode::ZFMarineElectronics:
            return "ZFMarineElectronics";
        case ManufacturerCode::Garmin:
            return "Garmin";
        case ManufacturerCode::YachtMonitoringSolutions:
            return "YachtMonitoringSolutions";
        case ManufacturerCode::EvinrudeBRP:
            return "EvinrudeBRP";
        case ManufacturerCode::ERide:
            return "ERide";
        case ManufacturerCode::HondaMotor:
            return "HondaMotor";
        case ManufacturerCode::HamiltonJet:
            return "HamiltonJet";
        case ManufacturerCode::Teleflex:
            return "Teleflex";
        case ManufacturerCode::Raymarine:
            return "Raymarine";
        case ManufacturerCode::Navionics:
            return "Navionics";
        case ManufacturerCode::JapanRadionCo:
            return "JapanRadionCo";
        case ManufacturerCode::NorthstarTechnologies:
            return "NorthstarTechnologies";
        case ManufacturerCode::FurunoUSA:
            return "FurunoUSA";
        case ManufacturerCode::Trimble:
            return "Trimble";
        case ManufacturerCode::Simrad:
            return "Simrad";
        case ManufacturerCode::LITTON:
            return "LITTON";
        case ManufacturerCode::KvasarAB:
            return "KvasarAB";
        case ManufacturerCode::MMP:
            return "MMP";
        case ManufacturerCode::VectorCantech:
            return "VectorCantech";
        case ManufacturerCode::SanshinIndustries:
            return "SanshinIndustries";
        case ManufacturerCode::FariaInstruments:
            return "FariaInstruments";
        default:
            return nullptr;
        }
    }

    ManufacturerCode StringTo(const char* pinput, ManufacturerCode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "HamiltonJet" ) == 0)
           )
        {
            return ManufacturerCode::HamiltonJet;
        }
        if((strcmp(pinput, "ABVolvoVolvoPenta" ) == 0)
           )
        {
            return ManufacturerCode::ABVolvoVolvoPenta;
        }
        if((strcmp(pinput, "ActiaCorporation" ) == 0)
           )
        {
            return ManufacturerCode::ActiaCorporation;
        }
        if((strcmp(pinput, "AetnaEngineering" ) == 0)
           )
        {
            return ManufacturerCode::AetnaEngineering;
        }
        if((strcmp(pinput, "Airmar" ) == 0)
           )
        {
            return ManufacturerCode::Airmar;
        }
        if((strcmp(pinput, "BeedeElectrical" ) == 0)
           )
        {
            return ManufacturerCode::BeedeElectrical;
        }
        if((strcmp(pinput, "BlueWaterData" ) == 0)
           )
        {
            return ManufacturerCode::BlueWaterData;
        }
        if((strcmp(pinput, "Bombardier" ) == 0)
           )
        {
            return ManufacturerCode::Bombardier;
        }
        if((strcmp(pinput, "CPacSystemsAB" ) == 0)
           )
        {
            return ManufacturerCode::CPacSystemsAB;
        }
        if((strcmp(pinput, "DNAGroup" ) == 0)
           )
        {
            return ManufacturerCode::DNAGroup;
        }
        if((strcmp(pinput, "DisenosYTechnologia" ) == 0)
           )
        {
            return ManufacturerCode::DisenosYTechnologia;
        }
        if((strcmp(pinput, "EMMINetwork" ) == 0)
           )
        {
            return ManufacturerCode::EMMINetwork;
        }
        if((strcmp(pinput, "ERide" ) == 0)
           )
        {
            return ManufacturerCode::ERide;
        }
        if((strcmp(pinput, "EvinrudeBRP" ) == 0)
           )
        {
            return ManufacturerCode::EvinrudeBRP;
        }
        if((strcmp(pinput, "FWMurphy" ) == 0)
           )
        {
            return ManufacturerCode::FWMurphy;
        }
        if((strcmp(pinput, "FariaInstruments" ) == 0)
           )
        {
            return ManufacturerCode::FariaInstruments;
        }
        if((strcmp(pinput, "FloscanInstrument" ) == 0)
           )
        {
            return ManufacturerCode::FloscanInstrument;
        }
        if((strcmp(pinput, "FurunoUSA" ) == 0)
           )
        {
            return ManufacturerCode::FurunoUSA;
        }
        if((strcmp(pinput, "Garmin" ) == 0)
           )
        {
            return ManufacturerCode::Garmin;
        }
        if((strcmp(pinput, "HemisphereGPS" ) == 0)
           )
        {
            return ManufacturerCode::HemisphereGPS;
        }
        if((strcmp(pinput, "HondaMotor" ) == 0)
           )
        {
            return ManufacturerCode::HondaMotor;
        }
        if((strcmp(pinput, "JapanRadionCo" ) == 0)
           )
        {
            return ManufacturerCode::JapanRadionCo;
        }
        if((strcmp(pinput, "JeppesenMarine" ) == 0)
           )
        {
            return ManufacturerCode::JeppesenMarine;
        }
        if((strcmp(pinput, "KvasarAB" ) == 0)
           )
        {
            return ManufacturerCode::KvasarAB;
        }
        if((strcmp(pinput, "LITTON" ) == 0)
           )
        {
            return ManufacturerCode::LITTON;
        }
        if((strcmp(pinput, "LowranceElectronics" ) == 0)
           )
        {
            return ManufacturerCode::LowranceElectronics;
        }
        if((strcmp(pinput, "MMP" ) == 0)
           )
        {
            return ManufacturerCode::MMP;
        }
        if((strcmp(pinput, "Maretron" ) == 0)
           )
        {
            return ManufacturerCode::Maretron;
        }
        if((strcmp(pinput, "MercuryMarine" ) == 0)
           )
        {
            return ManufacturerCode::MercuryMarine;
        }
        if((strcmp(pinput, "MoritzAerospace" ) == 0)
           )
        {
            return ManufacturerCode::MoritzAerospace;
        }
        if((strcmp(pinput, "MysticValleyCommunications" ) == 0)
           )
        {
            return ManufacturerCode::MysticValleyCommunications;
        }
        if((strcmp(pinput, "NautibusElectronic" ) == 0)
           )
        {
            return ManufacturerCode::NautibusElectronic;
        }
        if((strcmp(pinput, "Navionics" ) == 0)
           )
        {
            return ManufacturerCode::Navionics;
        }
        if((strcmp(pinput, "NorthstarTechnologies" ) == 0)
           )
        {
            return ManufacturerCode::NorthstarTechnologies;
        }
        if((strcmp(pinput, "OffshoreSystemsUK" ) == 0)
           )
        {
            return ManufacturerCode::OffshoreSystemsUK;
        }
        if((strcmp(pinput, "Raymarine" ) == 0)
           )
        {
            return ManufacturerCode::Raymarine;
        }
        if((strcmp(pinput, "SanshinIndustries" ) == 0)
           )
        {
            return ManufacturerCode::SanshinIndustries;
        }
        if((strcmp(pinput, "Simrad" ) == 0)
           )
        {
            return ManufacturerCode::Simrad;
        }
        if((strcmp(pinput, "Teleflex" ) == 0)
           )
        {
            return ManufacturerCode::Teleflex;
        }
        if((strcmp(pinput, "Trimble" ) == 0)
           )
        {
            return ManufacturerCode::Trimble;
        }
        if((strcmp(pinput, "VectorCantech" ) == 0)
           )
        {
            return ManufacturerCode::VectorCantech;
        }
        if((strcmp(pinput, "Westerbeke" ) == 0)
           )
        {
            return ManufacturerCode::Westerbeke;
        }
        if((strcmp(pinput, "XantrexTechnology" ) == 0)
           )
        {
            return ManufacturerCode::XantrexTechnology;
        }
        if((strcmp(pinput, "YachtMonitoringSolutions" ) == 0)
           )
        {
            return ManufacturerCode::YachtMonitoringSolutions;
        }
        if((strcmp(pinput, "Yanmar" ) == 0)
           )
        {
            return ManufacturerCode::Yanmar;
        }
        if((strcmp(pinput, "ZFMarineElectronics" ) == 0)
           )
        {
            return ManufacturerCode::ZFMarineElectronics;
        }
        return fallback;

    }

    // Type of acknowledgement
    const char* ToString(AcknowledgementType myAcknowledgementType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAcknowledgementType)
        {
        case AcknowledgementType::ACK:
            return "ACK";
        case AcknowledgementType::NACK:
            return "NACK";
        case AcknowledgementType::NACK_AD:
            return "NACK_AD";
        case AcknowledgementType::NACK_Busy:
            return "NACK_Busy";
        default:
            return nullptr;
        }
    }

    AcknowledgementType StringTo(const char* pinput, AcknowledgementType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "ACK" ) == 0)
           )
        {
            return AcknowledgementType::ACK;
        }
        if((strcmp(pinput, "NACK" ) == 0)
           )
        {
            return AcknowledgementType::NACK;
        }
        if((strcmp(pinput, "NACK_AD" ) == 0)
           )
        {
            return AcknowledgementType::NACK_AD;
        }
        if((strcmp(pinput, "NACK_Busy" ) == 0)
           )
        {
            return AcknowledgementType::NACK_Busy;
        }
        return fallback;

    }

    const char* ToString(GroupFunction myGroupFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGroupFunction)
        {
        case GroupFunction::ConnectionModeRequestToSend:
            return "Connection Mode Request To Send";
        case GroupFunction::ConnectionModeClearToSend:
            return "Connection Mode Clear To Send";
        case GroupFunction::EndOfMessageAcknowledgement:
            return "End Of Message Acknowledgement";
        case GroupFunction::BroadcastAnnounceMessage:
            return "Broadcast Announce Message";
        case GroupFunction::ConnectionAbort:
            return "Connection Abort";
        default:
            return nullptr;
        }
    }

    GroupFunction StringTo(const char* pinput, GroupFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Connection Mode Request To Send" ) == 0)
           )
        {
            return GroupFunction::ConnectionModeRequestToSend;
        }
        if((strcmp(pinput, "Connection Mode Clear To Send" ) == 0)
           )
        {
            return GroupFunction::ConnectionModeClearToSend;
        }
        if((strcmp(pinput, "End Of Message Acknowledgement" ) == 0)
           )
        {
            return GroupFunction::EndOfMessageAcknowledgement;
        }
        if((strcmp(pinput, "Broadcast Announce Message" ) == 0)
           )
        {
            return GroupFunction::BroadcastAnnounceMessage;
        }
        if((strcmp(pinput, "Connection Abort" ) == 0)
           )
        {
            return GroupFunction::ConnectionAbort;
        }
        return fallback;

    }


    // Other stuff

    //****************ADDRESS******************

    // ISO11783 CAN device address. Values 0-251 identify devices; 252-255 are reserved for system use.
    const char* Address::ToString(Address myAddress)
    {
        switch(myAddress.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        case Values::Null:
            return "Null";
        case Values::Global:
            return "Global";
        default:
            return nullptr;
        }
    }

    //****************DEVICE CLASS INSTANCE******************

    const char* DeviceClassInstance::ToString(DeviceClassInstance myDeviceClassInstance)
    {
        // Device Class Instance does not have any special values
        (void)myDeviceClassInstance;
        return nullptr;
    }

    //****************FUNCTION INSTANCE******************

    // Indicates specific occurrence of a function on a particular
    // device system of a network
    const char* FunctionInstance::ToString(FunctionInstance myFunctionInstance)
    {
        // Function Instance does not have any special values
        (void)myFunctionInstance;
        return nullptr;
    }

    //****************ECU INSTANCE******************

    // Indicates which of a group of ECUs associated with a given
    // function is referenced
    const char* ECUInstance::ToString(ECUInstance myECUInstance)
    {
        // ECU Instance does not have any special values
        (void)myECUInstance;
        return nullptr;
    }

    //****************SECONDS******************

    // SPN 959: Seconds
    // The seconds component of the current time of day. This should be reported as the seconds component of the current
    // time at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the seconds component of the
    // current time at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the time of day
    // (SPNs 959, 960, and 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
    // Data Range: 0 to 62.5 s (0 to 250).
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 0 to 59.75 s (0 to 239), which determines the range of this type.
    const char* Seconds::ToString(Seconds mySeconds)
    {
        switch(mySeconds.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************MINUTES******************

    // SPN 960: Minutes
    // The minutes component of the current time of day. This should be reported as the minutes component of the current time
    // at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the minutes component of the current
    // time at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the time of day (SPNs 959,
    // 960, and 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
    // Data Range: 0 to 250 min.
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 0 to 59 min, which determines the range of this type.
    const char* Minutes::ToString(Minutes myMinutes)
    {
        switch(myMinutes.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************HOURS******************

    // SPN 961: Hours
    // The hour component of the current time of day. This should be reported as the hour component of the current time at
    // UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the hour component of the current time at
    // a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if time of day (SPNs 959, 960, and
    // 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
    // Data Range: 0 to 250 h.
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 0 to 23 h, i.e. a 24-hour clock, which determines the range of this type.
    const char* Hours::ToString(Hours myHours)
    {
        switch(myHours.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************MONTH******************

    // SPN 963: Month
    // The month component of the current calendar date. This should be reported as the month component of the current date
    // at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the month component of the current
    // date at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs
    // 962, 963, and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
    // NOTE - A value of 0 for the month is null. The value 1 identifies January; 2 identifies February; etc
    // Data Range: 0 to 250 months.
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 1 to 12 (January to December), which determines the range of this type.
    const char* Month::ToString(Month myMonth)
    {
        switch(myMonth.BaseValue())
        {
        case Values::Null:
            return "Null";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************DAY OF MONTH******************

    // SPN 962: Day (renamed here to Day Of Month for additional clarity).
    // The day component of the current calendar date. This should be reported as the day component of the current date at
    // UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the day component of the current date at a
    // local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs 962, 963,
    // and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
    // NOTE - A value of 0 for the date is null. The values 1, 2, 3, and 4 are used to identify the first day of the month; 5, 6, 7,
    // and 8 identify the second day of the month; etc.
    // Data Range: 0 to 62.5 days (0 to 250).
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 0.25 to 31.75 (1 to 127), which determines the range of this type.
    // If converting from integer days, 1 to 31 (BaseT: 4 to 124).
    // 
    // Editors Note:
    // There are two ways to deal with this strange seeming resolution at the application level:
    // 1) Deal in whole integer days
    // The usual type conversion functions handle this correctly, but take care if using the base value directly.
    // A source that is converting from integer days will send BaseT: 4, 8, 12... which will be correctly converted back to 1, 2, 3...
    // 2) Deal in fractional days
    // The usual type conversions can also handle this correctly, but only if the source value is first modified to correctly represent fractional days.
    // For the first of the month: 0.25 => 00:00 to 05:59, 0.50 => 06:00 to 11:59, 0.75 => 12:00 to 17:59, 1.00 => 18:00 to 23:59.
    // e.g., given integer hour and day values:
    // int quarter_of_day = (hour / 6) + 1; // 1 to 4
    // float day_of_month = (day - 1) + (0.25f * quarter_of_day)
    // The motivation to deal in fractional days is to allow simplified handling for constrained devices, and for redundancy that allows cross-validation,
    // particularly in the case where fields are updated/cached individually and non-atomically, especially around midnight.
    // For example, seeing time=00:00 (midnight) with day=1.00 means that it's likely that a race has happened and the time and day values are not synchronised yet.
    // The application can then decide whether to discard/reconcile/retry, etc.
    // If this race condition happened where the source and/or client only dealt in integer days, it would cause the client to jump back in time by a day.
    // 
    // I couldn't find anything in the spec that says which approach should be taken, so I think this is just up to the application to decide.
    // A robust consumer would tolerate either type of sender. A source that is sending fractional days (e.g. BaseT: 5, day: 1.25) will correctly be decoded to 1.25,
    // but the usual techniques of rounding or flooring (via a conversion function or native type conversion) to integer would result in an incorrect value of 1.
    // The correct way to find the integer day from this type, regardless of the sender, is therefore to always round up.
    const char* DayOfMonth::ToString(DayOfMonth myDayOfMonth)
    {
        switch(myDayOfMonth.BaseValue())
        {
        case Values::Null:
            return "Null";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************YEAR******************

    // SPN 964: Year
    // The year component of the current calendar date. This should be reported as the year component of the current date at
    // UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the year component of the current date at
    // a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs 962, 963,
    // and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
    // NOTE - A value of 0 for the year identifies the year 1985; a value of 1 identifies 1986; etc.
    // Data Range: 1985 to 2235 (0 to 250).
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 1985 to 2235 (same as Data Range), which determines the range of this type.
    const char* Year::ToString(Year myYear)
    {
        switch(myYear.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************LOCAL MINUTE OFFSET******************

    // SPN 1601: Local minute offset
    // The minute component of the offset between the UTC time and date and a local time zone time and date. This is the
    // number of minutes to add to UTC (Universal Time Coordinate) time and date to convert to the time and date in the local
    // time zone. The Local Offset is a positive value for time zones East of the Prime Meridian to the International Date Line.
    // The Local Offset is a negative value for time zones West of the Prime Meridian to the International Date Line.
    // The Local Minute Offset is only applicable when the Time and Date parameters are reported as UTC time and date.
    // Refer to SPN 1602 for details.
    // Data Range: -125 to 125 min (0 to 250).
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: -59 to +59 min (66 to 184), which determines the range of this type.
    const char* LocalMinuteOffset::ToString(LocalMinuteOffset myLocalMinuteOffset)
    {
        switch(myLocalMinuteOffset.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************LOCAL HOUR OFFSET******************

    // SPN 1602: Local hour offset
    // The hour component of the offset between the UTC (Universal Time Coordinate) time and date and a local time zone time
    // and date. This is the number of hours to add to UTC, a.k.a. GMT, time and date to convert to the time and date in the
    // local time zone. This parameter indicates the time reference of the data reported in the Time and Date SPNs 959, 960.
    // 961, 962, 963, and 964. The Local Offset is a positive value for time zones East of the Prime Meridian to the International
    // Date Line. The Local Offset is a negative value for time zones West of the Prime Meridian to the International Date Line.
    // The Local Hour Offset is only applicable when the Time and Date parameters are reported as UTC time and date.
    // Recommended Settings:
    // Applications should not use the "Not Fitted" (0xFF) if using the Time and Date parameters due to some ambiguity of the
    // time standard for the reported time and date values. The recommended settings for the Local Hour Offset settings are:
    // If reporting the Time and Date as Local time, then Local Hour Offset must be reported as "Report Is Local Time" (0xFA).
    // If reporting the Time and Date as UTC time and Local Hour Offset is not supported or not known, then Local Hour Offset
    // must be reported as "Report Is UTC, Local Time Unknown" (0xF9).
    // If reporting the Time and Date as UTC time and Local Hour Offset is known, then Local Hour Offset must be reported as an In-Range value.
    // Data Range: -125 to 125 h (0 to 250)
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: -23 to +23 h (102 to 148), which determines the range of this type.
    const char* LocalHourOffset::ToString(LocalHourOffset myLocalHourOffset)
    {
        switch(myLocalHourOffset.BaseValue())
        {
        case Values::ReportIsUTCLocalTimeUnknown:
            return "Report Is UTC, Local Time Unknown";
        case Values::ReportIsLocalTime:
            return "Report Is Local Time";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************IDENTITY NUMBER******************

    // Necessary where the NAME is not unique (i.e. two identical
    // NAMEs on the same network)
    const char* IdentityNumber::ToString(IdentityNumber myIdentityNumber)
    {
        // Identity Number does not have any special values
        (void)myIdentityNumber;
        return nullptr;
    }



}
