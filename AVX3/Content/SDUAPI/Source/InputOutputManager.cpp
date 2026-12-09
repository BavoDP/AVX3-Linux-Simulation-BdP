/// A static class that controls (for now, only some of) the I/O Functions of the SDU API.
/// This includes for now only a single Digital In channel.
/// The behaviour of this class is only activated if the API is set up to provide a VesselIOExpander,
/// and NOT if the API is set up as an AutopilotInterface, because the Digital In channel it uses
/// clashes with the Autopilot implementation.
///

#include "InputOutputManager.h"
#include "OperatingConditionManager.h"
#include "SDUAPIParameters.h"
#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Drivers;

using HamJet::Protocols::AVX3Protocol::VesselExtendedDigitalInput;
using HamJet::Types::HJTypes::Discrete;

// Slow-rate and Burst on change (burst of 3)
BurstOnChangeSender InputOutputManager::_digitalInputSender( 100, 1000, 3 );
HamJet::RTE::Utilities::ChangeDetector<VesselExtendedDigitalInput> InputOutputManager::_digitalInput;

void InputOutputManager::Tick()
{
    if ( !OperatingConditionManager::IsOperational() ||
         !SDUAPIParameters::IsProvidingExtendedVesselIO() )
    {
        // Don't send these PGs if not Operational: The VCU won't handle them even if we do, if it's not Operational or it doesn't trust us.
        // Also, don't send anything if not configured to: We don't want to add more PGs on the bus than we actually need.
        // Vessel IO Expanders are only created for the actually present Providers, we don't need to send "NotFitted" to keep the Model happy.
        return;
    }

    VesselExtendedDigitalInput message{};

    // Only a single input for now. Note that this pin will also be read by the AutopilotManager,
    // however a Node Record Content checks prevents both features from being enabled simultaneously.
    if ( bool reading = false;
         HAL::ReadPin( HWMap::InputAP_ON, reading, true ) )
    {
        message.InputIsActive = reading ? Discrete::On : Discrete::Off;
    }
    else
    {
        message.InputIsActive = Discrete::Error;
    }

    bool changed = false;
    _digitalInput.DetectChange( changed, message );
    _digitalInputSender.SendAsRequired( &message, changed );
}

