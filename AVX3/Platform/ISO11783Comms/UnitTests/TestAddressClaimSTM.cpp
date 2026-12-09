/// Tests the SAEJ1939 AddressClaim state-machine implementation.
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "ISO11783Protocol/ProtocolDefinitions.h"

#include "ISO11783Comms/PDU.h"
#include "ISO11783Comms/AddressClaimSTM.h"

#include "HJDataLinkComms/CANFramePool.h"

#include "Dummies/ISO11783CommsFunctionTriggerStubs.h"

using namespace HamJet::Comms;
using namespace HamJet::Types;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Protocols::ISO11783Protocol;

class TestAddressClaimSTM : public testing::Test
{
public:
    TestAddressClaimSTM() :
        _pgBroadcastFunctor( this, &TestAddressClaimSTM::DummyBroadcastPG )
    {
        _gotAddress = false;
        _claimedAddress = Address::AddressNull;

        ISO11783CommsFunctionTriggerStubs::pClaimedAddressCallback = []( Address address )
        {
            _gotAddress = true;
            _claimedAddress = address;
        };

        ISO11783CommsFunctionTriggerStubs::pLostAddressCallback = []()
        {
            _gotAddress = false;
            _claimedAddress = Address::AddressNull;
        };
    }

    bool SpinUntil( ISO11783::AddressClaimSTM* pclaimStateMachine, bool& flag, uint32_t timeout )
    {
        for ( uint32_t i = 0; i < timeout && !flag; i++ )
        {
            (void)pclaimStateMachine;
            pclaimStateMachine->CheckExpiry();
            HamJet::RTE::Timing::MockSystemTick::Tick();
        }
        return flag;
    }

    void SendRivalClaim( ISO11783::AddressClaimNameData nameData )
    {
        AddressClaimed msg;
        nameData.FillInClaim( msg, true );
        _pclaimUnderTest->Handle( msg, _attemptAddress );
    }

    // Spanners to throw into the machine when it sends an address claim
    void LetWin()
    {
        SendRivalClaim( NameDataHigher );
    }

    void MakeLose()
    {
        SendRivalClaim( NameDataLower );
    }

    void ShowMirror()
    {
        SendRivalClaim( NameDataTest );
    }

    // Test-case scenario constants:
    static const Address LastAddress = Address::AddressLast;
    static const Address FirstAddress = Address::AddressFirst;
    static inline const ISO11783::AddressClaimNameData NameDataTest{ HJTypes::GUID28( 10 ), 0, 1, ISO11783::AddressClaimSTM::Mode::SelfConfigurable };
    static inline const ISO11783::AddressClaimNameData NameDataHigher{ HJTypes::GUID28( 20 ), 0, 1, ISO11783::AddressClaimSTM::Mode::SelfConfigurable };
    static inline const ISO11783::AddressClaimNameData NameDataLower{ HJTypes::GUID28( 1 ), 0, 1, ISO11783::AddressClaimSTM::Mode::NonConfigurable };
    static inline const ISO11783::AddressClaimNameData NameDataTestNonConfig{ HJTypes::GUID28( 10 ), 0, 1, ISO11783::AddressClaimSTM::Mode::NonConfigurable };

protected:
    static constexpr uint32_t _NetworkReference = 1;

    // Must be static as these are set by a callback, alternative is to capture this and use a Function instead.
    // The trade-off is that these must be re-initialised in the constructor (unlike the other member variables which
    // will be re-initialised automatically)
    static inline bool _gotAddress = false;
    static inline Address _claimedAddress = Address::AddressNull;

    // Test-case state:
    HamJet::RTE::Patterns::Functor<TestAddressClaimSTM, bool, IParameterGroup&, Address> _pgBroadcastFunctor;
    Address _attemptAddress = Address::AddressNull;
    ISO11783::AddressClaimSTM* _pclaimUnderTest = nullptr;
    bool _gotClaimMessage = false;
    bool _gotClaimFailedMessage = false;

private:
    bool DummyBroadcastPG( IParameterGroup& parameterGroup, Address sourceAddress )
    {
        if ( parameterGroup.PGN() == PGNAddressClaimed )
        {
            Handle( static_cast<AddressClaimed&>( parameterGroup ),
                    sourceAddress );
        }
        return true;
    }

    void Handle( const AddressClaimed& msg,  Address sourceAddress )
    {
        (void)msg;
        (void)sourceAddress;
        if ( sourceAddress != Address::AddressNull )
        {
            _gotClaimMessage = true;
        }
        else
        {
            _gotClaimFailedMessage = true;
        }
    }
};

HJ_CONTAINS_DEATH( TestAddressClaimSTM );

TEST_F( TestAddressClaimSTM, TestWinningClaimInClaimingState )
{
    // Try to claim 1 address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get a claim message from CAN
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimMessage, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Claiming );
    // send a conflicting claim with a lesser name
    LetWin();
    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    // make sure that the claimed address is the first one we tried, and that it is valid
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );
}

