/// SAE J1939-81 / ISO 11783-5 (NMEA 2000 [Appendix F]) Address Claim state-machine procedure.
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Random.h"
#include "HamRTime/Timing/SystemTick.h"

#include "HJDataLinkComms/CANFramePool.h"

#include "ISO11783Protocol/ProtocolDefinitions.h"

#include "ISO11783Comms/AddressClaimSTM.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"
#include "ISO11783Comms/FrameMaker.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::Types::ISO11783Types;
using namespace HamJet::Types;


// Defines

namespace HamJet::Comms::ISO11783
{
    Collections::FixedSizeList<ISO11783Protocol::NodeAddress, AddressClaimSTM::_MaxClaimedAddresses> AddressClaimSTM::_claimedAddressesList;

    // Local Functions

    AddressClaimSTM::AddressClaimSTM( const AddressClaimNameData& nameData, ISO11783Protocol::Address initialAddress,
                                      ISO11783Protocol::Address lowestAvailableAddress /*= 0*/,
                                      ISO11783Protocol::Address highestAvailableAddress /*= ISO11783Protocol::Address::AddressLast*/ ) :
        _NameData( nameData ),
        _initialAddress( initialAddress ),
        _waitTime( _InitialClaimWaitTime ),
        _selfConfigurableAddressFirst( lowestAvailableAddress ),
        _selfConfigurableAddressLast( highestAvailableAddress )
    {
        // Transition from Invalid to Idle
        StartMachine();
    }

    AddressClaimSTM::~AddressClaimSTM()
    {
        Stop();
        ReleaseClaimedAddress();
    }


    void AddressClaimSTM::Configure( uint32_t networkID, IParameterGroupBroadcastFunctor& pgBroadcaster )
    {
        if ( _state == State::Idle )
        {
            _nodeAddress.NetworkID = networkID;
            _ppgBroadcaster = &pgBroadcaster;
        }
    }

    void AddressClaimSTM::Start()
    {
        if ( _NameData.Mode != Mode::Suspended )
        {
            _TRACE_ASSERT_INFO_( _nodeAddress.NetworkID != 0, "NetworkID MUST be set before using AddressClaimSTM" );
            _TRACE_ASSERT_INFO_( _ppgBroadcaster != nullptr, "Broadcaster MUST be set before using AddressClaimSTM" );
            // Start with the initial address - IF this is `AddressGlobal` OR it is otherwise invalid and we are Self-Configurable, then a new
            // address will be chosen by `PickStartAddress()`
            _address = _initialAddress;
            _nodeAddress.Address = _initialAddress;
            _waitTime = _InitialClaimWaitTime;

            BaseAddressClaimSTM::Start();
        }
    }

    void AddressClaimSTM::Start( uint32_t networkID, IParameterGroupBroadcastFunctor& pgBroadcaster )
    {
        Configure( networkID, pgBroadcaster );
        Start();
    }


    bool AddressClaimSTM::SetAddressRange( ISO11783Protocol::Address lowestAvailableAddress /*= 0*/,
                                           ISO11783Protocol::Address highestAvailableAddress /*= ISO11783Protocol::Address::AddressLast*/ )
    {
        if ( ( _state == State::Idle ) &&
             IsValidAddressRange( lowestAvailableAddress, highestAvailableAddress ) )
        {
            _selfConfigurableAddressFirst = lowestAvailableAddress;
            _selfConfigurableAddressLast = highestAvailableAddress;
            // NOTE - For Self-Configurable Names, if '_initialAddress' is now not valid, _address will get a new value when we actually start the
            // Address Claim (as we exit State::InitialWait to State::Claiming )
            // For Non-Configurable Names, the initial Address is the initial Address (is the initial Address) - allowable range doesn't come into
            // it (unless we specify `AddressGlobal` as the initial Address)
            return true;
        }
        return false;
    }

    bool AddressClaimSTM::SetAddressToClaim( ISO11783Protocol::Address address )
    {
        if ( ( _state == State::Idle ) && ( address != ISO11783Protocol::Address::AddressNull ) )
        {
            _initialAddress = address;
            return true;
        }
        return false;
    }


