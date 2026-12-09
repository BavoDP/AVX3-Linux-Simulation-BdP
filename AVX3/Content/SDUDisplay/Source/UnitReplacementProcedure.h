/// The Procedure for Replacing a Single Unit.
///

#pragma once


// Includes
#include "SupportProcedure.h"

// Types
namespace AVX3
{
    class UnitReplacementProcedure : public SupportProcedure
    {
    public:
        UnitReplacementProcedure() = default;

        /// @see SupportProcedure::Start
        ///
        void Start() override;

        /// @see SupportProcedure::Update
        ///
        void Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync ) override;

        /// @see SupportProcedure::Progress
        ///
        HamJet::Types::HJTypes::PercentageShort Progress() const override;

private:
};

}
