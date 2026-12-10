/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a SDUDisplay -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
///
/// $generated
///

#pragma once

#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "XCTypes/Types.h"
#include "NMEA0183Types/Types.h"
#include "HamRTime/Collections/ArrayWrapper.h"

namespace AVX3
{

        // SDUDisplay
    // Battery Charge Level Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace BatteryChargeLevelParameters
    {
        HamJet::Types::HJTypes::PercentageShortish DeadFlatIfBelowReportedSOC();
        HamJet::Types::HJTypes::PercentageShortish FlatIfBelowReportedSOC();
        HamJet::Types::HJTypes::PercentageShortish FullIfBelowReportedSOC();
        HamJet::Types::HJTypes::PercentageShortish LowIfBelowUserSOC();
        HamJet::Types::HJTypes::PercentageShortish MediumIfBelowUserSOC();
         ();
    }
    */

    namespace DisplayHMIParameters
    {
        HamJet::Types::HJTypes::LanguageCode Language();
        bool AdjustmentsMenuIsEnabled();
        bool RPMDisplayIsEnabled();
        HamJet::Types::HJTypes::FourDigitPIN SupportPIN();
         ();
        HamJet::Types::HJTypes::VesselImage VesselImage();
         ();
    }

    namespace GearboxRatiosParameters
    {
        inline constexpr auto MaximumDriveRatioCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHigh,6>& DriveRatio();
        inline constexpr auto MaximumBackflushRatioCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHigh,6>& BackflushRatio();
        inline constexpr auto MaximumAuxiliaryClutchRatioCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHigh,6>& AuxiliaryClutchRatio();
        inline constexpr auto MaximumDriveHighRatioCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHigh,6>& DriveHighRatio();
    }

}
