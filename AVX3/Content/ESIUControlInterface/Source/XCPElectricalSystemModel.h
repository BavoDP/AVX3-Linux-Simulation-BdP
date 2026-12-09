/// A basic system model for a third-party electrical system interfaced over XCP
///
#pragma once

#include <stdint.h>
#include "XCTypes/Types.h"

#include "SystemModelBase/NonRedundantSource.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ISystemFunction.h"
#include "HamRTime/Patterns/Visitor.h"
#include "HamRTime/Collections/Flags.h"
#include "XCProtocol/Protocol.h"
#include "HamRTime/Collections/Vector.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "SystemModelBase/SystemModel.h"
#include "SystemModelBase/SourceStatus.h"
#include "AVX3NodeRecords/ESIUControlInterfaceNodeRecord.h"

namespace AVX3::XCPElectricalSystemModel
{

// Necessary forward defines
class ElectricalSystemModel;
class ElectricPropulsionLine;
class ElectricalSystemController;
class EnergyStorageSystem;


// Import some System Model base classes into this namespace - this makes everything much less verbose
using HamJet::Models::System::IModelItem;
using HamJet::Models::System::GenericSource;
using HamJet::Models::System::ITickingSystemFunction;
using HamJet::Models::System::SourceEvents;


static constexpr uint32_t ModelTickPeriod = 100;
static constexpr uint32_t MaximumElectricPropulsionLines = AVX3::ESIUControlInterfaceNodeRecord::BindingSection::XCPElectricalSystemSection::MaximumElectricPropulsionLineCount;
static constexpr uint32_t MaximumEnergyStorageSystems = 1;
static constexpr uint32_t MaximumElectricalSystemControllers = 1;


// Aliases for source, vector and flags types used in this system model
using XCPSourceData = HamJet::Models::System::NonRedundantSourceData<ElectricalSystemModel, ModelTickPeriod>;

template<typename T>
using XCPSource = HamJet::Models::System::BasicNonRedundantSource<XCPSourceData, T>;

template<typename T>
using FlagsXCPSource = HamJet::Models::System::UnDiagnosableNonRedundantSource<XCPSourceData, T, false>;

template<typename T, uint32_t Capacity>
using ReferenceVector = HamJet::RTE::Collections::ReferenceVector<T, Capacity>;

using ElectricPropulsionLineMap = HamJet::Models::System::PropulsionLineSpecific<ElectricPropulsionLine*>;
using ElectricPropulsionLineVector = ReferenceVector<ElectricPropulsionLine, MaximumElectricPropulsionLines>;

using EnergyStorageSystemVector = ReferenceVector<EnergyStorageSystem, MaximumEnergyStorageSystems>;

// 64 bit Flags sources don't currently support diagnostics, and any value
// is assumed to be valid.
using ElectricalSystemFaultFlags = HamJet::RTE::Collections::Flags64<HamJet::Types::XCTypes::ElectricalSystemFaultFlagID>;
using ElectricPropulsionFaultFlags = HamJet::RTE::Collections::Flags64<HamJet::Types::XCTypes::ElectricPropulsionFaultFlagID>;


/// Top level class for the XCP Electrical System Model
///
class ElectricalSystemModel : public HamJet::Models::System::SystemModel
{
public:
    explicit ElectricalSystemModel( HamJet::Types::HJTypes::ElectricalSystemScope scope ) :
        _pelectricalSystemController{ nullptr },
        _scope{ scope }
    {}

    /// Clear the model to an original state (empty all the Lists).
    /// Doesn't have to do anything else - everything is constructed from new every time.
    ///
    void Clear() override;

    /// Tick the model
    ///
    void Tick();

    /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
    /// and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    // Properties
    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const { return _scope; }
    void SetScope( HamJet::Types::HJTypes::ElectricalSystemScope scope ) { _scope = scope; }


    // Model
    ElectricPropulsionLine* FindElectricPropulsionLine( uint32_t index );
    const ElectricPropulsionLine* FindElectricPropulsionLine( uint32_t index ) const;
    ElectricPropulsionLine* FindElectricPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location );
    const ElectricPropulsionLine* FindElectricPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;

    AVX3::XCPElectricalSystemModel::ElectricalSystemController* ElectricalSystemController() { return _pelectricalSystemController; }
    const AVX3::XCPElectricalSystemModel::ElectricalSystemController* ElectricalSystemController() const { return _pelectricalSystemController; }
    void SetElectricalSystemController( AVX3::XCPElectricalSystemModel::ElectricalSystemController& electricalSystemController )
    {
        _pelectricalSystemController = &electricalSystemController;
    }

