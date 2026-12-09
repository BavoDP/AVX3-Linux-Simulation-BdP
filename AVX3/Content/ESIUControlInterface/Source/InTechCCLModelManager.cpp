#include "InTechCCLModelManager.h"
#include "InTechSystemModel/CRC.h"
#include "ESIUControlInterface.h"
#include <optional>

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::Models::System;


void InTechCCLModelManager::HandleNewNodeRecordLoaded()
{
    if ( Exists() )
    {
        Instance().UpdateSystemModel();
    }
}

void InTechCCLModelManager::UpdateSystemModel()
{
    _model = {};
    _failedToAcquire = false;

    if ( !ESIUControlInterface::NodeRecordExists() )
    {
        return;
    }

    const auto& inTechCCLBinding = ESIUControlInterface::Binding().InTechCLL;
    for ( uint_fast8_t i = 0; i < inTechCCLBinding.ChargeControllerCount; i++ )
    {
        const auto& chargeController = inTechCCLBinding.ChargeController[i];
        const auto evccid = chargeController.ControllerIDIsFitted ? std::optional{ chargeController.ControllerID.ElectricVesselCommunicationControllerID } : std::nullopt;
        if ( !_model.AddChargeController( ISO11783Protocol::Address{ chargeController.ControllerConfiguration.Address.BaseValue() },
                                          chargeController.ControllerConfiguration.CheckCRCOnSafePlugStates,
                                          evccid ) )
        {
            // This should not be possible, this is guarded by a static_assert in ESIUControlInterface.
            _DEBUG_ASSERT_( false );
            // However we'll still follow the normal pattern and report this up to the Node for the System Constraints Exceeded Fault
            _failedToAcquire = true;
        }
    }
}

void InTechCCLModelManager::Tick()
{
    if ( Exists() )
    {
        Instance()._model.Tick();
    }
}

void InTechCCLModelManager::HandleCCLResetStarted()
{
    if ( Exists() )
    {
        Instance()._model.HandleCCLResetStarted();
    }
}

void InTechCCLModelManager::HandleExternalNetwork1Established( Network::NetworkPortReference networkReference )
{
    _networkReference = networkReference;
}

void InTechCCLModelManager::Handle( const InTechCCLProtocol::CCL_SafePlugStates& message,
                                    InTech::ChargeController& chargeController )
{
    const auto crc = InTech::CRC::HashExcludingFirstByte( message );

    if ( !chargeController.CheckCRCOnSafePlugStates() ||
         ( crc.has_value() && crc.value() == message.CCL_CRC ) )
    {
        chargeController.SafePlugStates.Set( message );
    }
    else
    {
        chargeController.SafePlugStates.Reset();
    }
}

void InTechCCLModelManager::Handle( const InTechCCLProtocol::CCL_ChargingState& message,
                                    InTech::ChargeController& chargeController )
{
    chargeController.ChargingState.Set( message );
}

void InTechCCLModelManager::Handle( const InTechCCLProtocol::CCL_EVSEChargingValues_1& message,
                                    InTech::ChargeController& chargeController )
{
    chargeController.EVSEChargingValues1.Set( message );
}

void InTechCCLModelManager::Handle( const InTechCCLProtocol::CCL_EVSEChargingValues_2& message,
                                    InTech::ChargeController& chargeController )
{
    chargeController.EVSEChargingValues2.Set( message );
}

void InTechCCLModelManager::Handle( const InTechCCLProtocol::CCL_Temperature& message,
                                    InTech::ChargeController& chargeController )
{
    chargeController.Temperature.Set( message );
}

void InTechCCLModelManager::Handle( const InTechCCLProtocol::CCL_Shutdown& message,
                                    InTech::ChargeController& chargeController )
{
    chargeController.Shutdown.Set( message );
}

