/// ACU Model Manager
///
/// Manages the model of the system that an ACUControl has
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"

#include "SystemModelManager.h"


namespace AVX3
{
    class ACUModelManager : public SystemModelManager
    {
    public:
        ACUModelManager() :
            _sourceHeap( _sourceMemory, _RequiredSizeOfSourceHeap ),
            _sourceOwnerHeap( _sourceOwnerMemory, _RequiredSizeOfSourceOwnerHeap ),
            _unitHeap( _unitMemory, _RequiredSizeOfUnitHeap )
        { }

        /// Tick the model belonging to this Manager. Used to expire sources.
        /// Ticked at ModelTickPeriod rate.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// @see SystemModelManager::UnitHeap()
        ///
        HamJet::Models::SystemModels::AVX3::UnitHeap& UnitHeap() override { return _unitHeap; }

        /// (Re)Build the SystemModel when a new Node Record is loaded
        /// @see SystemModelManager::UpdateSystemModel
        ///
        void UpdateSystemModel() override;

        /// Check all of the Heaps we own to see if any have failed to acquire
        /// @see SystemModelManager::FailedToAcquire()
        ///
        bool FailedToAcquire() const override
        {
            return AnyHeapFailedToAcquire( _sourceHeap, _sourceOwnerHeap, _unitHeap );
        }

    private:
        /// @see SystemModelManager::ClearModel
        void ClearModel() override;

        /// @see SystemModelManager::BuildArea
        HamJet::Models::SystemModels::AVX3::Area* BuildArea( uint32_t index ) override;
        /// @see SystemModelManager::BuildControlStation
        HamJet::Models::SystemModels::AVX3::ControlStation* BuildControlStation( uint32_t index, uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildOperatingPosition
        HamJet::Models::SystemModels::AVX3::OperatingPosition* BuildOperatingPosition( uint32_t index,
                                                                                       uint32_t& areaIndex, uint32_t& stationIndex ) override;
        /// @see SystemModelManager::BuildStandardControlSet
        HamJet::Models::SystemModels::AVX3::StandardControlSet* BuildStandardControlSet( uint32_t index,
                                                                                         uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                         uint32_t& operatingPositionIndex ) override;
        /// @see SystemModelManager::BuildThreeAxisControlSet
        HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* BuildThreeAxisControlSet( uint32_t index,
                                                                                           uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                           uint32_t& operatingPositionIndex ) override;
        /// @see SystemModelManager::BuildExternalControlStation
        SystemModelManager::ExternalControlStation BuildExternalControlStation( uint32_t index,
                                                                                    uint32_t& areaIndex ) override;
        /// @see SystemModelManager::BuildRemoteController
        HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index ) override;

        // Source Heap
        HamJet::RTE::Memory::Heap _sourceHeap;
        static const uint32_t _RequiredSizeOfSourceHeap =
            ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers *
              ( HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfSyncCountSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfInControlSetContextSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlModeSources +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfControlMethodSource +
                HamJet::Models::SystemModels::AVX3::RemoteController::SizeOfThrustScalingFactorSource ) );
        uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];

        // Source Owner Heap
        HamJet::RTE::Memory::Heap _sourceOwnerHeap;
        static const uint32_t _RequiredSizeOfSourceOwnerHeap =
            _MaximumAreaSourceOwnerHeapSize +
            _MaximumControlStationSourceOwnerHeapSize +
            _MaximumOperatingPositionSourceOwnerHeapSize +
            _MaximumStandardControlSetSourceOwnerHeapSize +
            _MaximumDualInputSourceOwnerHeapSize +
            _MaximumThreeAxisControlSetSourceOwnerHeapSize +
            ( ( sizeof( HamJet::Models::SystemModels::AVX3::ControlStation ) +
                sizeof( HamJet::Models::SystemModels::AVX3::OperatingPosition ) +
                sizeof( HamJet::Models::SystemModels::AVX3::OperatorHMI ) +
                sizeof( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet ) +
                sizeof( HamJet::Models::SystemModels::AVX3::NavigationControlSet ) ) *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumExternalControlInterfaces ) +
            _MaximumRemoteControllerSourceOwnerHeapSize;
        uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];

        // Unit Heap
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::DualLeverUnit,
            HamJet::Models::SystemModels::AVX3::CombinedControlUnit,
            HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
            HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
            HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
            HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
            HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
            HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit,
            HamJet::Models::SystemModels::AVX3::VesselControlUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::XCIUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::DLUHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::TakeControlUnitHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::ThreeAxisControlSetHeapSize +
            HamJet::Models::SystemModels::AVX3::UnitHeap::VesselLeaderUnitHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

    };

}
// namespace AVX3
