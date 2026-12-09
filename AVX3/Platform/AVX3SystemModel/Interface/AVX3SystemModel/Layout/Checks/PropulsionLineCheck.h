/// A Check perfomed on the Propulsion-Lines in the System Model.
///

#pragma once

// Includes
#include "Check.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Patterns/Functor.h"

namespace HamJet::Models::SystemModels::AVX3
{

class PropulsionLineCheck : public Check
{
public:
    /// Go and perform the given check on the Propulsion-Line at the given index.
    /// Automatically increments or resets the index as appropriate, so that repeated checking will iterate through all Propulsion-Lines.
    /// Should be called with index = 0 on the first instance.
    ///
    PropulsionLineCheck( SystemModel& systemModel, uint32_t& checkeeIndex,
                        HamJet::RTE::Patterns::IFunctor<bool, HamJet::Models::SystemModels::AVX3::PropulsionLine&>& checkFunctor );

    HamJet::Types::HJTypes::PropulsionLineLocation Location;

private:
    /// Perform a check on a Propulsion-Line
    ///
    void Check( const HamJet::Models::SystemModels::AVX3::PropulsionLine& checkee, bool result );

};

}
