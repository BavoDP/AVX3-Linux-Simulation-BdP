/// The Procedure for System Recovery
///

#pragma once

// Includes
#include "SupportProcedure.h"

// Types
namespace AVX3
{
    class SystemRecoveryProcedure : public SupportProcedure
    {
    public:
        SystemRecoveryProcedure() = default;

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