TEST_F( TestAddressClaimSTM, TestLosingClaimInClaimingState )
{
    // Try to claim 1 address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get a claim message from CAN
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimMessage, 2000 ) );
    ASSERT_TRUE( claimStateMachine.GetState() == ISO11783::AddressClaimSTM::State::Claiming );
    // send a conflicting claim with a stronger name
    MakeLose();
    // wait until the claimer recovers and gets a different address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    // make sure the address is different to the first one we tried as we lost that one
    ASSERT_NE( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );
}

TEST_F( TestAddressClaimSTM, TestRejectionOfInvalidAddress )
{
    _attemptAddress = static_cast<Address>( 252 );
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    // check that it got a different, valid address
    ASSERT_NE( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );
}

TEST_F( TestAddressClaimSTM, TestModeNonConfigurableWinning )
{
    // Try to claim 1 fixed address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTestNonConfig, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get a claim message from CAN
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimMessage, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Claiming );
    // send a conflicting claim with a lesser name
    LetWin();
    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    // make sure that the claimed address is the first one we tried, and that it is valid
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );
}

TEST_F( TestAddressClaimSTM, TestModeNonConfigurableLosing )
{
    // Try to claim 1 address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTestNonConfig, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get a claim message from CAN
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimMessage, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Claiming );
    // send a conflicting claim with a stronger name
    MakeLose();
    // wait until the claimer throws its toys out of the cot
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimFailedMessage, 5000 ) );
    // make sure the address is null and the claimer is in the Couldn't Claim state
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), Address::AddressNull );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::CouldntClaim );
}

TEST_F( TestAddressClaimSTM, TestClaimReflectionIgnored )
{
    // Try to claim 1 address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get a claim message from CAN
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimMessage, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Claiming );
    // send a conflicting claim with the same name
    ShowMirror();
    // it should discard it and keep on trucking
    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    // make sure that the claimed address is the first one we tried, and that it is valid
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );
}

TEST_F( TestAddressClaimSTM, TestWinningClaimInActiveState )
{
    // Try to claim 1 address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Active );
    // make sure that the claimed address is the first one we tried, and that it is valid
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );

    // now send a claim which will try to challenge our claim (and fail)
    _gotClaimMessage = false;
    LetWin();
    // It should reaffirm its claim, the address should not have changed
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimMessage, 2000 ) );
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), FirstAddress );
}

TEST_F( TestAddressClaimSTM, TestLosingClaimInActiveState )
{
    // Try to claim 1 address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Active );
    // make sure that the claimed address is the first one we tried, and that it is valid
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );

    // now send a claim which will try to challenge our claim (and succeed)
    MakeLose();
    ASSERT_FALSE(_gotAddress);
    // The challenger is victorious, find another address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_NE( claimStateMachine.ClaimedAddress(), FirstAddress );
}

TEST_F( TestAddressClaimSTM, TestModeNonConfigurableLosingWhileActive )
{
    // Try to claim 1 address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTestNonConfig, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Active );
    // make sure that the claimed address is the first one we tried, and that it is valid
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );

    // send a conflicting claim with a stronger name
    MakeLose();
    // wait until the claimer throws its toys out of the cot
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimFailedMessage, 5000 ) );
    // make sure the address is null and the claimer is in the Couldn't Claim state
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), Address::AddressNull );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::CouldntClaim );
}

TEST_F( TestAddressClaimSTM, TestLosingClaimWithSimilarGUID )
{
    // There was a bug in the code which makes name-data from the AddressClaim PGN which meant that
    // units with the same 11 LSBs in their GUIDs ended up tying in the address claim. This test exposes that.
    static ISO11783::AddressClaimNameData nameDataMine( HJTypes::GUID28( 0x12300000 | 0x45678 ), 0, 1, ISO11783::AddressClaimSTM::Mode::SelfConfigurable );
    static ISO11783::AddressClaimNameData nameDataTheirs( HJTypes::GUID28( 0xABC00000 | 0x45678 ), 0, 1, ISO11783::AddressClaimSTM::Mode::NonConfigurable );

    // Try to claim 1 address
    _attemptAddress = FirstAddress;
    ISO11783::AddressClaimSTM claimStateMachine( nameDataMine, _attemptAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Active );
    // make sure that the claimed address is the first one we tried, and that it is valid
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), _attemptAddress );
    ASSERT_LE( FirstAddress, claimStateMachine.ClaimedAddress() );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );

    // now send a claim which will try to challenge our claim (and succeed)
    SendRivalClaim( nameDataTheirs );
    ASSERT_FALSE(_gotAddress);
    // The challenger is victorious, find another address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_NE( claimStateMachine.ClaimedAddress(), FirstAddress );
}

