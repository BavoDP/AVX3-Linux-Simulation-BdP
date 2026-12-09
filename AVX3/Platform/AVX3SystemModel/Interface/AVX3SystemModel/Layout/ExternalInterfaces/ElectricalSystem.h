/// An Electrical System in the System Model - owned by an Electrical System Interface.
/// The Electrical System Interface System Function models the AVX interface to the external
/// electrical system, while the Electrical System (this class) models the external system itself.
/// A single Electrical System Interface may interface multiple Electrical Systems
/// (though presently only one).
///
/// The Electrical System has an Electrical System Scope (usually Vessel or Port or Starboard),
/// and may have a child Energy Storage System.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Collections/Array.h"
#include "AVX3SystemModel/Layout/RemoteController.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
// Forward declaration of classes referenced by this class
class EnergyStorageSystem;
class ElectricalSystemInterface;


// Note that this would be a ChildSystemFunction, apart from the fact that
// it can be owned by *either* an ElectricalSystemInterface or a RemoteController.
class ElectricalSystem : public ISystemFunction
{
private:
    struct ElectricalSystemStatusSources
    {
        ElectricalSystemStatusSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<uint16_t> ShoreChargingInletStatusFlags;
        static_assert( SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem == 1,
                       "To support multiple Inlets per Electrical System, we need to track the Shore Charging State individually." );
        GroupedAutoSource<HamJet::Types::HJTypes::ShoreChargingChargeState> ShoreChargingState;
        GroupedAutoSource<HamJet::Types::HJTypes::PowerUltraHighBipolar> ShoreChargingChargePower;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> DCLinkStatus;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> SwitchboardAvailability;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> GensetAvailability;
        GroupedAutoSource<HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus> StartStopStatus;
        GroupedAutoSource<HamJet::Types::AVX3Types::ElectricalSystemPowerMode> PowerMode;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> GensetWarmUpStatus;
    };

public:
    ElectricalSystem( HamJet::Types::HJTypes::ElectricalSystemScope scope );

    /// @see ISystemFunction::Tick()
    void Tick() override;

    /// @see ISystemFunction::BoundUnit()
    const Unit* BoundUnit() const override;

    /// Source Owners must host Visitors of BaseSource& for all of the Sources
    /// and other Source Owners they own.
    /// @see ISourceOwner::IHost::Host()
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    // Properties
    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const { return _scope; }

    uint8_t ElectricalControlSystemCount() const { return _electricalControlSystemCount; }
    void SetElectricalControlSystemCount( uint8_t count ) { _electricalControlSystemCount = count; }


    uint8_t GensetCount() const { return _gensetCount; }
    void SetGensetCount( uint8_t count ) { _gensetCount = count; }

    // All Gensets must have the same number of inverters: This is the count *per* genset, not per Electrical System.
    uint8_t GensetInverterCount() const { return _gensetInverterCount; }
    void SetGensetInverterCount( uint8_t count ) { _gensetInverterCount = count; }

    uint8_t HouseLoadCount() const { return _houseLoadCount; }
    void SetHouseLoadCount( uint8_t count ) { _houseLoadCount = count; }

    // All House Load must have the same number of inverters: This is the count *per* House Load
    uint8_t HouseLoadInverterCount() const { return _houseLoadInverterCount; }
    void SetHouseLoadInverterCount( uint8_t count ) { _houseLoadInverterCount = count; }

    // All House Load must have the same number of converters: This is the count *per* House Load
    uint8_t HouseLoadConverterCount() const { return _houseLoadConverterCount; }
    void SetHouseLoadConverterCount( uint8_t count ) { _houseLoadConverterCount = count; }

    // NOTE: CURRENTLY (this comment may become a lie, but it's still worth the note)
    // only populated for Electrical Systems that are linked to an Electrical System Interface.
    // This is fine as the only CURRENT usage explicitly loops through these only.
    // When this models an aggregated Electrical System and is linked to a Remote Controller, this value is not set.
    uint8_t ShoreChargingInletCount() const { return _shoreChargingInletCount; }
    void SetShoreChargingInletCount( uint8_t count ) { _shoreChargingInletCount = count; }

    uint8_t OnBoardChargerCount() const { return _onBoardChargerCount; }
    void SetOnBoardChargerCount( uint8_t count ) { _onBoardChargerCount = count; }