    const ElectricPropulsionLineVector& ElectricPropulsionLines() const { return _electricPropulsionLines; }
    void AddElectricPropulsionLine( ElectricPropulsionLine& pline );

    AVX3::XCPElectricalSystemModel::EnergyStorageSystem* EnergyStorageSystem() { return _penergyStorageSystem; }
    const AVX3::XCPElectricalSystemModel::EnergyStorageSystem* EnergyStorageSystem() const { return _penergyStorageSystem; }
    void SetEnergyStorageSystem( AVX3::XCPElectricalSystemModel::EnergyStorageSystem& energyStorageSystem )
    {
        _penergyStorageSystem = &energyStorageSystem;
    }


private:
    AVX3::XCPElectricalSystemModel::ElectricalSystemController*  _pelectricalSystemController;
    AVX3::XCPElectricalSystemModel::EnergyStorageSystem*  _penergyStorageSystem;

    // Properties
    HamJet::Types::HJTypes::ElectricalSystemScope _scope;

    ElectricPropulsionLineMap _electricPropulsionLineMap;
    ElectricPropulsionLineVector _electricPropulsionLines;
};


/// Model item representing the Electrical System Controller
/// In XCP its only function is as a source of faults
///
class ElectricalSystemController : public ITickingSystemFunction
{
public:
    ElectricalSystemController() :
        _faults{},
        _pparent{ nullptr }
    {}

    /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
    /// and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    void Tick() override;

    // Sources
    const GenericSource<ElectricalSystemFaultFlags>& Faults() const { return _faults; }
    GenericSource<ElectricalSystemFaultFlags>& Faults() { return _faults; }

    // Model
    void SetParent( ElectricalSystemModel& parent );
    ElectricalSystemModel* ParentSystem() const { return _pparent; }

    /// Source updaters
    /// Note that unlike in the AVX3 System Model these are NOT static because without the unit
    /// binding there's no way for a static method to locate the correct instance, so we leave that
    /// up to the message handler which has access to the whole model

    /// Update Electrical System Fault related Sources by processing ElectricalSystemFaults messages
    ///
    void UpdateElectricalSystemFaultSources( const HamJet::Protocols::XCProtocol::ElectricalSystemFaults& message, bool pullTrigger );

private:
    /// Indicates, to any handlers, that the Electrical System Faults sources have
    /// been updated, or have been 'Ticked'
    ///
    /// @attribute Trigger(XCPElectricalSystemFaultsUpdated, Function)
    ///
    static void ElectricalSystemFaultsUpdated( ElectricalSystemController& electricalSystemController, const SourceEvents& eventFlags );

    // Sources
    FlagsXCPSource<ElectricalSystemFaultFlags> _faults;

    // Model
    ElectricalSystemModel* _pparent;
};


/// Model item representing the Electrical System Controller
/// Contains sources for electric-machine feedback and faults
///
class ElectricPropulsionLine : public ITickingSystemFunction
{
public:
    explicit ElectricPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location );

    /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
    /// and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    void Tick() override;

    // Properties
    HamJet::Types::HJTypes::PropulsionLineLocation Location() const { return _location; }

    // Sources
    const GenericSource<ElectricPropulsionFaultFlags>& Faults() const { return _faults; }
    GenericSource<ElectricPropulsionFaultFlags>& Faults() { return _faults; }

    GenericSource<HamJet::Types::XCTypes::ElectricMachineMode>& ElectricMachineModeFeedback() { return _electricMachineModeFeedback; }
    GenericSource<HamJet::Types::XCTypes::RPMBipolar>& ElectricMachineRPMFeedback() { return _electricMachineRPMFeedback; }

    GenericSource<bool>& PTIModeActive() { return _ptiModeActive; }
    GenericSource<bool>& PTOModeActive() { return _ptoModeActive; }

    GenericSource<bool>& GearboxInterlock() { return _gearboxInterlock; }
    GenericSource<bool>& ElectricModeAvailable() { return _electricModeAvailable; }
    GenericSource<bool>& GenerationModeAvailable() { return _generationModeAvailable; }

    void SetParent( ElectricalSystemModel& parent );
    ElectricalSystemModel* ParentSystem() const { return _pparent; }

    /// Source updaters
    /// Note that unlike in the AVX3 System Model these are NOT static because without the unit
    /// binding there's no way for a static method to locate the correct instance, so we leave that
    /// up to the message handler which has access to the whole model

    /// Update Electric Machine related Sources by processing ElectricMachineFeedback messages
    ///
    void UpdateElectricMachineSources( const HamJet::Protocols::XCProtocol::ElectricMachineFeedback& message, bool pullTrigger );

    /// Update Electric Machine related Sources by processing ElectricMachineFeedbackFlagBased messages
    ///
    void UpdateElectricMachineSources( const HamJet::Protocols::XCProtocol::ElectricMachineFeedbackFlagBased& message, bool pullTrigger );

    /// Update Electrical Propulsion Fault related Sources by processing ElectricPropulsionFaults messages
    ///
    void UpdateElectricPropulsionFaultSources( const HamJet::Protocols::XCProtocol::ElectricPropulsionFaults& message, bool pullTrigger );

