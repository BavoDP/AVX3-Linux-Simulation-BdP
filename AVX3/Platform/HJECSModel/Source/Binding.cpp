#include "HJECSModel/Binding.h"
#include "HJTypes/Types.h"

using namespace HamJet::Types;

namespace HamJet::Models::System::HJECS::Binding
{
    template<>
    const HJTypes::ExternalElectricalSystemFunctionIndex* ElectricalSystemControllerBinding::GetField<HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HJTypes::HoldingRegisterAddress* ElectricalSystemControllerBinding::GetField<HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::ECSLiveCounter:
                return &ECSLiveCounter;
            case Fields::VersionMajor:
                return &VersionMajor;
            case Fields::VersionMinor:
                return &VersionMinor;
            case Fields::VersionPatch:
                return &VersionPatch;
            case Fields::AVXLiveCounter:
                return &AVXLiveCounter;
            default:
                return nullptr;
        }
    }
}