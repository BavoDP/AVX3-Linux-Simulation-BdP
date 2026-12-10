/// Go To Position state machine
/// This state machine is designed to move the jet axis to a specific position.
///

#pragma once

// Includes
#include "Generated/BaseGoToPositionSTM.h"

#include "JetSetupBase.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"


// Defines


// Types

namespace AVX3
{

    /// A supervisor for a position control loop that controls hydraulics.
    ///
    class GoToPositionSTM : public BaseGoToPositionSTM, JetSetupBase
    {
    public:

        /// See constructor for JetSetupBase
        ///
        GoToPositionSTM( const HamJet::Types::HJTypes::JetAxis& axis, JetSetupResultCallback& resultCallback );
        
        /// Start the state machine with the given configuration.
        ///
        void StartStep( HamJet::Types::HJTypes::Position target );

        /// Report step result to the parent.
        ///
        void ReportResult() final;

        /// Check the feedback from the Jet Axis Supervisor (PV) against our desired target (SP)
        void CheckAtPosition( HamJet::Types::HJTypes::Position feedback );
        /// Called when we should give up (the Jet Axis has not moved for a while)
        void CurrentTimeout();

        /// Go to the position.
        ///
        void CommandToPosition() final;

    private:
        /// True to turn debug/trace messages on.
        static const bool _Trace = false;

        static constexpr auto _AtPositionThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Ratio>( 0.1 );

        /// The commanded output target position.
        HamJet::Types::HJTypes::Position _target;

        bool _atPosition;
        
        /// Notify of state machine changes - required by our standard state machine implementation.
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        void Emit( Signal signal ) const override { ( void )signal; };
    };
}