    // Electrical System Status Sources
    const Source<uint16_t>& ShoreChargingInletStatusFlags() const;
    const Source<HamJet::Types::HJTypes::ShoreChargingChargeState>& ShoreChargingState() const;
    const Source<HamJet::Types::HJTypes::PowerUltraHighBipolar>& ShoreChargingChargePower() const;
    const Source<HamJet::Types::HJTypes::Discrete>& DCLinkStatus() const;
    const Source<HamJet::Types::HJTypes::Discrete>& SwitchboardAvailability() const;
    const Source<HamJet::Types::HJTypes::Discrete>& GensetAvailability() const;
    const Source<HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus>& StartStopStatus() const;
    const Source<HamJet::Types::AVX3Types::ElectricalSystemPowerMode>& PowerMode() const;
    const Source<HamJet::Types::HJTypes::Discrete>& GensetWarmUpStatus() const;

    void AddElectricalSystemStatusSources( HamJet::RTE::Memory::Heap& sourceHeap );
    static constexpr uint32_t SizeOfElectricalSystemStatusSources = sizeof( ElectricalSystemStatusSources );

    // Shore Charging Lock Count Sources
    const Source<HamJet::Types::HJTypes::ValidatedUInt16>& ShoreChargingPlugLockCount( uint32_t index ) const;

    // These Sources are only populated via the Electrical System Interface directly,
    // not the aggregated Electrical System provided by the Remote Controller.
    void AddShoreChargingPlugLockCountSources( HamJet::RTE::Memory::Heap& sourceHeap );
    static_assert( SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem == 1,
                   "Change ShoreChargingPlugLockCountSources to be HamJet::RTE::Collections::FixedSizeArray<AutoSource<HamJet::Types::HJTypes::ValidatedUInt16>" );
    // PENDING - Using a single AutoSource rather than an array of one to avoid needing to add placement new[] and delete[] to Heap
    using ShoreChargingPlugLockCountSources = AutoSource<HamJet::Types::HJTypes::ValidatedUInt16>;
    static constexpr uint32_t SizeOfShoreChargingPlugLockCountSources = sizeof( ShoreChargingPlugLockCountSources );

    // Model
    // May be owned by either an Electrical System Interface or a Remote Controller
    // Only one of the accessors will return a non-null pointer
    void SetParentElectricalSystemInterface( ElectricalSystemInterface& parentSystem );
    ElectricalSystemInterface* ParentElectricalSystemInterface() const { return _pparentElectricalSystemInterface; }

    void SetParentRemoteController( RemoteController& parentSystem );
    RemoteController* ParentRemoteController() const { return _pparentRemoteController; }

    void LinkSourceOwner( AVX3::EnergyStorageSystem& sourceOwner );
    AVX3::EnergyStorageSystem* EnergyStorageSystem() const { return _pess; }

    // Source Updaters - Update Sources by processing incoming messages
    // ALL must be 'static' so they are removed if not used!
    static void Update( const HamJet::Protocols::AVX3Protocol::ElectricalSystemStatus& message,
                        AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

    static void Update( const HamJet::Protocols::AVX3Protocol::ElectricalSystemCounters& message,
                        AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

private:
    // Triggers:
    /// @attribute Trigger(ElectricalSystemStatusUpdated, Function)
    ///
    static void ElectricalSystemStatusUpdated( ElectricalSystem& electricalSystem, const SourceEvents& eventFlags );

    /// @attribute Trigger(ShoreChargingLockCountUpdated, Function)
    ///
    static void ShoreChargingLockCountUpdated( ElectricalSystem& electricalSystem, const SourceEvents& eventFlags );

    // Properties
    HamJet::Types::HJTypes::ElectricalSystemScope _scope;
    uint8_t _electricalControlSystemCount = 0;
    uint8_t _gensetCount = 0;
    uint8_t _gensetInverterCount = 0;
    uint8_t _houseLoadCount = 0;
    uint8_t _houseLoadInverterCount = 0;
    uint8_t _houseLoadConverterCount = 0;
    uint8_t _shoreChargingInletCount = 0;
    uint8_t _onBoardChargerCount = 0;

    // Sources
    AVX3PotentialSourceData _electricalSystemStatusGroupData;
    ElectricalSystemStatusSources* _pelectricalSystemStatusSources;
    ShoreChargingPlugLockCountSources* _pshoreChargingPlugLockCountSources;

    // Model
    ElectricalSystemInterface* _pparentElectricalSystemInterface;
    RemoteController* _pparentRemoteController;
    AVX3::EnergyStorageSystem* _pess;
};

}
