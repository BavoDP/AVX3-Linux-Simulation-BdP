/// HRJUConsole-specific HMI
///

// Includes
#include "HRJUConsole.h"
#include "MembershipManager.h"
#include "AxisMonitor.h"
#include "Sounder.h"
#include "IlluminationManager.h"
#include "xJUCommon/xJUCommon.h"
#include "xJUCommon/xJUConsoleButtonMonitor.h"
#include "xJUCommon/xJUConsoleIndicatorMap.h"

#include "AVX3Population/xJUmainPopulation.h"

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Types;
using namespace HamJet::Protocols::AVX3Protocol;


namespace AVX3
{
    // Local Data

    // Class Implementation
    HRJUConsole::HRJUConsole() :
        UnboundNode()
    {
        // -----------------------------------------------------------------------------
        // Initialise Common Stuff (Calibration, Population, Input Maps, Lamps, Buttons, Axes, PowerMonitor, FaultMonitor, etc, etc)
        xJUCommon::Init();

        // -----------------------------------------------------------------------------
        // Configure the ButtonMonitor and AxisMonitor for FAST SENDING!!!
        xJUConsoleButtonMonitor::ConfigureForUnboundNode();
        AxisMonitor::ConfigureForUnboundNode();
        // HRJU assumes it ALWAYS has SK and VA Buttons - let the HRIU sort it out...
        xJUConsoleButtonMonitor::HandleParametersUpdated( xJUmainPopulation::BTNSKFitted, xJUmainPopulation::BTNVAFitted );

        // -----------------------------------------------------------------------------
        // Customize our Private Membership
        PrivateMembership* pmembership = MembershipManager::GetPrivateMembership();
        if ( pmembership != nullptr )
        {
            pmembership->SetLeaderType( AVX3Types::AppType::HRIURemoteInterfaceNode );
        }

        // Sounder is ALWAYS enabled here - HRIU knows if we're meant to make sound or not
        // If our Sounder is Not Fitted by the HWTable this call will safely have no effect.
        Sounder::HandleParametersUpdated( true );
    }


    void HRJUConsole::HandleRemoteJoystickIndication( const HamJet::Protocols::AVX3Protocol::RemoteJoystickIndication & message )
    {
        // Do this BEFORE the Illumination Level so that it gets actioned immediately...
        Indicator::EnableIndication( message.VesselIndicationIsEnabled );

        IlluminationManager::SetLevel( message.IlluminationLevel );

        xJUConsoleIndicatorMap::TakeControlAvailableIndicator().SetState( message.TakeControlIsAvailable );
        xJUConsoleIndicatorMap::InControlIndicator().SetState( message.InControlIsActive );
        xJUConsoleIndicatorMap::LockedIndicator().SetState( message.ControlIsLocked );

        xJUConsoleIndicatorMap::VirtualAnchorAvailableIndicator().SetState( message.VirtualAnchorIsAvailable );
        xJUConsoleIndicatorMap::StationKeepingAvailableIndicator().SetState( message.StationKeepingIsAvailable );
        xJUConsoleIndicatorMap::VirtualAnchorActiveIndicator().SetState( message.VirtualAnchorIsActive );
        xJUConsoleIndicatorMap::StationKeepingActiveIndicator().SetState( message.StationKeepingIsActive );
        xJUConsoleIndicatorMap::VesselIndicator().SetState( message.InControlIsActive );
        xJUConsoleIndicatorMap::TextIndicator().SetState( message.InControlIsActive );

        xJUConsoleIndicatorMap::AlarmIndicator().SetState( message.AlarmLampIsActive );
        {
            static uint8_t lastSequenceNumber = RemoteJoystickIndication::MaxSoundSequenceNumber + 1;

            if ( message.SoundSequenceNumber != lastSequenceNumber )
            {
                if ( lastSequenceNumber <= RemoteJoystickIndication::MaxSoundSequenceNumber )
                {
                    // This is not the first ever update - if it is, we don't start the Sound (we may have just plugged-in to an already
                    // running HRIU)
                    Sounder::SetSound( message.Sound );
                }
                lastSequenceNumber = message.SoundSequenceNumber;
            }
        }
    }


    // Implementation of xJUCommon:
    bool xJUCommon::NodeRecordVersionFaultIsPresent()
    {
        return HRJUConsole::NodeRecordVersionFaultIsPresent();
    }

    bool xJUCommon::NodeRecordContentFaultIsPresent()
    {
        return HRJUConsole::NodeRecordContentFaultIsPresent();
    }

    bool xJUCommon::SourceFunctionalityFaultIsPresent()
    {
        /// HRJU doesn't have any sources
        return false;
    }

    bool xJUCommon::SystemConstraintsExceeded()
    {
        return HRJUConsole::SystemConstraintsExceeded();
    }

}
// namespace AVX3
