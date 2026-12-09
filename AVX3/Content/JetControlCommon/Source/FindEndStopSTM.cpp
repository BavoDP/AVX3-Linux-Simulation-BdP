/// Find End Stop STM
///

// Includes
#include "FindEndStopSTM.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"

#include "JetSetupSlave.h"

using namespace HamJet::RTE::Diagnostics;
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
    FindEndStopSTM::FindEndStopSTM( const JetAxis& axis, JetSetupResultCallback& resultCallback ) :
        JetSetupBase( axis, resultCallback ),
        _current( CurrentBipolar::Error ),
        _pulseTime( TimeInterval::Error )
    {
        StartMachine();
    }

    void FindEndStopSTM::Changed( State previous, State current ) const
    {
        ( void )previous;
        Trace::WriteLineIf( _Trace, "%s: state = 0x%04X", __FUNCTION__, current );
    }

    void FindEndStopSTM::StartStep( CurrentBipolar startingCurrent,
                                 TimeInterval pulseTime )
    {
        _current = startingCurrent;
        _pulseTime = pulseTime;

        // Assume succeed...
        _result = JetSetupResult::Succeed;

        Start();
    }

    void FindEndStopSTM::ApplyCurrentPulse()
    {
        JetSetupSlave::ApplyCurrentPulse( _current, _pulseTime );
    }

    void FindEndStopSTM::ReportResult()
    {
        Trace::WriteLineIf( _Trace, "%s: result = %u", __FUNCTION__, _result );
        _resultCallback( _result );
    }
}
