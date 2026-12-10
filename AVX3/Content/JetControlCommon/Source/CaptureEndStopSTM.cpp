/// Find End Stop STM
///

// Includes
#include "CaptureEndStopSTM.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"
#include "AVX3Protocol/Protocol.h"

#include "JetSetupSlave.h"
#include "JetControlMeasurements.h"

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Protocols::AVX3Protocol;


// Defines & Macros

// Types

// Local Functions

// Class Implementation

namespace AVX3
{
    CaptureEndStopSTM::CaptureEndStopSTM( const JetAxis& axis, JetSetupResultCallback& resultCallback ) :
        JetSetupBase( axis, resultCallback ),
        _current( CurrentBipolar::Error ),
        _pulseTime( Convert::IntegerTo<TimeInterval>( _HoldingTimeInSeconds ) ),
        _captureCallback(this, &CaptureEndStopSTM::CaptureEndStop ),
        _captureTimer( _captureCallback ),
        _capturedEndStopHigh( Ratio::Error ),
        _capturedEndStopLow( Ratio::Error )
    {
        StartMachine();
    }

    void CaptureEndStopSTM::Changed( State previous, State current ) const
    {
        ( void )previous;
        Trace::WriteLineIf( _Trace, "%s: state = 0x%04X", __FUNCTION__, current );
    }

    void CaptureEndStopSTM::StartStep( CurrentBipolar holding )
    {
        _current = holding;

        Start();
    }

    void CaptureEndStopSTM::ApplyEndStopCurrentPulse()
    {
        JetSetupSlave::ApplyCurrentPulse( _current, _pulseTime );
    }

    void CaptureEndStopSTM::StartCaptureTimer()
    {
        Trace::WriteLineIf( _Trace, "%s: %u ms", __FUNCTION__,  _CaptureTimeInMilliseconds );
        _captureTimer.StartOneShot( _CaptureTimeInMilliseconds );
    }

    void CaptureEndStopSTM::ResetMeasuredValues()
    {
        _capturedEndStopHigh = Ratio::Error;
        _capturedEndStopLow = Ratio::Error;
    }

    void CaptureEndStopSTM::ReportResult()
    {
        Trace::WriteLineIf( _Trace, "%s: result = %u", __FUNCTION__, _result );
        _resultCallback( _result );
    }

    void CaptureEndStopSTM::CaptureEndStop()
    {
        // NOTE: Inversion (if required) is handled at the point the Constant Current Drivers themselves are set...

        Ratio& measuredEndStop = _current > 0 ? _capturedEndStopHigh : _capturedEndStopLow;

        // Capture hard stop.
        measuredEndStop = JetSetupSlave::JetAxisSensorValue();
        _result = ( IsInRange( measuredEndStop ) ? JetSetupResult::Succeed : JetSetupResult::InvalidMeasurement );

        if ( _result == JetSetupResult::Succeed )
        {
            Trace::WriteLineIf( _Trace, "%s: %.1f %.1f", __FUNCTION__,
                                Convert::ToFloat( _capturedEndStopLow ) * 100.0,
                                Convert::ToFloat( _capturedEndStopHigh ) * 100.0 );

            // Done measuring both ends.
            if ( IsInRange( _capturedEndStopHigh ) && IsInRange( _capturedEndStopLow ) )
            {
                // A long time ago in a code-base far, far away...
                //
                // The saved end-stops used to be the soft end-stops (2% reduced range from both ends of sensor feedback) and
                // the mid position (zero-speed or dead-ahead) was managed by the Jet Axis Controller.
                // Outputs of +/-100% were mapped to the soft end-stops and 0% was mapped to the mid position.
                // This was since changed to saving the hard end-stops and having linear Output control of the Jet Axis - which hence
                // moved soft end-stops and mid points.

                Ratio highPoint;
                Ratio lowPoint;
                Ratio midPoint;

                if ( _axis == JetAxis::Reverse )
                {
                    highPoint = JetControlMeasurements::ReverseHighPoint();
                    lowPoint = JetControlMeasurements::ReverseLowPoint();
                    midPoint = JetControlMeasurements::ReverseCentre();
                }
                else
                {
                    highPoint = JetControlMeasurements::SteeringHighPoint();
                    lowPoint = JetControlMeasurements::SteeringLowPoint();
                    midPoint = JetControlMeasurements::SteeringCentre();
                }

                if ( IsInRange( highPoint ) && IsInRange( lowPoint ) && IsInRange( midPoint ) )
                {
                    // Recalculate the mid point so that it sits at the same ratio of the new axis span, only if we
                    // have in range old span and old centre.

                    // Calculate the old mid point ratio as a percentage/ratio of the old span.
                    Ratio oldSpan = highPoint - lowPoint;
                    Ratio newSpan = _capturedEndStopHigh - _capturedEndStopLow;

                    // Calculate the new mid point.
                    midPoint = ( ( newSpan * ( midPoint - lowPoint ) ) / oldSpan ) + _capturedEndStopLow;
                }
                else
                {
                    Trace::WriteLine( "%s: Current EndStops and/or Centre is not in range LowPoint=%u, Centre=%u, HighPoint=%u ",
                                      __FUNCTION__, highPoint.BaseValue(),
                                      midPoint.BaseValue(), lowPoint.BaseValue() );

                    if ( midPoint <= lowPoint )
                    {
                        HamJet::RTE::Math::Average<Ratio, Ratio::BaseT, 2, uint32_t> average;
                        average.Add( lowPoint, HamJet::Types::IsInRange );
                        average.Add( highPoint, HamJet::Types::IsInRange );

                        midPoint = average.Value();
                    }
                }

                // Apply the measured values...
                JetSetupAxisMeasurements newValues {
                                                       _axis,
                                                       _axis == JetAxis::Reverse ? JetControlMeasurements::ReversePlusIdeadband()
                                                                                 : JetControlMeasurements::SteeringPlusIdeadband(),
                                                       _axis == JetAxis::Reverse ? JetControlMeasurements::ReverseMinusIdeadband()
                                                                                 : JetControlMeasurements::SteeringMinusIdeadband(),
                                                       _capturedEndStopLow,
                                                       midPoint,
                                                       _capturedEndStopHigh,
                                                   };
                JetControlMeasurements::SaveJetSetupAxisMeasurements( newValues );
            }
        }
        else
        {
            Failed();
        }
    }

}
