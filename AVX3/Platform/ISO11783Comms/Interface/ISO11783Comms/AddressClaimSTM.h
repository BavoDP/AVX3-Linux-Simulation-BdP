/// SAE J1939-81 / ISO 11783-5 (NMEA 2000 [Appendix F]) Address Claim state-machine procedure.
///

#pragma once

// Includes
#include "HamRTime/Collections/List.h"
#include "HamRTime/Timing/ExpiryTimer.h"

#include "HJDataLinkComms/CANFrameBuffer.h"
#include "HJDataLinkComms/ICANFrameBufferPort.h"

#include "ISO11783Comms/BaseAddressClaimSTM.h"
#include "ISO11783Comms/IParameterGroupSendFunctor.h"

#include "ISO11783Protocol/Protocol.h"
#include "ISO11783Protocol/NodeAddress.h"


// Defines

// Forward declaration of test class so we can be friends
class TestAddressClaimSTM;


// Types

namespace HamJet::Comms::ISO11783
{
    struct AddressClaimNameData;

    /// SAE J1939-81 / ISO 11783-5 (NMEA 2000 [Appendix F]) Address Claim state-machine procedure.
    ///
    class AddressClaimSTM : public BaseAddressClaimSTM
    {
    public:
        /// Defines how the Node shall attempt to obtain and retain it's source address, and how it will react during Address arbitration.
        /// Also affects the "Arbitrary Address Capable" part of the NAME field.
        /// See SAE J1939-81 Section 3.2 "Address Configuration and Capability" and ISO 11783-5 Section 3 "Terms and definitions"
        enum class Mode : uint8_t
        {
            /// Node will try to claim a single fixed address.
            /// If unsuccessful, it will give up and fail to 'Couldn't Claim Address'.
            NonConfigurable = 0,
            /// Node will continue to try addresses from the defined range until it succeeds.
            /// If all addresses are taken, this will continue FOREVER.
            SelfConfigurable,
            /// Same as 'Self-Configurable', but 'Switching' is intended to turn OFF "Arbitrary Address Capable" if we have successfully claimed an
            /// address.
            /// This has the effect of giving a lower NAME (higher priority), and so these devices will tend to hang on to an address once they've
            /// got it.
            Switching,
            /// The Address Claim is currently suspended and will not start until this is set to one of the other Modes.
            /// This is useful to hold-off Address Claim operations until other things are set-up (such as reading the Initial Address from
            /// Parameters, etc).
            Suspended,
        };

        /// If the State Machine is constructed with invalid values as for the Address Range, will TRACE_ASSERT.
        /// Use this to catch and handle this case before that happens.
        ///
        static constexpr bool IsValidAddressRange( HamJet::Protocols::ISO11783Protocol::Address lowestAvailableAddress,
                                                   HamJet::Protocols::ISO11783Protocol::Address highestAvailableAddress )
        {
            return ( ( lowestAvailableAddress <= highestAvailableAddress ) &&
                     ( highestAvailableAddress <= HamJet::Protocols::ISO11783Protocol::Address::AddressLast ) );
        }

        /// Create a new AddressClaimSTM for a network.
        /// Identity data for creating a unique node Name, the frame port to send AddressClaimed messages on, and the initial address to use
        /// must be specified.
        ///
        /// NOTE:
        ///  - `initialAddress` may not be `AddressNull` - under any circumstances.
        ///  - For Self-Configurable Names, if `initialAddress` is not valid or is `AddressGlobal` then a valid address from the Self-Configurable
        ///     range will be chosen.
        ///  - For Non-Configurable Names, the initial Address is the initial Address (is the initial Address) - allowable range doesn't come into
        ///     it unless the specified initial address is `AddressGlobal`, in which case a valid address from the Self-Configurable range will be
        ///     chosen (even though the capability mode is 'Non-Configurable').
        ///
        AddressClaimSTM( const AddressClaimNameData& name,
                         HamJet::Protocols::ISO11783Protocol::Address initialAddress,
                         HamJet::Protocols::ISO11783Protocol::Address lowestAvailableAddress =
                                                                                        HamJet::Protocols::ISO11783Protocol::Address::AddressFirst,
                         HamJet::Protocols::ISO11783Protocol::Address highestAvailableAddress =
                                                                                        HamJet::Protocols::ISO11783Protocol::Address::AddressLast );
        ~AddressClaimSTM();

        /// Call this function as soon as the Network ID is known.
        /// When an AddressClaimSTM is created, the network ID might not be known at that point so it can not be set in the constructor.
        /// Address Claims also require a functor which can broadcast Parameter Groups on this STM's behalf.
        /// This will only work if the AddressClaim is at 'Idle'.
        ///
        void Configure( uint32_t networkID, IParameterGroupBroadcastFunctor& pgBroadcaster );

