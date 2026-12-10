/// Other System Models use Binding Structures in Types libraries to define the mapping between Sources/Sinks and Modbus Register Addresses.
/// Eventually we may follow the same pattern, but for now we can hard-code the Binding Structures here.
/// This has been designed to be able to be used with the existing AVX3 LayoutBinder.
///
/// Note that HoldingRegisterAddress is being used here for compatibility with existing code, but in reality
/// these are really just Modbus Addresses. The Items that this Binding applies to are on multiple different Tables.
///

#pragma once

#include "HJDataUtilities/BaseTypes.h"
#include "HJTypes/Types.h"


namespace HamJet::Models::System::HJECS::Binding
{
    struct ElectricalSystemControllerBinding
    {
        enum class Fields
        {
            GlobalIndex = 0,
            ECSLiveCounter = 1,
            VersionMajor = 2,
            VersionMinor = 3,
            VersionPatch = 4,
            AVXLiveCounter = 5
        };

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ECSLiveCounter = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VersionMajor = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VersionMinor = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VersionPatch = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AVXLiveCounter = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }
    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ElectricalSystemControllerBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ElectricalSystemControllerBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;
}

/// Additionally we can define default, hard-coded Bindings here.
/// These can be used to share a fixed Binding between initial versions of the ESIU and ESCU applications.
///
namespace HamJet::Models::System::HJECS::Binding::Default
{
    constexpr Binding::ElectricalSystemControllerBinding ElectricalSystemControllerBinding
    {
        .GlobalIndex{ 0 },
        .ECSLiveCounter{ 0 },
        .VersionMajor{ 1 },
        .VersionMinor{ 2 },
        .VersionPatch{ 3 },
        .AVXLiveCounter{ 0 }
    };
}