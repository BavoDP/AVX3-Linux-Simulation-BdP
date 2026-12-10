#include "AVX3NodeDataStore\NodeDataManager.h"

void HamJet::Comms::NMEA2000::GroupFunction::DispatchError( GroupFunction *pfunction )
{
    ( void )pfunction;
}

void HamJet::Comms::NMEA2000::GroupFunction::DispatchSuccess( GroupFunction *pfunction )
{
    ( void )pfunction;
}

void HamJet::Comms::ISO11783::AddressClaimSTM::StateChanged( const AddressClaimSTM *psignallingClaim, State previous, State current )
{
    ( void )psignallingClaim;
    ( void )previous;
    ( void )current;
}

void HamJet::Comms::ISO11783::AddressClaimSTM::SignalEmitted( const AddressClaimSTM *psignallingAddressClaimSTM, Signal signal )
{
    ( void )psignallingAddressClaimSTM;
    ( void )signal;
}

void HamJet::Repositories::System::AVX3Node::NodeDataManager::BindingKeyUpdated( HamJet::Types::HJTypes::Key32 newBindingKey )
{
    ( void )newBindingKey;
}

HamJet::Types::AVX3Types::DesignReference HamJet::Repositories::System::AVX3Node::NodeDataManager::MapToDesignReference(
                                                                                                            HamJet::Types::HJTypes::GUID28 target )
{
    (void)target;
    return HamJet::Types::AVX3Types::DesignReference::None;
}
