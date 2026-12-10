/// Functions used internally to the Code-Gen InTechErrorCheckers implementation.
///

#pragma once

#include <algorithm>
#include "InTechCCLModelManager.h"
#include "InTechCCLTypes/Types.h"
#include "Cyclers.h"
#include "HamRTime/Collections/Span.h"

namespace AVX3::InTechErrors
{
    // The code-gen'd implementation for checking InTech errors depends on having a set of functions/overloads satisfying the following:
    // 1) A function to Find the relevant component, based on the Cycler type, for each Cycler
    // 2) An overload set of ContainsAny functions, one per Flag type

    // 1) Find functions to direct the Cycler type to the correct component:
    const HamJet::Models::System::InTech::ChargeController* Find( const ShoreChargingInletCycler& cycler )
    {
        if ( !HamJet::Types::IsValid( cycler.Scope() ) )
        {
            return nullptr;
        }
        auto& systemModel = InTechCCLModelManager::Instance().SystemModel();
        // The InTech CCL System Model does not contain the Scope, so we have to just assume it's correct here.
        return systemModel.ChargeControllers().ItemIfExists( cycler.Inlet() );
    }

    // 2) ContainsAny functions
    // In this case, we actually check Error Numbers, not Flags, to direct a single Error Number, or a span of Error Numbers to the correct accessor function.
    // Error Numbers are not a Flags type, but we can write functions here and let generated code use them in basically the same way.
    bool ContainsAny( const HamJet::Models::System::InTech::ChargeController& chargeController,
                      HamJet::Types::InTechCCLTypes::CCLErrorNumber errorNumber )
    {
        if ( !chargeController.Shutdown.IsFunctional() )
        {
            return false;
        }
        return chargeController.Shutdown.Value().CCL_ErrorNumber == errorNumber;
    }

    bool ContainsAny( const HamJet::Models::System::InTech::ChargeController& chargeController,
                      HamJet::RTE::Collections::Span<const HamJet::Types::InTechCCLTypes::CCLErrorNumber*> errorNumbers )
    {
        if ( !chargeController.Shutdown.IsFunctional() )
        {
            return false;
        }
        const auto errorNumber = chargeController.Shutdown.Value().CCL_ErrorNumber;
        return std::any_of( errorNumbers.begin(), errorNumbers.end(),
                            [errorNumber]( HamJet::Types::InTechCCLTypes::CCLErrorNumber candidate )
                            {
                                return errorNumber == candidate;
                            } );
    }

    bool ContainsAny( const HamJet::Models::System::InTech::ChargeController& chargeController,
                      HamJet::Types::InTechCCLTypes::EVSEStatus status )
    {
        if ( !chargeController.Shutdown.IsFunctional() )
        {
            return false;
        }
        return chargeController.Shutdown.Value().EVSE_StatusCode == status;
    }

    bool ContainsAny( const HamJet::Models::System::InTech::ChargeController& chargeController,
                      HamJet::RTE::Collections::Span<const HamJet::Types::InTechCCLTypes::EVSEStatus*> statusCodes )
    {
        if ( !chargeController.Shutdown.IsFunctional() )
        {
            return false;
        }
        const auto statusCode = chargeController.Shutdown.Value().EVSE_StatusCode;
        return std::any_of( statusCodes.begin(), statusCodes.end(),
                            [statusCode]( HamJet::Types::InTechCCLTypes::EVSEStatus candidate )
                            {
                                return statusCode == candidate;
                            } );
    }

    // We need this to allow the overloads to work properly: An overload set that takes Span<const T1*> or Span<const T2*>,
    // is not sufficiently disambiguated when passing in an array of T1, because a conversion to Span is required.
    // Without the overload set the conversion is performed automatically, but you can't do both.
    //
    template<typename T, uint32_t N>
    bool ContainsAny( const HamJet::Models::System::InTech::ChargeController& chargeController,
                      const T (&values)[N] )
    {
        return ContainsAny( chargeController, HamJet::RTE::Collections::Span<const T*>( values ) );
    }
}