    void AddressClaimSTM::Changed( State previous, State current ) const
    {
        StateChanged( this, previous, current );
    }

    void AddressClaimSTM::Emit( Signal signal ) const
    {
        SignalEmitted( this, signal );
    }


    bool AddressClaimSTM::ConfigurationIsValid()
    {
        bool isValid = ( _initialAddress != ISO11783Protocol::Address::AddressNull ) &&
                       IsValidAddressRange( static_cast<ISO11783Protocol::Address>( _selfConfigurableAddressFirst ),
                                            static_cast<ISO11783Protocol::Address>( _selfConfigurableAddressLast ) );

        Trace::WriteLineIf( !isValid, "%s: Invalid configuration - can not claim address", __FUNCTION__ );
        return isValid;
    }


    void AddressClaimSTM::ClearAddress()
    {
        _address = ISO11783Protocol::Address::AddressNull;
    }

    void AddressClaimSTM::PickNextAddress()
    {
        _address = RandomAddress();
        _nodeAddress.Address = _address;
        bool success = _claimedAddressesList.Add( _nodeAddress );
        Trace::WriteLineIf( !success, "DANGER! - AddressClaimSTM::PickNextAddress() failed to add address %d to list", _address );

        Trace::WriteLineIf( _Trace && !Debug::TestMode, "PickNextAddress: My address is %d", _address );
    }

    void AddressClaimSTM::PickStartAddress()
    {
        if ( ( _NameData.Mode == Mode::NonConfigurable ) && ( _address != ISO11783Protocol::Address::AddressGlobal ) )
        {
            // Add start address to the list of claimed addresses
            _claimedAddressesList.Add( _nodeAddress );
        }
        else
        {
            if ( !IsValid( _address ) )
            {
                // Pick a start address and add it to the list of claimed addresses
                PickNextAddress();
            }
            else
            {
                // Start address is valid so add it to the list of claimed addresses
                _claimedAddressesList.Add( _nodeAddress );
            }
        }

        Trace::WriteLineIf( _Trace && !Debug::TestMode, "PickStartAddress: My address is %d", _address );

        for ( uint32_t i = 0; i < _claimedAddressesList.Count(); i++ )
        {
            Trace::WriteLineIf( _Trace, "%u.%u", _claimedAddressesList.Item( i )->NetworkID, _claimedAddressesList.Item( i )->Address );
        }
    }

    /// Sends an address claim PDU from the NULL Address
    void AddressClaimSTM::SendCannotClaim()
    {
        ISO11783Protocol::AddressClaimed addressClaimedPG;
        _NameData.FillInClaim( addressClaimedPG, _state == State::Active );

        // Broadcast from AddressNull
        ( *_ppgBroadcaster )( addressClaimedPG, ISO11783Protocol::Address::AddressNull );
    }

    /// Sends an address claim PDU
    void AddressClaimSTM::SendClaim()
    {
        ISO11783Protocol::AddressClaimed addressClaimedPG;
        _NameData.FillInClaim( addressClaimedPG, _state == State::Active );

        Trace::WriteLineIf( _Trace && !Debug::TestMode, "%s: 0x%X%X-%u", __FUNCTION__,
                                                                        (uint32_t)( _NameData.Name( _state == State::Active ) >> 32 ),
                                                                        (uint32_t)( _NameData.Name( _state == State::Active ) & 0xFFFFFFFF ),
                                                                        (uint32_t)_address );
        // Broadcast from the claimed Address
        ( *_ppgBroadcaster )( addressClaimedPG, _address );
    }

    /// Starts the fixed wait timer
    void AddressClaimSTM::StartWaitTimer()
    {
        _timer.Start(_waitTime);
    }

