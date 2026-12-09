/// The Procedure for backing up Unit Replacement Data
///

#pragma once

// Includes
#include "SupportProcedure.h"

// Types
namespace AVX3
{
    class UnitReplacementDataBackupProcedure : public SupportProcedure
    {
    public:
        UnitReplacementDataBackupProcedure() = default;

        /// @see SupportProcedure::Start
        ///
        void Start() override;

        /// @see SupportProcedure::Progress
        ///
        HamJet::Types::HJTypes::PercentageShort Progress() const override;

        /// @see SupportProcedure::Update
        ///
        void Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync ) override;
    };
}
