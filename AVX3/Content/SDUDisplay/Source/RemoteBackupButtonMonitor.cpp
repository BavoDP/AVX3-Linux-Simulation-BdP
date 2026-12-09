/// Remote Backup Button Status Reporter
/// Sends out the status of Backup buttons.
/// Sends out RemoteBackupButtonInput messages periodically and on change of Status.


// Includes
#include "RemoteBackupButtonMonitor.h"
#include "SDUDisplay.h"

#include "HJNetworkComms/NetworkService.h"
#include "GUI/MainArea/MainAreaManager.h"


using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;

const RemoteBackupButtonInput RemoteBackupButtonMonitor::_ResetValues ( ButtonState::IsNotFitted, ButtonState::IsNotFitted,
                                                                        ButtonState::IsNotFitted, ButtonState::IsNotFitted,
                                                                        ButtonState::IsNotFitted, ButtonState::IsNotFitted,
                                                                        ButtonState::IsNotFitted, ButtonState::IsNotFitted,
                                                                        ButtonState::IsNotFitted, ButtonState::IsNotFitted,
                                                                        ButtonState::IsNotFitted );

RemoteBackupButtonMonitor::RemoteBackupButtons* RemoteBackupButtonMonitor::_premoteBackupButtons = nullptr;

bool RemoteBackupButtonMonitor::_inControl = true;
RateLimitedSender RemoteBackupButtonMonitor::_statusSender;
RemoteBackupButtonInput RemoteBackupButtonMonitor::_remoteBackupButtonInput ( _ResetValues );


RemoteBackupButtonMonitor::RemoteBackupButtons* RemoteBackupButtonMonitor::RemoteBackupControlButtons()
{
    return _premoteBackupButtons;
}

void RemoteBackupButtonMonitor::ResetRemoteBackupButtonInputs()
{
    _remoteBackupButtonInput = _ResetValues;
}

void RemoteBackupButtonMonitor::HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( SDUDisplayParameters::SDUBackupIsFitted() )
    {
        bool inControl = false;

        if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
             eventFlags.LatchedSourceUpdated && inControlSet.has_value() )
        {
            if ( SDUDisplay::NodeRecordExists() && SDUDisplay::Context().LocalOperatingPositionIsFitted )
            {
                inControl = inControlSet.value().OperatingPositionMatches( SDUDisplay::Context().Local.AreaIndex,
                                                                           SDUDisplay::Context().LocalOperatingPosition.ControlStationIndex,
                                                                           SDUDisplay::Context().LocalOperatingPosition.OperatingPositionIndex );
            }
        }

        _inControl = inControl;
    }
}

void RemoteBackupButtonMonitor::HandleDisplayButtonInputsUpdated( HamJet::Models::SystemModels::AVX3::DisplayController& displayController,
                                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    auto send = false;
    // update _premoteBackupButtons based on the latest status of DisplayController
    if ( _premoteBackupButtons != nullptr )
    {
        for ( uint_fast8_t i = 0; i < _premoteBackupButtons->Capacity(); i++ )
        {
            auto& backupButton =  _premoteBackupButtons->Item( i );
            if ( backupButton.Function != RemoteBackupInputFunction::None )
            {
                switch ( backupButton.Button )
                {
                case DisplayButtonManager::Button::SoftButton0:
                case DisplayButtonManager::Button::SoftButton1:
                case DisplayButtonManager::Button::SoftButton2:
                case DisplayButtonManager::Button::SoftButton3:
                case DisplayButtonManager::Button::SoftButton4:
                    send |= backupButton.UpdateState( displayController.SoftButtonInput(
                        static_cast< uint32_t >( backupButton.Button ) ).Value( ButtonState::IsUnknown ) );
                    break;
                case DisplayButtonManager::Button::NavUpButton:
                    send |= backupButton.UpdateState( displayController.NavUpInput().Value( ButtonState::IsUnknown ) );
                    break;
                case DisplayButtonManager::Button::NavSelectButton:
                    send |= backupButton.UpdateState( displayController.NavSelectInput().Value( ButtonState::IsUnknown ) );
                    break;
                case DisplayButtonManager::Button::NavDownButton:
                    send |= backupButton.UpdateState( displayController.NavDownInput().Value( ButtonState::IsUnknown ) );
                    break;
                default:
                    break;
                }
            }
        }

        // update the State value of the local copy of RemoteBackupButton based on its Function
        for ( uint32_t i = 0; i < _premoteBackupButtons->Capacity(); i++ )
        {
            auto& button =  _premoteBackupButtons->Item( i );

            switch ( button.Function )
            {
            case RemoteBackupInputFunction::OnOffBackup:
                _remoteBackupButtonInput.OnOffAll = button.State;
                break;
            case RemoteBackupInputFunction::OnOffPortOnly:
                _remoteBackupButtonInput.OnOffPort = button.State;
                break;
            case RemoteBackupInputFunction::OnOffStbdOnly:
                _remoteBackupButtonInput.OnOffStarboard = button.State;
                break;
            case RemoteBackupInputFunction::ZeroSpeed:
                _remoteBackupButtonInput.ZeroSpeed = button.State;
                break;
            case RemoteBackupInputFunction::Idle:
                _remoteBackupButtonInput.Idle = button.State;
                break;
            case RemoteBackupInputFunction::ReverseIncrement:
                if ( !SDUDisplayParameters::VesselDisplayOrientationIsInverted() )
                {
                    _remoteBackupButtonInput.ReverseIncrement = button.State;
                }
                else
                {
                    _remoteBackupButtonInput.ReverseDecrement = button.State;
                }
                break;
            case RemoteBackupInputFunction::ReverseDecrement:
                if ( !SDUDisplayParameters::VesselDisplayOrientationIsInverted() )
                {
                    _remoteBackupButtonInput.ReverseDecrement = button.State;
                }
                else
                {
                    _remoteBackupButtonInput.ReverseIncrement = button.State;
                }
                break;
            case RemoteBackupInputFunction::SteeringIncrement:
                _remoteBackupButtonInput.SteeringIncrement = button.State;
                break;
            case RemoteBackupInputFunction::SteeringDecrement:
                _remoteBackupButtonInput.SteeringDecrement = button.State;
                break;
            case RemoteBackupInputFunction::RPMIncrement:
                _remoteBackupButtonInput.RPMIncrement = button.State;
                break;
            case RemoteBackupInputFunction::RPMDecrement:
                _remoteBackupButtonInput.RPMDecrement = button.State;
                break;

            default:
                // if the input function does not affect the ButtonInput PGN, no need to update here.
                break;
            }
        }
    }
    else
    {
        ResetRemoteBackupButtonInputs();
    }

    if ( send )
    {
        SendStatus( true );
    }
}

void RemoteBackupButtonMonitor::SetBackupButton( const RemoteBackupButtons* pbuttons )
{
    //PENDING: TODO: (AlexM): Ticket#7929 http://hamctl/trac/ticket/7929
    //  Suggest to improve _premoteBackupButtons and consider separating function and state.
    _premoteBackupButtons = const_cast<RemoteBackupButtons *>( pbuttons );
}

void RemoteBackupButtonMonitor::SendNextStatusMessage()
{
    SendStatus( false );
}

void RemoteBackupButtonMonitor::SendStatus( bool changed )
{
    if ( SDUDisplayParameters::SDUBackupIsFitted() )
    {
        if ( _statusSender.Send( &_remoteBackupButtonInput, changed ) )
        {
            // PENDING: Count success
        }
        else
        {
            // PENDING: Count failure
        }
    }
}
