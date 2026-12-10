/// Go To Position state machine
///

// Includes
#include "GoToPositionSTM.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HJDataUtilities/Convert.h"

#include "JetSetupSlave.h"

using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Defines & Macros

// Types

// Local Functions

// Class Implementation

namespace AVX3
{
    GoToPositionSTM::GoToPositionSTM( const JetAxis& axis, JetSetupResultCallback& resultCallback ):
        JetSetupBase( axis, resultCallback ),
        _atPosition( false )
    {
        StartMachine();
    }

    void GoToPositionSTM::StartStep( Position target )
    {
        _result = JetSetupResult::Measuring;
        _target = target;
        _atPosition = false;
        Start();
    }

    void GoToPositionSTM::CheckAtPosition( Position feedback )
    {
        if ( InRunning() )
        {
            bool atPositionNow = Abs( feedback - _target ) <= _AtPositionThreshold;

            if ( !_atPosition )
            {
                // Look to see if we are moving. If so, give ourselves some more time...
                static ChangeDetectorWithTolerance<Position> feedbackChanged( feedback, _AtPositionThreshold / 10, IsInRange );
                bool changed = false;

                // NOTE that for ChangeDetectorWithTolerance<> the last value is only updated on a change.
                // So a slow creep away from our last point will eventually result in a 'change'...
                feedbackChanged.DetectChange( changed, feedback );
                if ( changed || atPositionNow )
                {
                    // We moved!!! Or, we have reached our destination!!!
                    // Re-Free the JetAxisController from forced current control for a 'settling' period of 100 x the JetSetupSlave::TickJetSetup() tick time
                    JetSetupSlave::ApplyCurrentPulse( CurrentBipolar::NotFitted, TimeInterval::FromConstant( 1.0 ) );
                }

                _atPosition = atPositionNow;
            }
            else
            {
                if ( !atPositionNow )
                {
                    // We *were* at our target position - and now we're not :-(
                    // ABORT! Re-assert current override control now! This will ensure we don't oscillate in and out of position...
                    JetSetupSlave::ApplyCurrentPulse( 0, 0 );
                    Trace::WriteLineIf( _Trace, "%s: ABORT!", __FUNCTION__ );
                }
                // Else - Do nothing - we will use the 'settling' time to allow the Axis Controller to get as close as it can...
            }
        }
    }

    void GoToPositionSTM::CurrentTimeout()
    {
        if ( InRunning() )
        {
            if ( _atPosition )
            {
                // SUCCESS!!!
                _result = JetSetupResult::Succeed;
                At();
            }
            else
            {
                // Failed to reach position :-(
                _result = JetSetupResult::TooFarFromMiddle;
                Failed();
            }
            // Re-assert current override control now.
            JetSetupSlave::ApplyCurrentPulse( 0, 0 );
            // Ask the supervisor to stop the controller in order to gain full control of the current output.
            JetSetupSlave::MeasuringAxisSupervisor().ExitJetSetupPositionCommand();
            Trace::WriteLineIf( _Trace, "%s: %s", __FUNCTION__, _atPosition ? "SUCCESS!" : "Failed :-(" );
        }
    }


    void GoToPositionSTM::CommandToPosition()
    {
        // Free the JetAxisController from forced current control for a 'settling' period of 100 x the JetSetupSlave::TickJetSetup() tick time
        JetSetupSlave::ApplyCurrentPulse( CurrentBipolar::NotFitted, TimeInterval::FromConstant( 1.0 ) );
        // Converting from Position (-0.2 - +1.2) to Percentage (0.0 - +100.0) - therefore multiply by 100
        auto target = Convert::FractionTo<PercentageUnipolar>( _target.BaseValue() * 100LL, Position::NominalMaximum );
        JetSetupSlave::MeasuringAxisSupervisor().SetupCommandOutput( target );
        Trace::WriteLineIf( _Trace, "%s: => %u", __FUNCTION__, _target.BaseValue() );
    }

    void GoToPositionSTM::ReportResult()
    {
        Trace::WriteLineIf( _Trace, "%s: result = %u", __FUNCTION__, _result );
        _resultCallback( _result );
    }

    void GoToPositionSTM::Changed( State previous, State current ) const
    {
        ( void )previous;
        Trace::WriteLineIf( _Trace, "%s: state = 0x%04X", __FUNCTION__, current );
    }

}
