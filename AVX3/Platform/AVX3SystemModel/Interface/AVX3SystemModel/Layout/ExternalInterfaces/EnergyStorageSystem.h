/// An Energy Storage System in the System Model
/// Owns sources describing the ESS status.
/// May be owned by either an Energy Storage System or a Remote Controller
/// (to provider aggregated vessel-wide feedback).
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Math/Arithmetic.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
// Forward declaration of classes referenced by this class
class Node;
class ElectricalSystem;


class EnergyStorageSystem : public ChildSystemFunction<ElectricalSystem>
{
private:
    struct EnergyStorageSystemStatusSources
    {
        EnergyStorageSystemStatusSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageShorter> StateOfCharge;
        GroupedAutoSource<HamJet::Types::HJTypes::PowerUltraHighBipolar> DischargePower;
        GroupedAutoSource<HamJet::Types::HJTypes::EnergyStorageSystemStatus> BatteryStatus;
        GroupedAutoSource<HamJet::Types::HJTypes::TimeIntervalSuperHighShortish> TimeRemainingAtCurrentDischargePower;
        GroupedAutoSource<HamJet::Types::HJTypes::TimeIntervalSuperHighShortisher> TimeToFullCharge;
        GroupedAutoSource<HamJet::Types::HJTypes::BatteryChargeLevel> ChargeLevel;
        GroupedAutoSource<bool> HasFault;
    };

public:
    EnergyStorageSystem();

    /// @see ISystemOwner::Tick()
    ///
    void Tick() override;

    /// Source Owners must host Visitors of BaseSource& for all of the Sources
    /// and other Source Owners they own.
    /// @see ISystemOwner::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    /// Properties
    /// Convenient accessor for the scope - this is the Scope of the parent Electrical System,
    /// or Vessel if the parent is a RemoteDemandController
    ///
    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const;

    /// How many string-groups are there?
    /// A string-group consists of one DC-DC converter and one or more strings
    ///
    uint8_t StringGroupCount() const { return _stringGroupCount; }
    void SetStringGroupCount( uint8_t count ) { _stringGroupCount = count; }

    /// What is the number of strings *total* in this Energy Storage System?
    ///
    uint8_t StringCount() const { return _totalStringCount; }

    /// What is the number of strings for the string group given?
    ///
    uint8_t StringCountInGroup( uint8_t stringGroupIndex ) const;

    /// Given the index of a string (relative to the whole ESS), returns which String Group it belongs to.
    ///
    uint8_t StringGroupContaining( uint8_t stringIndex ) const;

    /// Set the *total* number of strings contained in this Energy Storage System
    ///
    void SetTotalStringCount( uint8_t count ) { _totalStringCount = count; }

    /// Set the *nominal* number of strings contained in each String Group.
    /// All String Groups in this Energy Storage System are assumed to have this number of strings each,
    /// except the last one, which contains whatever remains (which may be fewer, greater than, or equal to the nominal).
    ///
    /// For example, using a maximum of 2 strings per group, we support cases like:
    /// 4 strings, all nominal, either in 4 string groups (1, 1, 1, 1) or 2 string groups (2, 2)
    /// 5 strings, the last group is odd one out. Either in 3 string groups (2, 2, 1) or 4 string groups (1, 1, 1, 2)
    ///
    /// We do not support arrangements where multiple string groups are the odd ones out, or where the odd one out is not the last.
    /// This assumption needs to be verified by the caller when setting the counts.
    ///
    void SetNominalStringCountPerGroup( uint8_t count ) { _nominalStringCountPerGroup = count; }

    /// How many physical Stacks are there?
    ///
    uint8_t StackCount() const { return _stackCount; }
    void SetStackCount( uint8_t count ) { _stackCount = count; }

    // Sources
    // All of these sources are optional!

    // Energy Storage System Status Sources
    const Source<HamJet::Types::HJTypes::PercentageShorter>& StateOfCharge() const;
    const Source<HamJet::Types::HJTypes::PowerUltraHighBipolar>& DischargePower() const;
    const Source<HamJet::Types::HJTypes::EnergyStorageSystemStatus>& BatteryStatus() const;
    const Source<HamJet::Types::HJTypes::TimeIntervalSuperHighShortish>& TimeRemainingAtCurrentDischargePower() const;
    const Source<HamJet::Types::HJTypes::TimeIntervalSuperHighShortisher>& TimeToFullCharge() const;
    const Source<HamJet::Types::HJTypes::BatteryChargeLevel>& ChargeLevel() const;
    const Source<bool>& HasFault() const;
    void AddEnergyStorageSystemStatusSources( HamJet::RTE::Memory::Heap& sourceHeap );
    static constexpr uint32_t SizeOfEnergyStorageSystemStatusSources = sizeof( EnergyStorageSystemStatusSources );

    // Source Updaters - Update Sources by processing incoming messages
    // ALL must be 'static' so they are removed if not used!
    static void Update( const HamJet::Protocols::AVX3Protocol::EnergyStorageSystemStatus& message,
        AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

private:

    // Triggers
    /// Indicates, to any handlers, that the Energy Storage System sources have been updated or have been 'Ticked'

    /// @attribute Trigger(EnergyStorageSystemStatusUpdated, Function)
    ///
    static void EnergyStorageSystemStatusUpdated( EnergyStorageSystem& ess, const SourceEvents& eventFlags );

    // Properties
    uint8_t _stringGroupCount = 0;
    uint8_t _totalStringCount = 0;
    uint8_t _nominalStringCountPerGroup = 0;
    uint8_t _stackCount = 0;

    // Sources
    AVX3PotentialSourceData _essStatusGroupData;
    EnergyStorageSystemStatusSources* _pessStatusSources;
};

}