private:
    /// Indicates, to any handlers, that the Electric Propulsion sources have
    /// been updated, or have been 'Ticked'
    ///
    /// @attribute Trigger(XCPElectricPropulsionFaultsUpdated, Function)
    ///
    static void ElectricPropulsionFaultsUpdated( ElectricPropulsionLine& electricPropulsionLine, const SourceEvents& eventFlags );

    /// Indicates, to any handlers, that the Electric Machine Feedback sources have
    /// been updated, or have been 'Ticked'
    ///
    /// @attribute Trigger(XCPElectricMachineFeedbackUpdated, Function)
    ///
    static void ElectricMachineFeedbackUpdated( ElectricPropulsionLine& electricPropulsionLine, const SourceEvents& eventFlags );

    /// Indicates, to any handlers, that the Mode Availability sources have
    /// been updated, or have been 'Ticked'
    ///
    /// @attribute Trigger(XCPElectricPropulsionModeAvailabilityUpdated, Function)
    ///
    static void ElectricPropulsionModeAvailabilityUpdated( ElectricPropulsionLine& electricPropulsionLine, const SourceEvents& eventFlags );

    // Properties
    HamJet::Types::HJTypes::PropulsionLineLocation _location;

    // Sources

    // PENDING - Use a GroupedNonRedundantSource
    FlagsXCPSource<ElectricPropulsionFaultFlags> _faults;

    XCPSource<HamJet::Types::XCTypes::ElectricMachineMode> _electricMachineModeFeedback;
    XCPSource<HamJet::Types::XCTypes::RPMBipolar> _electricMachineRPMFeedback;

    XCPSource<bool> _ptiModeActive;
    XCPSource<bool> _ptoModeActive;

    XCPSource<bool> _gearboxInterlock;
    XCPSource<bool> _electricModeAvailable;
    XCPSource<bool> _generationModeAvailable;

    // Model
    ElectricalSystemModel* _pparent;
};


/// Model item representing an Energy Storage System
///
class EnergyStorageSystem : public ITickingSystemFunction
{
public:
    explicit EnergyStorageSystem( );

    /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
    /// and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    void Tick() override;

    // Properties

    // Sources
    const GenericSource<HamJet::Types::XCTypes::PercentageShort>& StateOfCharge() const { return _soc; }
    const GenericSource<HamJet::Types::XCTypes::PowerBipolar>& DischargePower() const { return _dischargePower; }
    const GenericSource<HamJet::Types::XCTypes::EnergyStorageSystemStatus>& Status() const { return _status; }

    // Model
    void SetParent( ElectricalSystemModel& parent );
    ElectricalSystemModel* ParentSystem() const { return _pparent; }

    /// Source updaters
    /// Note that unlike in the AVX3 System Model these are NOT static because without the unit
    /// binding there's no way for a static method to locate the correct instance, so we leave that
    /// up to the message handler which has access to the whole model

    /// Update Electrical System Fault related Sources by processing ElectricalSystemFaults messages
    ///
    void UpdateEnergyStorageSystemStatusSources( const HamJet::Protocols::XCProtocol::EnergyStorageSystemStatus& message, bool pullTrigger );

private:
    /// Indicates, to any handlers, that the Energy Storage System Status sources have
    /// been updated, or have been 'Ticked'
    ///
    /// @attribute Trigger(XCPEnergyStorageSystemStatusUpdated, Function)
    ///
    static void EnergyStorageSystemStatusUpdated( EnergyStorageSystem& energyStorageSystem, const SourceEvents& eventFlags );

    // Sources
    XCPSource<HamJet::Types::XCTypes::PercentageShort> _soc;
    XCPSource<HamJet::Types::XCTypes::PowerBipolar> _dischargePower;
    XCPSource<HamJet::Types::XCTypes::EnergyStorageSystemStatus> _status;

    // Model
    ElectricalSystemModel* _pparent;
};

}