    /// Starts the random back-off timer
    void AddressClaimSTM::StartRandomTimer()
    {
        // Use the Global Random as this should have been initialised by the Node GUID,
        // so is likely to be unique even within the same Node App running on different units.
        uint32_t timeout = GlobalRandom.Next( _MaximumRandomTime );

        Trace::WriteLineIf( _Trace && !Debug::TestMode, "Time before claiming: %u ms", timeout );

        _timer.Start(timeout);
    }


    /// Check the expiry timer.
    /// Called once every 10 ?.
    void AddressClaimSTM::CheckExpiry()
    {
        if ( _timer.IsExpired() )
        {
            _timer.Stop();
            TimerExpired();
        }
    }

    /// Handle a received AddressClaimed message on this instance's Network.
    void AddressClaimSTM::Handle( const ISO11783Protocol::AddressClaimed& addressClaimedPG, ISO11783Protocol::Address source )
    {
        if ( ( _NameData.Mode != Mode::Suspended ) && ( source == _address ) )
        {
            Trace::WriteLineIf( _Trace && !Debug::TestMode, "%s: Remote node ...%u has claimed MY address: %d", __FUNCTION__,
                                                                                            (uint32_t)addressClaimedPG.IdentityNumber, _address );
            uint64_t other = AddressClaimNameData::Name( addressClaimedPG );
            // This is where the 'Switching' magic happens - if we are Active, we are more likely to Win...
            uint64_t me = _NameData.Name( _state == State::Active );

            // The claim is from our address - Check if we should keep the address or yield.
            if ( other < me )
            {
                Trace::WriteLineIf( _Trace && !Debug::TestMode, "%s: 0x%X%X < me (0x%X%X) - I Lose", __FUNCTION__,
                                                                                    (uint32_t)( other >> 32 ), (uint32_t)( other & 0xFFFFFFFF ),
                                                                                    (uint32_t)( me >> 32 ), (uint32_t)( me & 0xFFFFFFFF ) );
                if ( _NameData.Mode == Mode::NonConfigurable)
                {
                    Failed();
                }
                else
                {
                    // Lost address - remove address from list of claimed addresses
                    ReleaseClaimedAddress();
                    ILose();
                }
            }
            else if ( other > me )
            {
                Trace::WriteLineIf( _Trace && !Debug::TestMode, "%s: 0x%X%X > me (0x%X%X) - I Win!", __FUNCTION__,
                                                                                    (uint32_t)( other >> 32 ), (uint32_t)( other & 0xFFFFFFFF ),
                                                                                    (uint32_t)( me >> 32 ), (uint32_t)( me & 0xFFFFFFFF ) );
                IWin();
            }
            else
            {
                Trace::WriteLineIf( _Trace && !Debug::TestMode, "%s: 0x%X%X == me (0x%X%X) - from me???", __FUNCTION__,
                                                                                    (uint32_t)( other >> 32 ), (uint32_t)( other & 0xFFFFFFFF ),
                                                                                    (uint32_t)( me >> 32 ), (uint32_t)( me & 0xFFFFFFFF ) );
                // From ourself?
                // This CAN actually happen because we only use 21 bits of the GUID in the Identifier, so if two nodes of the same
                // Node Type and Node Number have the same bottom 21 bits of GUID, this clash will happen.
                // The probability is about 1 in 100 million

                // PENDING - May wish to lose here and give up the address. However it is probably more likely that
                // the claim we saw is actually a reflection from ourselves rather than the 1 in 100 million chance of a
                // different unit having the same 'NAME'
            }
        }
        else
        {
            Trace::WriteLineIf( _Trace && !Debug::TestMode, "%s: Remote node ...%u has claimed address: %d", __FUNCTION__,
                                                                                                (uint32_t)addressClaimedPG.IdentityNumber, source );
        }
    }

    /// Returns true if the specified address is within our allocated range, and (optionally) has not been claimed on this Network.
    bool AddressClaimSTM::IsValid( ISO11783Protocol::Address candidate, bool ignoreClaimed /*= false*/ )
    {
        // First check if address is in the correct range
        if ( (candidate < _selfConfigurableAddressFirst) || (_selfConfigurableAddressLast < candidate) )
        {
            return false;
        }
        // Check if the candidate address is claimed on the network this AddressClaimSTM is on
        return ( ignoreClaimed || !IsAddressClaimed( _nodeAddress.NetworkID, candidate ) );
    }

