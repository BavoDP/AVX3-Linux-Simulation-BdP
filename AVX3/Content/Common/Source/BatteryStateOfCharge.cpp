#include "BatteryStateOfCharge.h"
#include "Utilities.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using HamJet::Types::HJTypes::PercentageShortish;
using HamJet::Types::HJTypes::Signal;

void BatteryStateOfCharge::Init( PercentageShortish deadFlatIfBelowReportedSOC, PercentageShortish flatIfBelowReportedSOC,
                                 PercentageShortish fullIfBelowReportedSOC,
                                 PercentageShortish lowIfBelowUserSOC, PercentageShortish mediumIfBelowUserSOC )
{
    _initialisationValid = ParametersAreValid( deadFlatIfBelowReportedSOC, flatIfBelowReportedSOC,
                                               fullIfBelowReportedSOC,
                                               lowIfBelowUserSOC,
                                               mediumIfBelowUserSOC );

    if ( _initialisationValid )
    {
        // The Init method takes limits as PercentageShortish (as that is the type
        // of the parameters), but we store them as Signals as this is what we need
        // to compare them to later.
        _deadFlatIfBelowReportedSOC = Convert::TypeTo<Signal>( deadFlatIfBelowReportedSOC );
        _flatIfBelowReportedSOC = Convert::TypeTo<Signal>( flatIfBelowReportedSOC );
        _fullIfBelowReportedSOC = Convert::TypeTo<Signal>( fullIfBelowReportedSOC );
        _lowIfBelowUserSOC = Convert::TypeTo<Signal>( lowIfBelowUserSOC );
        _mediumIfBelowUserSOC = Convert::TypeTo<Signal>( mediumIfBelowUserSOC );

        _flatIfBelowUserSOC = Convert::ScaleToNominalRange( _flatIfBelowReportedSOC, _deadFlatIfBelowReportedSOC, _fullIfBelowReportedSOC );
    }
}

bool BatteryStateOfCharge::ParametersAreValid( PercentageShortish deadFlatIfBelowReportedSOC, PercentageShortish flatIfBelowReportedSOC,
                                               PercentageShortish fullIfBelowReportedSOC,
                                               PercentageShortish lowIfBelowUserSOC, PercentageShortish mediumIfBelowUserSOC )
{
    return IsInRange( deadFlatIfBelowReportedSOC ) &&
           IsValid( flatIfBelowReportedSOC ) &&
           IsInRange( fullIfBelowReportedSOC ) &&
           IsValid( lowIfBelowUserSOC ) &&
           IsInRange( mediumIfBelowUserSOC ) &&
           ( deadFlatIfBelowReportedSOC < flatIfBelowReportedSOC ) &&
           ( flatIfBelowReportedSOC < fullIfBelowReportedSOC ) &&
           ( lowIfBelowUserSOC < mediumIfBelowUserSOC );
}

BatteryStateOfCharge::QualitativeLevel BatteryStateOfCharge::StateOfChargeToLevel( HamJet::Types::HJTypes::Signal stateOfCharge )
{
    // Criteria from:
    // http://hamctl/svn/FutureProducts/Hybrid/F2195%20Aria/System%20Engineering/System%20Models%20(SYSML)/F2195%20Aria%20-%20Control%20Strategy.vsdm
    // Note that below deadFlatIfBelow is also treated as flat

    if ( !_initialisationValid )
    {
        return QualitativeLevel::Unknown;
    }

    QualitativeLevel level = QualitativeLevel::Unknown;
    if ( IsInRange( stateOfCharge ) )
    {
        if ( stateOfCharge < _flatIfBelowUserSOC )
        {
            level = QualitativeLevel::Flat;
        }
        else if ( stateOfCharge < _lowIfBelowUserSOC )
        {
            level = QualitativeLevel::Low;
        }
        else if ( stateOfCharge < _mediumIfBelowUserSOC )
        {
            level = QualitativeLevel::Medium;
        }
        else if ( stateOfCharge < _HighIfBelowUserSOC )
        {
            level = QualitativeLevel::High;
        }
        else
        {
            level = QualitativeLevel::Full;
        }
    }
    return level;
}

HJTypes::Signal BatteryStateOfCharge::StateOfChargeToUserFacing( HJTypes::Signal reportedSOC )
{
    // Criteria from:
    // http://hamctl/svn/FutureProducts/Hybrid/F2195%20Aria/System%20Engineering/System%20Models%20(SYSML)/F2195%20Aria%20-%20Control%20Strategy.vsdm
    // Note that below deadFlatIfBelow is also treated as flat, with a user facing percentage of 0

    if ( !_initialisationValid )
    {
        return Signal::Error;
    }

    // Propagate Out of Range values:
    if ( !IsInRange( reportedSOC ) )
    {
        return reportedSOC;
    }
    else
    {
        if ( reportedSOC < _deadFlatIfBelowReportedSOC )
        {
            return Signal::NominalMinimum;
        }
        else if ( reportedSOC < _fullIfBelowReportedSOC )
        {
            return Convert::ScaleTo( reportedSOC,
                                       _deadFlatIfBelowReportedSOC,
                                       static_cast<Signal>( _fullIfBelowReportedSOC - 1 ),
                                       Convert::ConstantTo<Signal>( Signal::NominalMinimum ),
                                       _HighIfBelowUserSOC );
        }
        else
        {
            return Signal::NominalMaximum;
        }
    }
}