        /// Start the Address Claim process. EVERYTHING must be set-up already
        /// Expects the Address parameter to correspond to Source Address.
        ///
        void Start();

        /// Set the Network ID and Broadcast functor and start the Address Claim process.
        /// Expects the Address parameter to correspond to Source Address.
        ///
        void Start( uint32_t networkID, IParameterGroupBroadcastFunctor& pgBroadcaster );


        /// Get the resulting claimed Address.
        /// If an address has not been successfully claimed yet, will return AddressNull.
        ///
        HamJet::Protocols::ISO11783Protocol::Address ClaimedAddress() const
        {
            return _state == State::Active ? _address : HamJet::Protocols::ISO11783Protocol::AddressNull;
        }

        /// Get the Network ID that this Claim was configured or started on.
        ///
        uint32_t NetworkID() const { return _nodeAddress.NetworkID; }

        /// Set the range within which self-configurable Addresses may be claimed.
        /// Address Claim must be 'Stopped' for this to succeed and the addresses must be valid.
        ///
        bool SetAddressRange( HamJet::Protocols::ISO11783Protocol::Address lowestAvailableAddress =
                                                                                        HamJet::Protocols::ISO11783Protocol::Address::AddressFirst,
                              HamJet::Protocols::ISO11783Protocol::Address highestAvailableAddress =
                                                                                        HamJet::Protocols::ISO11783Protocol::Address::AddressLast );

        /// Set the Address to claim.
        /// Address Claim must be 'Stopped' for this to succeed.
        ///
        /// NOTE:
        ///  - `address` may not be `AddressNull` - under any circumstances
        ///  - For Self-Configurable Names, if `address` is not valid or is `AddressGlobal` then a valid address from the Self-Configurable
        ///     range will be chosen
        ///  - For Non-Configurable Names, the initial Address is the initial Address (is the initial Address) - allowable range doesn't come into
        ///     it unless the specified initial address is `AddressGlobal`, in which case a valid address from the Self-Configurable range will be
        ///     chosen (even though the capability mode is 'Non-Configurable').
        ///
        bool SetAddressToClaim( HamJet::Protocols::ISO11783Protocol::Address address );

        /// Handle a received AddressClaimed message on this instance's Network.
        ///
        void Handle( const HamJet::Protocols::ISO11783Protocol::AddressClaimed& addressClaimedPG,
                     HamJet::Protocols::ISO11783Protocol::Address source );


        /// Check to see whether the address claim state-machine timer has expired.
        /// If it has then trigger a TimerExpired AddressClaim state-machine event.
        ///
        void CheckExpiry();

        /// Handle a Request for AddressClaimed PG.
        /// ALWAYS returns 'true' (for 'Handled') as we NEVER want to send a NACK for this (even if the target is not this Address)
        ///
        bool HandleAddressClaimedRequest( HamJet::Protocols::ISO11783Protocol::Address target );

        /// Check if the supplied Address clashes with the currently claimed Address, and take any appropriate action (i.e. - a 'Re-Claim').
        /// Returns 'true' if clash is detected.
        ///
        bool CheckIfAddressClashes( HamJet::Protocols::ISO11783Protocol::Address other );

        /// Call this on manual detection of an Address Clash.
        /// It will trigger the state machine to attempt to re-claim it's current Address - complete with the silence while it waits to see if
        /// it has been successful.
        ///
        void ForceReClaim();

        /// Get the current working address (may not actually be claimed)
        HamJet::Protocols::ISO11783Protocol::Address Address() { return _address; }

        /// Remove the claimed address from the claimed addresses list
        void ReleaseClaimedAddress();


        /// Static function to check whether the given address has been claimed or not
        ///
        static bool IsAddressClaimed( uint32_t networkID, HamJet::Protocols::ISO11783Protocol::Address address );

        static HamJet::RTE::Collections::List<HamJet::Protocols::ISO11783Protocol::NodeAddress>& ClaimedAddressesList()
        {
            return _claimedAddressesList;
        }

    private:
        /// True to turn debug messages on
        static const bool _Trace = false;

        // Node identity data used to create a unique Node Name for Address Claim
        const AddressClaimNameData& _NameData;

        IParameterGroupBroadcastFunctor* _ppgBroadcaster;
        HamJet::Protocols::ISO11783Protocol::Address _initialAddress;

        /// Current working address
        HamJet::Protocols::ISO11783Protocol::Address _address;

