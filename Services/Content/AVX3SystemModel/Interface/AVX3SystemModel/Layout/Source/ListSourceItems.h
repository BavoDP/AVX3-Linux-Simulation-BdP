/// Classes used as Items in List Sources.
///
/// All List Source Types ("T"s in ListSource<T>) must derive from ListSourceItem.
/// They must also provide an equality operator (==) and an assignment operator (=).
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3Types/Types.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{

    /// Sub-Code of Notification. Used as a member of NotificationListItem.
    ///
    struct NotificationSubCode
    {
    public:
        NotificationSubCode() :
            AreaIndex( HamJet::Types::HJTypes::AreaIndex::None ),
            ControlStationIndex( HamJet::Types::HJTypes::ControlStationIndex::None ),
            OperatingPositionIndex( HamJet::Types::HJTypes::OperatingPositionIndex::None ),
            ControlSetType( HamJet::Types::HJTypes::ControlSetType::None ),
            ControlSetIndex( HamJet::Types::HJTypes::ControlSetIndex::None ),
            InputTarget( HamJet::Types::HJTypes::InputTarget::None ),
            Location( HamJet::Types::HJTypes::PropulsionLineLocation::Unknown ),
            Mode( HamJet::Types::HJTypes::ControlMode::Invalid ),
            Action( HamJet::Types::HJTypes::ControlAction::Invalid ),
            Instance( HamJet::Types::HJTypes::Instance::None ),
            ElectricalSystemSubCode( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey::Invalid ),
            ElectricalSystemSubCodeIsSystemAndSubSystemBased( false )
        { }

        HamJet::Types::HJTypes::AreaIndex AreaIndex;
        HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex;
        HamJet::Types::HJTypes::OperatingPositionIndex OperatingPositionIndex;
        HamJet::Types::HJTypes::ControlSetType ControlSetType;
        HamJet::Types::HJTypes::ControlSetIndex ControlSetIndex;
        HamJet::Types::HJTypes::InputTarget InputTarget;
        HamJet::Types::HJTypes::PropulsionLineLocation Location;
        HamJet::Types::HJTypes::ControlMode Mode;
        HamJet::Types::HJTypes::ControlAction Action;
        HamJet::Types::HJTypes::Instance Instance;
        HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey ElectricalSystemSubCode;
        bool ElectricalSystemSubCodeIsSystemAndSubSystemBased;

        enum Key : uint32_t
        {
            Invalid = 0,
            None = 0,

            // 0x00000007:
            ControlSetTypeMask =          0b0000'0000'0000'0000'0000'0000'0000'0111,
            // 0x00000038:
            ControlSetMask =              0b0000'0000'0000'0000'0000'0000'0011'1000,
            // 0x000001C0:
            OperatingPositionMask =       0b0000'0000'0000'0000'0000'0001'1100'0000,
            // 0x00000E00:
            ControlStationMask =          0b0000'0000'0000'0000'0000'1110'0000'0000,
            // 0x00007000:
            AreaMask =                    0b0000'0000'0000'0000'0111'0000'0000'0000,

            // Note that Location / Input-Target / Mode+Action use overlapping bits so can't be used
            // in the same SubCode (e.g. LocationAndInstanceTargetBased is impossible)
            // 0x00038000:
            LocationMask =                0b0000'0000'0000'0011'1000'0000'0000'0000,
            // 0x00078000:
            InputTargetMask =             0b0000'0000'0000'0011'1000'0000'0000'0000,
            // 0x00078000:
            ModeMask =                    0b0000'0000'0000'0111'1000'0000'0000'0000,
            // 0x00180000:
            ActionMask =                  0b0000'0000'0001'1000'0000'0000'0000'0000,

            // Note that Instance overlaps with Control-Set Type & Control-Set so can't be used
            // in the same SubCode (e.g. InstanceAndControlBased is impossible)
            // This is also used to carry DP Priority
            // 0x0000001F:
            InstanceMask =              0b0000'0000'0000'0000'0000'0000'0001'1111,

            // Note that for Electrical System related notifications, the Notification Sub-Code contains
            // the Electrical System SubCode Key directly, however we need one extra bit to determine
            // if it is System and Subsystem Instance based or just Instance based.
            // This overlaps with other masks: ElectricalSystemSubCode based notifications are not intended
            // to be mixed with any other sub-code type
            // 0x000007FF:
            ElectricalSystemSubCodeMask = 0b0000'0000'0000'0000'0000'0111'1111'1111,
            // 0x00000800:
            SystemAndSubSystemBased     = 0b0000'0000'0000'0000'0000'1000'0000'0000,

            // Types of Sub-code
            // 0x01000000:
            ControlBased =                0b0000'0001'0000'0000'0000'0000'0000'0000,
            // 0x02000000:
            LocationBased =               0b0000'0010'0000'0000'0000'0000'0000'0000,
            // 0x04000000:
            InputTargetBased =            0b0000'0100'0000'0000'0000'0000'0000'0000,
            // 0x08000000:
            ModeAndActionBased =          0b0000'1000'0000'0000'0000'0000'0000'0000,
            // 0x10000000:
            InstanceBased =               0b0001'0000'0000'0000'0000'0000'0000'0000,
            // 0x20000000:
            ElectricalSystemSubCodeBased =0b0010'0000'0000'0000'0000'0000'0000'0000,

            // 0x03000000:
            ControlAndLocationBased = ControlBased + LocationBased,
            // 0x05000000:
            ControlAndInputTargetBased = ControlBased + InputTargetBased,
            // 0x09000000:
            ControlAndModeAndActionBased = ControlBased + ModeAndActionBased,
            // 0x12000000:
            InstanceAndLocationBased = InstanceBased + LocationBased,

            // 0x3F000000:
            TypeMask = ElectricalSystemSubCodeBased + InstanceBased + ModeAndActionBased + InputTargetBased + LocationBased + ControlBased
        };

        // PENDING - Modify the interface to use AVX3Types::NotificationSubCodeKey

        /// Pack into a 32-bit representation of the Sub-Code.
        ///
        Key CreateKey() const;

        // Create a Control and Location based key
        static Key CreateKey( HamJet::Types::HJTypes::AreaIndex areaIndex,
                              HamJet::Types::HJTypes::ControlStationIndex controlStationIndex,
                              HamJet::Types::HJTypes::OperatingPositionIndex operatingPositionIndex,
                              HamJet::Types::HJTypes::ControlSetType controlSetType,
                              HamJet::Types::HJTypes::ControlSetIndex controlSetIndex,
                              HamJet::Types::HJTypes::PropulsionLineLocation location );

        // Create a Control and Input Target based key
        static Key CreateKey( HamJet::Types::HJTypes::AreaIndex areaIndex,
                              HamJet::Types::HJTypes::ControlStationIndex controlStationIndex,
                              HamJet::Types::HJTypes::OperatingPositionIndex operatingPositionIndex,
                              HamJet::Types::HJTypes::ControlSetType controlSetType,
                              HamJet::Types::HJTypes::ControlSetIndex controlSetIndex,
                              HamJet::Types::HJTypes::InputTarget inputTarget );

        // Create a Control and Mode based key
        static Key CreateKey( HamJet::Types::HJTypes::AreaIndex areaIndex,
                              HamJet::Types::HJTypes::ControlStationIndex controlStationIndex,
                              HamJet::Types::HJTypes::OperatingPositionIndex operatingPositionIndex,
                              HamJet::Types::HJTypes::ControlSetType controlSetType,
                              HamJet::Types::HJTypes::ControlSetIndex controlSetIndex,
                              HamJet::Types::HJTypes::ControlMode mode,
                              HamJet::Types::HJTypes::ControlAction action );

        // Create a Location and Instance based key
        static Key CreateKey( HamJet::Types::HJTypes::PropulsionLineLocation location,
                              HamJet::Types::HJTypes::Instance instance );

        // Create a Location and DP Priority based key
        static Key CreateKey( HamJet::Types::HJTypes::PropulsionLineLocation location,
                              HamJet::Types::HJTypes::DirectPropulsionControlPriority dpPriority );

        // Create a Control based key
        static Key CreateKey( HamJet::Types::HJTypes::AreaIndex areaIndex,
                              HamJet::Types::HJTypes::ControlStationIndex controlStationIndex,
                              HamJet::Types::HJTypes::OperatingPositionIndex operatingPositionIndex,
                              HamJet::Types::HJTypes::ControlSetType controlSetType,
                              HamJet::Types::HJTypes::ControlSetIndex controlSetIndex );

        // Create a Location based key
        static Key CreateKey( HamJet::Types::HJTypes::PropulsionLineLocation location );

        // Create a Mode based key
        static Key CreateKey( HamJet::Types::HJTypes::ControlMode mode,
                              HamJet::Types::HJTypes::ControlAction action );

        // Create an InputTarget based key
        static Key CreateKey( HamJet::Types::HJTypes::InputTarget inputTarget );

        // Create an Electrical System Sub-Code based Key
        static Key CreateKey( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey electricalSystemSubCode,
                              bool electricalSystemSubCodeIsSystemAndSubSystemBased  );


        /// Un-Pack from a 32-bit representation of the Sub-Code.
        ///
        bool UnpackKey( Key key );

        bool UnpackKey( HamJet::Types::AVX3Types::NotificationSubCodeKey key ) { return UnpackKey( (Key) key.BaseValue() ); }

        static bool UnpackKey( Key key,
                               HamJet::Types::HJTypes::AreaIndex& areaIndex,
                               HamJet::Types::HJTypes::ControlStationIndex& controlStationIndex,
                               HamJet::Types::HJTypes::OperatingPositionIndex& operatingPositionIndex,
                               HamJet::Types::HJTypes::ControlSetType& controlSetType,
                               HamJet::Types::HJTypes::ControlSetIndex& controlSetIndex,
                               HamJet::Types::HJTypes::InputTarget& inputTarget,
                               HamJet::Types::HJTypes::PropulsionLineLocation& location,
                               HamJet::Types::HJTypes::ControlMode& mode,
                               HamJet::Types::HJTypes::ControlAction& action,
                               HamJet::Types::HJTypes::Instance& instance,
                               HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey& electricalSystemSubCode,
                               bool& electricalSystemSubCodeIsSystemAndSubSystemBased );

        static NotificationSubCode FromKey( Key key )
        {
            NotificationSubCode code{};
            code.UnpackKey( key );
            return code;
        }

        static NotificationSubCode FromKey( HamJet::Types::AVX3Types::NotificationSubCodeKey key )
        {
            NotificationSubCode code{};
            code.UnpackKey( key );
            return code;
        }


        /// Full equality comparison
        ///
        bool operator == ( const NotificationSubCode& rhs ) const
        {
            // Compare ALL members of the struct for equality
            return ( ( this->AreaIndex == rhs.AreaIndex ) &&
                     ( this->ControlStationIndex == rhs.ControlStationIndex ) &&
                     ( this->OperatingPositionIndex == rhs.OperatingPositionIndex ) &&
                     ( this->ControlSetType == rhs.ControlSetType ) &&
                     ( this->ControlSetIndex == rhs.ControlSetIndex ) &&
                     ( this->InputTarget == rhs.InputTarget ) &&
                     ( this->Location == rhs.Location ) &&
                     ( this->Mode == rhs.Mode ) &&
                     ( this->Action == rhs.Action ) &&
                     ( this->Instance == rhs.Instance ) &&
                     ( this->ElectricalSystemSubCode == rhs.ElectricalSystemSubCode ) &&
                     ( this->ElectricalSystemSubCodeIsSystemAndSubSystemBased == rhs.ElectricalSystemSubCodeIsSystemAndSubSystemBased ) );
        }

        /// Full non-equality comparison
        ///
        bool operator != ( const NotificationSubCode& rhs ) const
        {
            return !(*this == rhs);
        }
    };

    /// ListSourceItem for an AVX3 Notification
    ///
    struct NotificationListItem : public ListSourceItem
    {
        HamJet::Types::AVX3Types::NotificationID ID;
        bool AcknowledgeRequired;
        bool Healed;
        bool Superseded;
        NotificationSubCode SubCode;
        uint8_t TriggerID;

        /// Pack into a 64-bit representation of the Notification + Sub-Code.
        ///
        uint64_t CreateKey();

        static uint64_t CreateKey( HamJet::Types::AVX3Types::NotificationID id, NotificationSubCode::Key subCode );

        static bool UnpackKey( uint64_t key,
            HamJet::Types::AVX3Types::NotificationID& id,
            NotificationSubCode::Key& subCode );

        // Note IsActive() should only be called in Tick.
        // The first time expiry is checked and it hasn't been updated,
        // it will set Acknowledged and Healed true as this is likely what has happened,
        // and will give higher up classes a chance to process this.
        // It will only be "Inactive" and therefore removed on the next Tick.
        bool IsActive( uint32_t itemTimeout ) override
        {
            if ( !AcknowledgeRequired && Healed )
            {
                return false;
            }
            else if ( !ListSourceItem::IsActive( itemTimeout ) )
            {
                // Haven't seen an update in too long
                AcknowledgeRequired = false;
                Healed = true;
                return true;
            }
            else
            {
                return true;
            }
        }

        /// Partial equality comparison - suitable for 'Is A Match'.
        /// Operator == compares just the identity portion of the struct.
        /// IMPORTANT: Note that != and == are not inverses of each other!
        ///
        bool operator == ( const NotificationListItem& other )
        {
            return ( this->ID == other.ID ) &&
                   ( this->SubCode == other.SubCode );
        }

        /// FULL non-equality comparison - suitable for 'Is Different'.
        /// Operator != compares all elements in this struct and is used by ListSource::Update() to
        /// determine when a value has changed.
        /// IMPORTANT: Note that != and == are not inverses of each other!
        ///
        bool operator != ( const NotificationListItem& other )
        {
            return ( this->ID != other.ID ) ||
                   ( this->AcknowledgeRequired != other.AcknowledgeRequired ) ||
                   ( this->Healed != other.Healed ) ||
                   ( this->SubCode != other.SubCode ) ||
                   ( this->Superseded != other.Superseded ) ||
                   ( this->TriggerID != other.TriggerID );
        }
    };


    /// ListSourceItem for an AVX3 Error
    /// NOTE that Errors don't get 'Healed' - they just fade away...
    ///
    template<typename SubCodeType, typename IDType>
    struct BaseErrorListItem : public ListSourceItem
    {
        IDType ID;
        SubCodeType SubCode;

        /// Partial equality comparison - suitable for 'Is A Match'.
        /// Operator == compares just the identity portion of the struct.
        /// IMPORTANT: Note that in this case != and == are inverses of each other, but this is not
        /// expected by design.
        ///
        bool operator == ( const BaseErrorListItem<SubCodeType, IDType>& other )
        {
            return ( this->ID == other.ID ) &&
                   ( this->SubCode == other.SubCode );
        }

        /// FULL non-equality comparison - suitable for 'Is Different'
        /// Operator != compares all elements in this struct and is used by ListSource::Update() to
        /// determine when a value has changed.
        /// IMPORTANT: Note that in this case != and == are inverses of each other, but this is not
        /// expected by design.
        ///
        bool operator != ( const BaseErrorListItem<SubCodeType, IDType>& other )
        {
            return ( this->ID != other.ID ) ||
                   ( this->SubCode != other.SubCode );
        }
    };

    using ErrorListItem = BaseErrorListItem<uint8_t, uint8_t>;
    using ExtendedErrorListItem = BaseErrorListItem<uint16_t, uint16_t>;
    // Surely we'll never need a "VeryExtendedErrorListItem"!


    /// ListSourceItem for an AVX3 "Unit Status"
    ///
    struct UnitStatusListItem : public ListSourceItem
    {
        HamJet::Types::AVX3Types::UnitType UnitType;
        HamJet::Types::HJTypes::GUID28 UnitGUID;
        HamJet::Types::AVX3Types::UnitStatus Status;
        HamJet::Types::AVX3Types::SystemContext SystemContext;
        HamJet::Types::AVX3Types::NetworkContext NetworkContext;

        /// Partial equality comparison - suitable for 'Is A Match'.
        /// Operator == compares just the identity portion of the struct.
        /// IMPORTANT: Note that != and == are not inverses of each other!
        ///
        /// The System Context and the Status can change with it still being the same Unit.
        /// But the same Type and GUID needs to show up on each NetworkContext that it's being reported on,
        /// as a Unit that is moved will be Missing on one Network and Unexpected on another.
        ///
        bool operator == ( const UnitStatusListItem& other )
        {
            return ( ( this->UnitType == other.UnitType ) &&
                     ( this->UnitGUID == other.UnitGUID ) &&
                     ( this->NetworkContext == other.NetworkContext ) );
        }

        /// FULL non-equality comparison - suitable for 'Is Different'
        /// Operator != compares all elements in this struct and is used by ListSource::Update() to
        /// determine when a value has changed.
        /// IMPORTANT: Note that != and == are not inverses of each other!
        ///
        bool operator != ( const UnitStatusListItem& other )
        {
            return ( ( this->UnitType != other.UnitType ) ||
                     ( this->UnitGUID != other.UnitGUID ) ||
                     ( this->SystemContext != other.SystemContext ) ||
                     ( this->NetworkContext != other.NetworkContext ) ||
                     ( this->Status != other.Status ) );
        }
    };

}
// namespace HamJet::Models::SystemModels::AVX3
