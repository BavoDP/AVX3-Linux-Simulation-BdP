/// Output Monitor Manager
///
/// Static class for monitoring output channels
///

// Includes

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJHAL/HAL.h"

#include "OutputMonitorManager.h"
#include "PropulsionControlParameters.h"
#include "PerformanceMonitor.h"
#include "Utilities.h"
#include "HJDataUtilities/Convert.h"


using AVX3::OutputMonitorManager;

using namespace AVX3;

using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
 OutputMonitor  OutputMonitorManager::_driveOutputMonitor;
 OutputMonitor  OutputMonitorManager::_neutralOutputMonitor;
 OutputMonitor  OutputMonitorManager::_backflushOutputMonitor;

// Constant data

// Local Functions

// Class Implementation

void OutputMonitorManager::Init( HWMap::ADCChannel driveOutputMonitor,
                                 ResistanceSuperLow driveOutputShunt,
                                 HWMap::OutputPin driveEnablePin,
                                 HWMap::ADCChannel neutralOutputMonitor,
                                 ResistanceSuperLow neutralOutputShunt,
                                 HWMap::OutputPin neutralEnablePin,
                                 HWMap::ADCChannel backflushOutputMonitor,
                                 ResistanceSuperLow backflushOutputShunt,
                                 HWMap::OutputPin backflushEnablePin )
{
    _driveOutputMonitor.SetHardware( driveOutputMonitor, driveOutputShunt, driveEnablePin );
    _neutralOutputMonitor.SetHardware( neutralOutputMonitor, neutralOutputShunt, neutralEnablePin );
    _backflushOutputMonitor.SetHardware( backflushOutputMonitor, backflushOutputShunt, backflushEnablePin );
}

void OutputMonitorManager::HandleNewParametersLoaded()
{
    _driveOutputMonitor.Reset();
    _neutralOutputMonitor.Reset();
    _backflushOutputMonitor.Reset();

    _driveOutputMonitor.SetThreshold( PropulsionControlParameters::GearboxDriveEngagedThreshold() );
    _neutralOutputMonitor.SetThreshold( PropulsionControlParameters::GearboxNeutralEngagedThreshold() );
    _backflushOutputMonitor.SetThreshold( PropulsionControlParameters::GearboxBackflushEngagedThreshold() );

    _monitors.Clear();

    // Note - it is possible that the same output function
    // is used for multiple output channels (e.g. DriveSolenoidOutput could be mapped to DriveOutput and BackflushOutput).
    // Although this might not make much sense from an applications point of view,
    // we fully support it here.
    _monitors.Add( { PropulsionControlParameters::GearboxDriveOutputFunction(), &_driveOutputMonitor } );
    _monitors.Add( { PropulsionControlParameters::GearboxNeutralOutputFunction(), &_neutralOutputMonitor } );
    _monitors.Add( { PropulsionControlParameters::GearboxBackflushOutputFunction(), &_backflushOutputMonitor } );
}

void OutputMonitorManager::Tick()
{
    // We spread the polling of output monitors as the ISL28023 reads are liable to fail
    // when they conflict with other operations on the I2C bus.
    // Ref http://hamctl/trac/ticket/6599
    // So we cycle as follows (one step on each call=100ms)
    // skip->CheckDrive->skip->CheckNeutral->skip->CheckBackflush->skip->CheckDrive....
    // We leave it up to the user to decide whether or not we should actually check the output
    // (e.g. based on Mux state and any other criteria such as being fully in gear) via the Pause mechanism.
    //
    static uint_fast8_t checkOutputTickCount = 0;
    switch ( checkOutputTickCount++ )
    {
        case 0:
        case 2:
        case 4:
            // Skip this cycle
            break;
        case 1:
            _driveOutputMonitor.CheckOutput();
            break;
        case 3:
            _neutralOutputMonitor.CheckOutput();
            break;
        case 5:
            _backflushOutputMonitor.CheckOutput();
            break;
        default:
            // This counts as a 'skip', so we'll check drive output next ...
            checkOutputTickCount = 1;
            break;
    }
}

void OutputMonitorManager::ResetAndPause( OutputFunction outputFunction )
{
    for ( auto& item : _monitors )
    {
        if ( item.Item1 == outputFunction )
        {
            auto& monitor = *(item.Item2);
            monitor.Reset();
            monitor.SetPaused( true );
        }
    }
}

void OutputMonitorManager::SetIsPaused( OutputFunction outputFunction, bool isPaused )
{
    for ( auto& item : _monitors )
    {
        if ( item.Item1 == outputFunction )
        {
            auto& monitor = *(item.Item2);
            monitor.SetPaused( isPaused );
        }
    }
}

Discrete OutputMonitorManager::HasFault( OutputFunction outputFunction )
{
    bool anyFitted = false;
    for ( auto& item : _monitors )
    {
        if ( item.Item1 == outputFunction )
        {
            auto& monitor = *(item.Item2);
            if ( monitor.HasFault() )
            {
                // Return On (= HasFault) if any of the matching monitors have a fault
                return Discrete::On;
            }
            anyFitted = true;
        }
    }
    // Return Off (= !HasFault) if we found any matching monitors, otherwise NotFitted
    return anyFitted ? Discrete::Off : Discrete::NotFitted;
}

