/// Electric Machine Interface
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
// Forward declaration of classes referenced by this class
class Node;
class PropulsionLine;


/// Collection of Electric-Machine sources
/// Grouped together so they can be added or left out as a group
struct ElectricMachineSources
{
public:
    explicit ElectricMachineSources( AVX3PotentialSourceData& groupedSourceData );

    GroupedAutoSource<HamJet::Types::HJTypes::ElectricMachineMode> ModeFeedback;
    GroupedAutoSource<HamJet::Types::HJTypes::RPMBipolar> RPMFeedback;
    GroupedAutoSource<HamJet::Types::HJTypes::PowerUltraHighBipolar> PowerFeedback;
    GroupedAutoSource<HamJet::Types::HJTypes::TorqueBipolar> TorqueFeedback;
    GroupedAutoSource<bool> OffModeIsAvailable;
    GroupedAutoSource<bool> RPMModeIsAvailable;
    GroupedAutoSource<bool> PowerModeIsAvailable;
    GroupedAutoSource<bool> TorqueModeIsAvailable;
    GroupedAutoSource<bool> GearboxInterlock;
    GroupedAutoSource<bool> InLocal;
    GroupedAutoSource<bool> PowerLimitIsActive;
};


/// Electric Machine Interface
/// Owns Sources for the Electric Machine interface
/// and is linked to a PropulsionLine (which is bound to a PCU) BUT is bound to its own ESIU.
///
class ElectricMachineInterface : public SystemFunction
{
public:
    ElectricMachineInterface();

    /// @see ISystemFunction::Tick()
    void Tick() override;

    /// Source Owners must host Visitors of BaseSource& for all of the Sources
    /// and other Source Owners they own.
    /// @see ISystemFunction::IHost::Host()
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


    // Properties
    void SetInverterCount( HamJet::Types::HJTypes::CountShorter count ) { _inverterCount = count; }
    HamJet::Types::HJTypes::CountShorter InverterCount() const { return _inverterCount; }


    // Sources
    // Note that ALL sources are optional. This is because some nodes just need to build an Electric Machine Interface
    // to link it to the ElectricalSystemInterface
    const Source<HamJet::Types::HJTypes::ElectricMachineMode>& ModeFeedback() const;
    // This non-const overload is only required to allow the Unit Tests to "cheat":
    Source<HamJet::Types::HJTypes::RPMBipolar>& RPMFeedback();
    const Source<HamJet::Types::HJTypes::RPMBipolar>& RPMFeedback() const;
    const Source<HamJet::Types::HJTypes::PowerUltraHighBipolar>& PowerFeedback() const;
    const Source<HamJet::Types::HJTypes::TorqueBipolar>& TorqueFeedback() const;
    const Source<bool>& OffModeIsAvailable() const;
    const Source<bool>& RPMModeIsAvailable() const;
    const Source<bool>& PowerModeIsAvailable() const;
    const Source<bool>& TorqueModeIsAvailable() const;
    const Source<bool>& GearboxInterlock() const;
    const Source<bool>& InLocal() const;
    const Source<bool>& PowerLimitIsActive() const;
    void AddElectricMachineSources( HamJet::RTE::Memory::Heap& sourceHeap );
    static const uint32_t SizeOfElectricMachineSources = sizeof( ElectricMachineSources );

    // Model
    void SetParent( PropulsionLine& parent ) { _pparent = &( parent ); }
    PropulsionLine* Parent() { return _pparent; }
    const PropulsionLine* Parent() const{ return _pparent; }

    void SetProviderElectricalSystemInterface( ElectricalSystemInterface* pprovider ) { _pproviderInterface = pprovider; }
    const ElectricalSystemInterface* ProviderElectricalSystemInterface() const { return _pproviderInterface; }


    // Source Updaters - Update Sources by processing incoming messages
    // ALL must be 'static' so they are removed if not used!

    /// Update ElectricMachineInterface-related Sources by processing ElectricMachineInterface messages
    /// (expected from ESIUControlInterface Nodes)
    static void UpdateElectricMachineFeedbackSources( const HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message,
        AVX3::Node* psourceNode, uint8_t sourceNetwork );

private:
    // Triggers

    /// Indicates, to any handlers, that the Electric Machine Feedback sources have been updated,
    /// or have been 'Ticked'
    ///
    /// @attribute Trigger(ElectricMachineFeedbackUpdated, Function)
    ///
    static void ElectricMachineFeedbackUpdated( ElectricMachineInterface& owner, const SourceEvents& eventFlags );


    // Properties
    HamJet::Types::HJTypes::CountShorter _inverterCount;

    // Sources
    AVX3PotentialSourceData _feedbackData;
    ElectricMachineSources* _pelectricMachineSources;

    // Model
    PropulsionLine* _pparent;
    ElectricalSystemInterface* _pproviderInterface;
};

}