    ISO11783Protocol::Address AddressClaimSTM::RandomAddress()
    {
        ISO11783Protocol::Address next;

        // NOTE that we do not keep track of what addresses we have tried.
        // So if this Address Claim is at all 'Arbitrary Address Capable' then it
        // will keep trying forever... and ever... amen...
        do
        {
            // Pick any potential address and use IsValid() to filter the range.
            // Use the Global Random as this should have been initialised by the Node GUID,
            // so is likely to be unique even within the same Node App running on different units.
            next = static_cast<ISO11783Protocol::Address>( GlobalRandom.Next( ISO11783Protocol::Address::AddressLast + 1 ) );
        } while ( next == _address || !IsValid( next ) );
        return next;
    }

    bool AddressClaimSTM::CheckIfAddressClashes( ISO11783Protocol::Address other )
    {
        Trace::PrintIf( _Trace, "%s: %u (other) vs %u (me)", __FUNCTION__, (uint32_t)other, (uint32_t)_address );
        if ( (( _state == State::Active ) || ( _state == State::Claiming )) &&
             ( _address <= ISO11783Protocol::Address::AddressLast) && ( other == _address ) )
        {
            Trace::PrintIf( _Trace, " => CLASH!!!\n" );
            ForceReClaim();
            return true;
        }
        Trace::PrintIf( _Trace, " => OK...\n" );
        return false;
    }

    void AddressClaimSTM::ForceReClaim()
    {
        Trace::PrintIf( _Trace, "%s: ", __FUNCTION__ );
        if ( (_state == State::Active) || (_state == State::Claiming) )
        {
            Trace::PrintIf( _Trace, "Reclaiming %u...\n", (uint8_t)_address );
            _waitTime = _ReclaimWaitTime;
            SetState( State::Claiming );
        }
        else
        {
            Trace::PrintIf( _Trace, "Ignoring...\n" );
        }
    }

    bool AddressClaimSTM::HandleAddressClaimedRequest( ISO11783Protocol::Address target )
    {
        // This shouldn't send unless we have attempted to claim an address.
        // See 4.5.2.1 in J1939/81.
        // That's why this needs to be the old-fashioned bool-returning-type of request handler so we have control over whether to send or not...

        if ( ( _NameData.Mode != Mode::Suspended ) &&
             ( _state != State::Invalid ) && ( _state != State::Idle ) && ( _state != State::InitialWait ) &&
             (( target == ISO11783Protocol::Address::AddressGlobal) || (target == _address)) )
        {
            // Send the requested AddressClaimed parameter group
            ISO11783Protocol::AddressClaimed addressClaimedPG;
            _NameData.FillInClaim( addressClaimedPG, _state == State::Active );
            // Broadcast from the claimed address
            Trace::WriteLineIf( _Trace, "%s: Replying from %d", __FUNCTION__, _address );
            ( *_ppgBroadcaster )( addressClaimedPG, _address );
        }
        // ALWAYS return true (for 'Handled') as we NEVER want to send a NAK...
        return true;
    }

    void AddressClaimSTM::ReleaseClaimedAddress()
    {
        // Remove the network info from the claimed addresses list
        _claimedAddressesList.Remove( _nodeAddress );
    }

    bool AddressClaimSTM::IsAddressClaimed( uint32_t networkID, ISO11783Protocol::Address address )
    {
        // Check if there are any internal AddressClaimSTMs with this address
        for ( uint32_t i = 0; i < _claimedAddressesList.Count(); i++ )
        {
            if ( ( (*_claimedAddressesList.Item( i )).NetworkID == networkID ) &&
                 ( (*_claimedAddressesList.Item( i )).Address == address ) )
            {
                // An AddressClaimSTM has already claimed this address
                return true;
            }
        }
        // Address isn't claimed
        return false;
    }