        /// Timer for tracking ALL Timeouts
        HamJet::RTE::Timing::ExpiryTimer _timer;

        /// Time since a claim before we assume we won. See 4.2.2 in J1939-81
        /// Spec says 250, was once as high as 1000, now we use 500 - no real
        /// rhyme nor reason...
        static constexpr uint32_t _InitialClaimWaitTime = 500;
        /// This is the time we wait when the node detects an address clash post initial address claim.
        /// 100ms should be OK as the system is much more stable comparing to power up.
        /// This time is short enough to not cause any faults and alarms going off.
        static constexpr uint32_t _ReclaimWaitTime = 100;
        uint32_t _waitTime;

        /// Maximum time to wait in a random delay. See 4.4.3.3 in J1939-81.
        static constexpr uint32_t _MaximumRandomTime = 153;

        /// First 'Self-Configurable' address to pick from.
        uint8_t _selfConfigurableAddressFirst;
        /// Last usable 'Self-Configurable' address.
        uint8_t _selfConfigurableAddressLast;

        // Max is 6(BIUs)*2 + 15(SDUs)*2 + 1(Support)*2 + 3(PCUBackup) = 47
        // i.e. 6 BIUs * 2 -> Max 6 Control Stations gives 6 BIUs, and the PCUBackup claims an address for each BIU on each Network,
        //      15 SDUs * 2 + 1 Support * 2 -> Max 15 SDUs in a System plus allowance for a Support Tool, and the PCUBackup node
        //                                     will claim an address for each *from each Network*, to proxy support traffic onto
        //                                     the Backup bus
        //      And PCUBackup node itself requires an address on each network port (= 3),
        // XCIU claims 3 for itself (one on each Network), plus up to 6 Stations, 6 Waterjet Controllers, and 6 Engine Controllers = 21
        static constexpr uint32_t _MaxClaimedAddresses = ( ( ( 6 + 15 + 1 ) * 2 ) + 3 );
        static HamJet::RTE::Collections::FixedSizeList<HamJet::Protocols::ISO11783Protocol::NodeAddress, _MaxClaimedAddresses> _claimedAddressesList;

        // Network ID and Address for this AddressClaimSTM
        HamJet::Protocols::ISO11783Protocol::NodeAddress _nodeAddress;

        bool IsValid( HamJet::Protocols::ISO11783Protocol::Address candidate, bool ignoreClaimed = false );

        HamJet::Protocols::ISO11783Protocol::Address RandomAddress();


        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        /// Calls the SignalEmitted() Trigger function.
        ///
        void Emit( Signal signal ) const override;


        /// Passes on AddressClaim state changes to any handlers.
        ///
        /// @attribute Trigger(AddressClaimSTMStateChanged, Function)
        ///
        static void StateChanged( const AddressClaimSTM* psignallingClaim, State previous, State current );

        /// Passes on signals emitted by AddressClaimSTM to any handlers.
        ///
        /// @attribute Trigger(AddressClaimSTMSignal, Function)
        ///
        static void SignalEmitted( const AddressClaimSTM* psignallingAddressClaimSTM, Signal signal );


        // Override inherited pure virtual functions from generated state machine:
        bool ConfigurationIsValid() override;
        void ClearAddress() override;
        void PickNextAddress() override;
        void PickStartAddress() override;
        void SendCannotClaim() override;
        void SendClaim() override;
        void StartRandomTimer() override;
        void StartWaitTimer() override;

        /// Give Unit Tests deep access
        friend class ::TestAddressClaimSTM;
    };


