/// Measure I Dead-band state machine
///

// Includes
#include "MeasureIDeadbandSTM.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "JetSetupBase.h"
#include "JetSetupMaster.h"

#include "HJDataUtilities/Convert.h"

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
    MeasureIDeadbandSTM::MeasureIDeadbandSTM( JetAxis& axis, JetSetupResultCallback& resultCallback ):
        JetSetupBase( axis, resultCallback ),
        _midPosition( Ratio::Error ),
        _measuredIDeadbandMinus( CurrentBipolar::Error ),
        _measuredIDeadbandPlus( CurrentBipolar::Error ),
        _searchingIDeadbandMinus( CurrentBipolar::Error ),
        _searchingIDeadbandPlus( CurrentBipolar::Error ),
        _searchingSetpSizeMinus( CurrentBipolar::Error ),
        _searchingSetpSizePlus( CurrentBipolar::Error ),
        _nodeAApplySucceed( false ),
        _nodeBApplySucceed( false )
    {
        StartMachine();
    }

    void MeasureIDeadbandSTM::StartMeasurement( CurrentBipolar minus, CurrentBipolar plus, Ratio midPosition )
    {
        _measuredIDeadbandMinus = CurrentBipolar::Error;
        _measuredIDeadbandPlus = CurrentBipolar::Error;

        _midPosition = midPosition;

        // The first current is base + step! so this starts at searchingIDeadband + step mA
        _searchingIDeadbandMinus = minus;
        _searchingIDeadbandPlus = plus;
        _searchingSetpSizeMinus = Convert::FloatTo<CurrentBipolar>( -1.0f * _IDeadbandStepSize );
        _searchingSetpSizePlus = Convert::FloatTo<CurrentBipolar>( _IDeadbandStepSize );

        Start();
    }

    void MeasureIDeadbandSTM::ReportResult()
    {
        _resultCallback( _result );
    }

    void MeasureIDeadbandSTM::StartFindMovementMinus()
    {
        if ( !JetSetupMaster::CommandJetSetup( JetSetupStep::FindMovement, _searchingIDeadbandMinus + _searchingSetpSizeMinus, _searchingSetpSizeMinus ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureIDeadbandSTM::StartFindMovementPlus()
    {
        if ( !JetSetupMaster::CommandJetSetup( JetSetupStep::FindMovement, _searchingIDeadbandPlus + _searchingSetpSizePlus, _searchingSetpSizePlus ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureIDeadbandSTM::StartReturnToMiddle()
    {
        if ( !JetSetupMaster::CommandJetSetup( _midPosition ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    bool MeasureIDeadbandSTM::NeedToMeasureIDeadbandMinus()
    {
        return !IsInRange( _measuredIDeadbandMinus );
    }

    bool MeasureIDeadbandSTM::NeedToMeasureIDeadbandPlus()
    {
        return !IsInRange( _measuredIDeadbandPlus );
    }

    void MeasureIDeadbandSTM::ApplyIDeadbands()
    {
        _nodeAApplySucceed = false;
        _nodeBApplySucceed = false;

        JetSetupMaster::CommandJetAxisMeasurements( ( HJTypes::Current )( uint16_t )( -1 * _measuredIDeadbandMinus ),
                                                    ( HJTypes::Current )( uint16_t )_measuredIDeadbandPlus );
    }

    void MeasureIDeadbandSTM::NodeAApplySucceed()
    {
        _nodeAApplySucceed = true;
        Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );

        if ( _nodeBApplySucceed )
        {
            // Both nodes applied OK.
            ProcedureSucceed();
        }
    }

    void MeasureIDeadbandSTM::NodeBApplySucceed()
    {
        _nodeBApplySucceed = true;
        Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
        if ( _nodeAApplySucceed )
        {
            // Both nodes applied OK.
            ProcedureSucceed();
        }
    }

    void MeasureIDeadbandSTM::HandleFindMovementResult( JetSetupResult result, CurrentBipolar current )
    {
        _result = result;
        if ( result == JetSetupResult::Succeed )
        {
            // Finding Minus Movement Current.
            if ( GetState() == State::FindMovementMinus && current < 0 )
            {
                if ( _searchingSetpSizeMinus >= Convert::FloatTo<CurrentBipolar>( -1.0f * _MinimumCurrentStepSize ) )
                {
                    _measuredIDeadbandMinus = current;
                    Trace::WriteLineIf( _Trace, "Found IDeadband Minus = %.3f A", Convert::ToFloat( current ) );
                }
                else
                {
                    // Step back
                    _searchingIDeadbandMinus = current - _searchingSetpSizeMinus;

                    // Half the step size
                    _searchingSetpSizeMinus = _searchingSetpSizeMinus / 2;

                    Trace::WriteLineIf( _Trace, "Minus Step back = %.3f A step = %.3f A", Convert::ToFloat( _searchingIDeadbandMinus ), Convert::ToFloat( _searchingSetpSizeMinus ) );
                }
            }
            // Finding Plus Movement Current.
            else if ( GetState() == State::FindMovementPlus && current > 0 )
            {
                if ( _searchingSetpSizePlus <= Convert::FloatTo<CurrentBipolar>( _MinimumCurrentStepSize ) )
                {
                    _measuredIDeadbandPlus = current;
                    Trace::WriteLineIf( _Trace, "Found IDeadband Plus = %.3f A", Convert::ToFloat( current ) );
                }
                else
                {
                    // Step back
                    _searchingIDeadbandPlus = current - _searchingSetpSizePlus;

                    // Half the step size
                    _searchingSetpSizePlus = _searchingSetpSizePlus / 2;

                    Trace::WriteLineIf( _Trace, "Plus Step back = %.3f A step = %.3f A", Convert::ToFloat( _searchingIDeadbandPlus ), Convert::ToFloat( _searchingSetpSizePlus ) );
                }
            }
            else
            {
                // Not handled.
            }

            if ( !NeedToMeasureIDeadbandMinus() && !NeedToMeasureIDeadbandPlus() )
            {
                // Both directions are measured.
                BothDirectionsMeasured();
            }
            else
            {
                StepSucceed();
            }
        }
        else if ( result == JetSetupResult::TooFarFromMiddle )
        {
            TooFarFromMiddle();
        }
        else
        {
            Failed();
        }
    }

    void MeasureIDeadbandSTM::HandleGoToPositionResult( JetSetupResult result )
    {
        _result = result;
        if ( result == JetSetupResult::Succeed )
        {
            // Only use GoToPosition as a means to ReturnToMiddle
            AtMiddle();
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Failed :-(", __FUNCTION__ );
            Failed();
        }
    }

    void MeasureIDeadbandSTM::FailCommanding()
    {
        _result = JetSetupResult::FailedCommanding;
        Failed();
    }

    void MeasureIDeadbandSTM::Changed( State previous, State current ) const
    {
        Trace::WriteLineIf( _Trace, "%s: state = 0x%04X", __FUNCTION__, current );
    }

}