    // Fill in an AddressClaimed PG from the data
    void AddressClaimNameData::FillInClaim( ISO11783Protocol::AddressClaimed& addressClaimedPG, bool isHoldingAddress ) const
    {
        addressClaimedPG.ManufacturerCode = Manufacturer;
        addressClaimedPG.IdentityNumber = IdentityNumber;
        addressClaimedPG.ECUInstance = ECUInstance;
        addressClaimedPG.FunctionInstance = FunctionInstance;
        addressClaimedPG.Function = static_cast<ISO11783Types::Function>( Function );

        addressClaimedPG.Reserved = false;

        addressClaimedPG.DeviceClass = Device;
        addressClaimedPG.DeviceClassInstance = DeviceInstance;
        addressClaimedPG.IndustryGroup = IndustryGroup;
        // 'Switching' Mode is intended to turn OFF "Arbitrary Address Capable" if we have successfully claimed an address.
        // This has the effect of giving a lower NAME (higher priority), and so these devices will tend to hang on to an address once they've
        // got it.
        addressClaimedPG.ArbitraryAddressCapable = ( Mode == AddressClaimSTM::Mode::SelfConfigurable ) ||
                                                   ( (Mode == AddressClaimSTM::Mode::Switching) && !isHoldingAddress );
    }

    // Build the 64-bit NAME from our own data
    uint64_t AddressClaimNameData::Name( bool isHoldingAddress ) const
    {
        // Do it this way so we don't need to duplicate the code in Name()...
        ISO11783Protocol::AddressClaimed temp;
        FillInClaim( temp, isHoldingAddress );
        return Name( temp );
    }

    // Build the 64-bit NAME from a message
    uint64_t AddressClaimNameData::Name( const ISO11783Protocol::AddressClaimed& addressClaimedPG )
    {
        uint32_t high = 0
            | ( (uint32_t)addressClaimedPG.ECUInstance << 0 )
            | ( (uint32_t)addressClaimedPG.FunctionInstance << 3 )
            | ( (uint32_t)addressClaimedPG.Function << 8 )
            | ( (uint32_t)addressClaimedPG.Reserved << 16 )
            | ( (uint32_t)addressClaimedPG.DeviceClass << 17 )
            | ( (uint32_t)addressClaimedPG.DeviceClassInstance << 24 )
            | ( (uint32_t)addressClaimedPG.IndustryGroup << 28 )
            | ( (uint32_t)addressClaimedPG.ArbitraryAddressCapable << 31 );
        uint32_t low = 0
            | ( (uint32_t)addressClaimedPG.ManufacturerCode << 21 )
            | ( (uint32_t)addressClaimedPG.IdentityNumber << 0 );
        return ( (uint64_t)low ) | ( (uint64_t)high << 32 );
    }

    // Try to extract "HJ" Format NAME Data
    bool AddressClaimNameData::Deconstruct( const ISO11783Protocol::AddressClaimed& addressClaimedPG,
                                            HJTypes::GUID28& unitGUID, HJTypes::NodeNumber& nodeNumber, HJTypes::AppType& appType )
    {
        if ( (addressClaimedPG.ManufacturerCode == Manufacturer) &&
             (addressClaimedPG.IndustryGroup == IndustryGroup) &&
             (addressClaimedPG.DeviceClassInstance == DeviceInstance) &&
             (addressClaimedPG.FunctionInstance == FunctionInstance::Maximum) )
        {
            // It MIGHT be one of ours...
            // NOTE that the Identity Number only carries the lower 21-bits of the Unit GUID.
            unitGUID = addressClaimedPG.IdentityNumber.BaseValue();
            nodeNumber = addressClaimedPG.ECUInstance.BaseValue();
            appType = static_cast<HJTypes::AppType>( (uint8_t)addressClaimedPG.Function & (~0xC0) );

            return true;
        }
        return false;
    }

}
// namespace HamJet::Comms::ISO11783