    struct AddressClaimNameData
    {
    public:
        // Construct the data for a general Address Claim Name suitable for general use (as used in HJ AVX3 Networks)
        // Our AVX Identity doesn't really map very well to either the ISO11783-5-defined NAME fields or the NMEA2000-defined ones.
        // All we really need to do is make sure that the chances of 2 of our nodes having the same NAME are as small as possible (ideally
        // impossible), and that we shouldn't be mistaken for something that actually conforms to ISO11783-5 or NMEA2000.
        // So we've chosen the mapping below, which is simple and only requires the Identity that ALL our products support.
        AddressClaimNameData( HamJet::Types::HJTypes::GUID28 unitGUID,
                              HamJet::Types::HJTypes::NodeNumber ecuInstance,
                              HamJet::Types::HJTypes::AppType function,
                              HamJet::Types::ISO11783Types::DeviceClass device = HamJet::Types::ISO11783Types::DeviceClass::Propulsion ) :
            IdentityNumber( unitGUID.BaseValue() & _IdentityNumberMask ),
            ECUInstance( ecuInstance.BaseValue() ),
            // We use 6-bit 'Node App Type' + 0xC0 as that put us out of the All-Industry defined Functions, and also shouldn't clash with
            // NMEA2000-defined Functions.
            // See 4.1.1.7 in SAE:J1939-81 or 5.1.2.1 in ISO:11783-5.
            Function( (uint8_t)function + 0xC0 ),
            // This could be set to Jet Position for Jets somehow, but that requires using more than just basic Identity - and we don't
            // really need it, so this bit is meaningless for us...
            FunctionInstance( HamJet::Types::ISO11783Types::FunctionInstance::Maximum ),
            // Note that we have chosen Vehicle System / Device Class numbers that are UNDEFINED for the Marine Industry Group.
            // THIS IS DELIBERATE! It is so no-one tries to actually interpret these according to any spec...
            // See Annex E (ISO 11783 NAMES) of ISO 11783-1:2007(E), page 68.
            // See also NMEA2000 Class and Function Codes Ver 2.00 (in "N:\Datasheets, Downloads & Updates\Protocols\CAN bus\NMEA 2000").
            Device( device ),
            // 'Switching' Mode is intended to turn OFF "Arbitrary Address Capable" if we have successfully claimed an address.
            // This has the effect of giving a lower NAME (higher priority), and so these devices will tend to hang on to an address once they've
            // got it.
            Mode( AddressClaimSTM::Mode::Switching )
        { }

        // Construct the data for a specific Address Claim Name suitable for External J1939 use (as used in XCP Networks)
        AddressClaimNameData( HamJet::Types::HJTypes::GUID28 unitGUID,
                              uint8_t function, uint8_t functionInstance,
                              AddressClaimSTM::Mode mode ) :
            IdentityNumber( ( ( ( unitGUID.BaseValue() / 100000uL ) * 1000uL ) + ( unitGUID.BaseValue() % 1000uL ) ) & _IdentityNumberMask ),
            ECUInstance( 0 ),
            Function( function ),
            FunctionInstance( functionInstance ),
            // Fixed at '0'
            Device( HamJet::Types::ISO11783Types::DeviceClass::Reserved2000 ),
            Mode( mode )
        { }

        const uint32_t IdentityNumber;
        const uint8_t ECUInstance;
        const uint8_t Function;
        // May be changed by configuration after initial set-up (such as by Parameters)
        uint8_t FunctionInstance;
        const HamJet::Types::ISO11783Types::DeviceClass Device;

        // May be changed by configuration after initial set-up (such as by Parameters)
        AddressClaimSTM::Mode Mode;


        /// Fill in an AddressClaimed PG message from the data
        void FillInClaim( HamJet::Protocols::ISO11783Protocol::AddressClaimed& addressClaimedPG, bool isHoldingAddress ) const;

        /// Build the 64-bit NAME from the data
        uint64_t Name( bool isHoldingAddress ) const;

        /// Build the 64-bit NAME from a AddressClaimed PG message
        static uint64_t Name( const HamJet::Protocols::ISO11783Protocol::AddressClaimed& addressClaimedPG );

        /// Attempt to extract the Unit GUID (as much as possible), the Node Number, and the App Type from a received Address Claim message with
        /// the NAME Data in "HJ" Format.
        /// NOTE that the Identity Number only carries the lower 21-bits of the Unit GUID.
        ///
        /// @return     True if NAME could be de-constructed, False if not (Fields should still be checked for validity)
        ///
        static bool Deconstruct( const HamJet::Protocols::ISO11783Protocol::AddressClaimed& addressClaimedPG,
                                 HamJet::Types::HJTypes::GUID28& unitGUID, HamJet::Types::HJTypes::NodeNumber& nodeNumber,
                                 HamJet::Types::HJTypes::AppType& appType );


        // This bit is meaningless for us... In ALL use-cases...
        static constexpr uint8_t DeviceInstance = HamJet::Types::ISO11783Types::DeviceClassInstance::Minimum;
        // We have our OWN Manufacturer Code!!!
        static constexpr HamJet::Types::ISO11783Types::ManufacturerCode Manufacturer = HamJet::Types::ISO11783Types::ManufacturerCode::HamiltonJet;
        // Set to the 'Marine' industry group
        static constexpr HamJet::Types::ISO11783Types::IndustryGroup IndustryGroup = HamJet::Types::ISO11783Types::IndustryGroup::Marine;

    private:
        static constexpr uint32_t _IdentityNumberMask = ( 1 << HamJet::Types::ISO11783Types::IdentityNumber::Width ) - 1;
    };

}