TEST_F( TestAddressClaimSTM, TestNullAddressFailsToCouldntClaim )
{
    // A Null initial address is bad configuration (e.g. from Parameters). It must not assert: the node must
    // instead give up and send a Cannot Claim message (a claim from the Null Address).
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, Address::AddressNull );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimFailedMessage, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::CouldntClaim );
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), Address::AddressNull );
    // It must never have claimed (or attempted to claim) a real address
    ASSERT_FALSE( _gotClaimMessage );
    ASSERT_FALSE( _gotAddress );
}

TEST_F( TestAddressClaimSTM, TestInvertedAddressRangeFailsToCouldntClaim )
{
    // Lowest address higher than highest address can't be satisfied: expect Couldn't Claim, not an assert
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, Address::AddressGlobal,
                                                 static_cast<Address>( FirstAddress + 10 ), FirstAddress );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimFailedMessage, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::CouldntClaim );
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), Address::AddressNull );
    ASSERT_FALSE( _gotClaimMessage );
    ASSERT_FALSE( _gotAddress );
}

TEST_F( TestAddressClaimSTM, TestAddressRangeBeyondLastAddressFailsToCouldntClaim )
{
    // A range extending past the last valid address is bad configuration too
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, Address::AddressGlobal,
                                                 FirstAddress, static_cast<Address>( LastAddress + 1 ) );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotClaimFailedMessage, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::CouldntClaim );
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), Address::AddressNull );
    ASSERT_FALSE( _gotClaimMessage );
    ASSERT_FALSE( _gotAddress );
}

TEST_F( TestAddressClaimSTM, TestInvalidConstructionThenReconfigureOKThenClaimSuccessfully )
{
    // Construct with bad configuration
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, Address::AddressNull,
                                                 static_cast<Address>( FirstAddress + 10 ), FirstAddress );
    _pclaimUnderTest = &claimStateMachine;

    // Correct configuration while Idle
    ASSERT_TRUE( claimStateMachine.SetAddressRange( FirstAddress, LastAddress ) );
    ASSERT_TRUE( claimStateMachine.SetAddressToClaim( FirstAddress ) );

    // Start and claim normally
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Active );
    ASSERT_EQ( claimStateMachine.ClaimedAddress(), FirstAddress );
    ASSERT_FALSE( _gotClaimFailedMessage );
}

TEST_F( TestAddressClaimSTM, TestRandomAddress )
{
    // Try to claim 1 Random address
    _attemptAddress = Address::AddressGlobal;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, _attemptAddress, FirstAddress, static_cast<Address>( FirstAddress + 10 ) );
    _pclaimUnderTest = &claimStateMachine;
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Active );
    // make sure that the claimed address is within the range we specified
    ASSERT_GE( claimStateMachine.ClaimedAddress(), FirstAddress );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), static_cast<Address>( FirstAddress + 10 ) );

    // Now get a different one...
    claimStateMachine.Stop();
    _gotAddress = false;
    ASSERT_TRUE( claimStateMachine.SetAddressRange( static_cast<Address>( LastAddress - 10 ), LastAddress ) );
    ASSERT_TRUE( claimStateMachine.SetAddressToClaim( Address::AddressGlobal ) );
    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );

    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Active );
    // make sure that the claimed address is within the range we specified
    ASSERT_GE( claimStateMachine.ClaimedAddress(), static_cast<Address>( LastAddress - 10 ) );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );
}

TEST_F( TestAddressClaimSTM, TestInvalidSettings )
{
    _attemptAddress = Address::AddressGlobal;
    ISO11783::AddressClaimSTM claimStateMachine( NameDataTest, _attemptAddress, static_cast<Address>( FirstAddress + 10 ) );

    // Trying to set a Null Address is ILLEGAL! Denied!!!
    ASSERT_FALSE( claimStateMachine.SetAddressToClaim( Address::AddressNull ) );

    claimStateMachine.Start( _NetworkReference, _pgBroadcastFunctor );
    // Too late to change our minds now - Denied!
    ASSERT_FALSE( claimStateMachine.SetAddressToClaim( FirstAddress ) );
    ASSERT_FALSE( claimStateMachine.SetAddressRange( FirstAddress, static_cast<Address>( FirstAddress + 10 ) ) );

    // wait until we get an address
    ASSERT_TRUE( SpinUntil( &claimStateMachine, _gotAddress, 2000 ) );
    ASSERT_EQ( claimStateMachine.GetState(), ISO11783::AddressClaimSTM::State::Active );
    // make sure that the claimed address is within the range we specified
    ASSERT_GE( claimStateMachine.ClaimedAddress(), static_cast<Address>( FirstAddress + 10 ) );
    ASSERT_LE( claimStateMachine.ClaimedAddress(), LastAddress );
}
