/// The Procedure for Stop System
///

#pragma once

// Includes
#include "SupportProcedure.h"

// Types
namespace AVX3
{
    class StopSystemProcedure : public SupportProcedure
    {
    public:
        StopSystemProcedure() = default;

        /// @see SupportProcedure::Start
        ///
        void Start() override;

        /// No progress reporting
        ///
        HamJet::Types::HJTypes::PercentageShort Progress() const override { return HamJet::Types::HJTypes::PercentageShort::Error; };

        /// @see SupportProcedure::Update
        ///
        void Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync ) override;
    };
}
