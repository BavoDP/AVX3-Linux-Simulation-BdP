/// The Procedure for Software Update
/// This procedure replicates the funtionality of "HJProgrammer -a"
/// See the individual operation for more details.
///

#pragma once

// Includes
#include "SupportProcedure.h"
#include "SoftwareUpdateSTM.h"
#include "HamRTime/Patterns/Functor.h"


// Types
namespace AVX3
{
    class SoftwareUpdateProcedure : public SupportProcedure
    {
    public:
        SoftwareUpdateProcedure();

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

        /// Callback handler for state machine state changed.
        ///
        void HandleSoftwareUpdateSTMStateChanged( SoftwareUpdateSTM::State state );

        /// Allowance for retries when programming a node. This is in case the
        /// node needs to be reset to put it back in a known state
        static constexpr uint_fast8_t _MaximumRetryCount = 2;

        uint32_t _totalNodesToBeProgrammed;
        uint_fast8_t _programNodeRetryCount;

        HamJet::RTE::Patterns::Functor<SoftwareUpdateProcedure, void, SoftwareUpdateSTM::State> _stageChangedCallback;
        SoftwareUpdateSTM _softwareUpdateSTM;
    };
}
