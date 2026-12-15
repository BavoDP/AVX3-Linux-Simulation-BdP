/// Unit Heap
///
/// Interface class for Node Trackers that allows "creation" of Units for tracking, and for
/// binding to their SystemFunction(s).
/// Exists so that Common NodeTracker can attempt to acquire Units while letting specific
/// managers decide which Units are supported, and how many can be acquired.
/// Users of these acquiring functions should handle 'nullptr' return values.
///
/// Default implementations return 'nullptr'. This means that if you want to act as a UnitHeap
/// you won't get a compiler error if you forget to implement a AcquireXXXU() function like you
/// would if they were pure virtual, however it also means you don't have to clutter your own
/// class with function definitions for Units you don't care about.
///

#pragma once

// Includes
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Physical/Units/AdvancedControlUnit.h"
#include "AVX3SystemModel/Physical/Units/BackupInputUnit.h"
#include "AVX3SystemModel/Physical/Units/CombinedControlUnit.h"
#include "AVX3SystemModel/Physical/Units/DirectPropulsionInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/DualLeverUnit.h"
#include "AVX3SystemModel/Physical/Units/ElectricalSystemInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/ExternalInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/ExternalControlInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/FireFightingControlUnit.h"
#include "AVX3SystemModel/Physical/Units/HandheldRemoteInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/HandheldRemoteJoystickUnit.h"
#include "AVX3SystemModel/Physical/Units/HelmJoystickUnit.h"
#include "AVX3SystemModel/Physical/Units/HelmWheelUnit.h"
#include "AVX3SystemModel/Physical/Units/HelmTillerUnit.h"
#include "AVX3SystemModel/Physical/Units/JetControlUnit.h"
#include "AVX3SystemModel/Physical/Units/LocalControlUnit.h"
#include "AVX3SystemModel/Physical/Units/ManoeuvringJoystickUnit.h"
#include "AVX3SystemModel/Physical/Units/MouseBoatUnit.h"
#include "AVX3SystemModel/Physical/Units/NetworkTeeUnit.h"
#include "AVX3SystemModel/Physical/Units/PropulsionControlExpansionUnit.h"
#include "AVX3SystemModel/Physical/Units/PropulsionControlUnit.h"
#include "AVX3SystemModel/Physical/Units/StationDisplayUnit.h"
#include "AVX3SystemModel/Physical/Units/SteeringJoystickUnit.h"
#include "AVX3SystemModel/Physical/Units/SupportToolUnit.h"
#include "AVX3SystemModel/Physical/Units/VesselControlUnit.h"
#include "AVX3SystemModel/Physical/Units/VoyageDataRecorderInterfaceUnit.h"
#include "HamRTime/Memory/Heap.h"
#include "HJDataUtilities/DataHelpers.h"
#include <type_traits>


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class UnitHeap
    {
    public:
        /// Clear the backing storage for the Unit Heap.
        /// Doesn't have to do ANYTHING else - everything is constructed from NEW every time.
        /// MUST be supplied by implementing classes.
        virtual void Clear() = 0;

        /// Get whether the underlying Heap has failed to Acquire.
        /// @see Heap::FailedToAcquire() for a full explanation.
        ///
        virtual bool FailedToAcquire() const = 0;

        /// Attempt to acquire a unit of a certain type. Will return nullptr if not supported by the implementation or out of memory:
        /// NOTE: when adding in new unit, remember to also add it to SupportUnitHeap.
        virtual HamJet::Models::SystemModels::AVX3::AdvancedControlUnit* AcquireACU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::BackupInputUnit* AcquireBIU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::CombinedControlUnit* AcquireCCU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::DualLeverUnit* AcquireDLU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit* AcquireDPIU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit* AcquireESIU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::FireFightingControlUnit* AcquireFFCU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit* AcquireHRIU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::HandheldRemoteJoystickUnit* AcquireHRJU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::HelmJoystickUnit* AcquireHJU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::HelmTillerUnit* AcquireHTU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::HelmWheelUnit* AcquireHWU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::JetControlUnit* AcquireJCU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::LocalControlUnit* AcquireLCU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit* AcquireMJU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::MouseBoatUnit* AcquireMBU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::NetworkTeeUnit* AcquireNTU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::PropulsionControlUnit* AcquirePCU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::PropulsionControlExpansionUnit* AcquirePCXU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::StationDisplayUnit* AcquireSDU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit* AcquireSJU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::SupportToolUnit* AcquireSTU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::VesselControlUnit* AcquireVCU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit* AcquireVDRIU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit* AcquireXCIU() = 0;
        virtual HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit* AcquireXIU() = 0;

        /// Unit Heap Sizing Helpers. The Unit Heap for a given inheriting class must be sized as
        /// the sum of the Sizes below, for all of the corresponding Acquire functions that it implements.
        /// Note these are all for the Maximum System, as NodeTracker will Acquire all of the units
        /// when it sees them. So even if a Node only needs to bind to a single instance of a unit,
        /// it needs the resources to track all of them simultaneously so it can find the one to bind to.

        // There can be one "Take-Control" Unit (of any of these types) per Remote Control Set.
        // Unit Heaps that implement all of AcquireHJU, AcquireHTU, AcquireHWU, AcquireMBU, AcquireSJU, AcquireMJU
        // must include this Size in their Unit Heap Size.
        static constexpr uint32_t TakeControlUnitHeapSize =
            ( HamJet::Data::Utilities::MaximumSizeOf<HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
                                                     HamJet::Models::SystemModels::AVX3::HelmJoystickUnit,
                                                     HamJet::Models::SystemModels::AVX3::HelmTillerUnit,
                                                     HamJet::Models::SystemModels::AVX3::HelmWheelUnit,
                                                     HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
                                                     HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit,
                                                     HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit>() *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTakeControlUnits );

        static constexpr uint32_t ACUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::AdvancedControlUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumACUs );

        static constexpr uint32_t BIUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::BackupInputUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBIUs );

        static constexpr uint32_t CCUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::CombinedControlUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumCCUs );

        static constexpr uint32_t DLUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::DualLeverUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumDLUs );

        static constexpr uint32_t DPIUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit ) *
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumDPIUs );

        static constexpr uint32_t ESIUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumESIUs );

        static constexpr uint32_t FFCUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::FireFightingControlUnit ) *
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumFFCUs );

        static constexpr uint32_t HRJUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::HandheldRemoteJoystickUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumHRJUs );

        static constexpr uint32_t JCUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::JetControlUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumJCUs );

        static constexpr uint32_t LCUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::LocalControlUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumLCUs );

        // NOTE: This should only be used if you're actually interested in Three Axis Control Sets ONLY -
        // usually you would use 'TakeControlUnitHeapSize'
        static constexpr uint32_t ThreeAxisControlSetHeapSize =
            ( HamJet::Data::Utilities::MaximumSizeOf<HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit,
                                                     HamJet::Models::SystemModels::AVX3::MouseBoatUnit,
                                                     HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit>() *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumThreeAxisControlSets );

        static constexpr uint32_t NTUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::NetworkTeeUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNTUs );

        static constexpr uint32_t PCUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionControlUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPCUs );

        static constexpr uint32_t PCXUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionControlExpansionUnit ) *
                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPCXUs );

        static constexpr uint32_t SDUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::StationDisplayUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumSDUs );

        static constexpr uint32_t STUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::SupportToolUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumSTUs );

        static constexpr uint32_t VCUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::VesselControlUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumVCUs );

        // Use this for Units that can exist in AVX *OR* AVX-DS Systems, and that only track the Vessel Leader
        static constexpr uint32_t VesselLeaderUnitHeapSize =
            ( HamJet::Data::Utilities::Maximum( CCUHeapSize, VCUHeapSize ) );

        // Use this for Units that can exist in AVX *OR* AVX-DS Systems, and that track the Vessel Leader AND the Propulsion-Line Leaders
        static constexpr uint32_t VesselAndPropulsionLineLeaderUnitHeapSize =
            ( HamJet::Data::Utilities::Maximum( CCUHeapSize, (VCUHeapSize + PCUHeapSize) ) );

        static constexpr uint32_t VDRIUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumVDRIUs );

        static constexpr uint32_t XCIUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumXCIUs );

        static constexpr uint32_t XIUHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumXIUs );
    };

    /// A class that automatically implements a UnitHeap that only allows certain types to be acquired.
    /// Just specify the Unit Types you want to support in your class template parameter pack,
    /// point it at the memory you've set aside and take the rest of the day off.
    ///
    template <typename... T>
    class RestrictedUnitHeap : public UnitHeap
    {
    public:
        RestrictedUnitHeap( void* pmemory, uint32_t capacity ) : _heap( pmemory, capacity ) {};

        /// @see UnitHeap::Clear()
        ///
        void Clear() final
        {
            _heap.Clear();
        }

        /// @see UnitHeap::FailedToAcquire()
        ///
        bool FailedToAcquire() const final
        {
            return _heap.FailedToAcquire();
        }

        /// The implementations of the below functions all rely on Acquire to filter whether the unit type
        /// is supported or not.
        /// @see UnitHeap::AcquireXXXX()
        ///

        HamJet::Models::SystemModels::AVX3::AdvancedControlUnit* AcquireACU() final
        {
            return Acquire<AdvancedControlUnit>();
        }

        HamJet::Models::SystemModels::AVX3::BackupInputUnit* AcquireBIU() final
        {
            return Acquire<BackupInputUnit>();
        }

        HamJet::Models::SystemModels::AVX3::CombinedControlUnit* AcquireCCU() final
        {
            return Acquire<CombinedControlUnit>();
        }

        HamJet::Models::SystemModels::AVX3::DirectPropulsionInterfaceUnit* AcquireDPIU() final
        {
            return Acquire<DirectPropulsionInterfaceUnit>();
        }

        HamJet::Models::SystemModels::AVX3::DualLeverUnit* AcquireDLU() final
        {
            return Acquire<DualLeverUnit>();
        }

        HamJet::Models::SystemModels::AVX3::ElectricalSystemInterfaceUnit* AcquireESIU() final
        {
            return Acquire<ElectricalSystemInterfaceUnit>();
        }

        HamJet::Models::SystemModels::AVX3::FireFightingControlUnit* AcquireFFCU() final
        {
            return Acquire<FireFightingControlUnit>();
        }

        HamJet::Models::SystemModels::AVX3::HandheldRemoteInterfaceUnit* AcquireHRIU()final
        {
            return Acquire<HandheldRemoteInterfaceUnit>();
        }

        HamJet::Models::SystemModels::AVX3::HandheldRemoteJoystickUnit* AcquireHRJU()final
        {
            return Acquire<HandheldRemoteJoystickUnit>();
        }

        HamJet::Models::SystemModels::AVX3::HelmJoystickUnit* AcquireHJU() final
        {
            return Acquire<HelmJoystickUnit>();
        }

        HamJet::Models::SystemModels::AVX3::HelmTillerUnit* AcquireHTU() final
        {
            return Acquire<HelmTillerUnit>();
        }

        HamJet::Models::SystemModels::AVX3::HelmWheelUnit* AcquireHWU() final
        {
            return Acquire<HelmWheelUnit>();
        }

        HamJet::Models::SystemModels::AVX3::JetControlUnit* AcquireJCU() final
        {
            return Acquire<JetControlUnit>();
        }

        HamJet::Models::SystemModels::AVX3::MouseBoatUnit* AcquireMBU() final
        {
            return Acquire<MouseBoatUnit>();
        }

        HamJet::Models::SystemModels::AVX3::ManoeuvringJoystickUnit* AcquireMJU() final
        {
            return Acquire<ManoeuvringJoystickUnit>();
        }

        HamJet::Models::SystemModels::AVX3::NetworkTeeUnit* AcquireNTU() final
        {
            return Acquire<NetworkTeeUnit>();
        }

        HamJet::Models::SystemModels::AVX3::PropulsionControlUnit* AcquirePCU() final
        {
            return Acquire<PropulsionControlUnit>();
        }

        HamJet::Models::SystemModels::AVX3::LocalControlUnit* AcquireLCU() final
        {
            return Acquire<LocalControlUnit>();
        }

        HamJet::Models::SystemModels::AVX3::PropulsionControlExpansionUnit* AcquirePCXU() final
        {
            return Acquire<PropulsionControlExpansionUnit>();
        }

        HamJet::Models::SystemModels::AVX3::StationDisplayUnit* AcquireSDU() final
        {
            return Acquire<StationDisplayUnit>();
        }

        HamJet::Models::SystemModels::AVX3::SteeringJoystickUnit* AcquireSJU() final
        {
            return Acquire<SteeringJoystickUnit>();
        }

        HamJet::Models::SystemModels::AVX3::SupportToolUnit* AcquireSTU() final
        {
            return Acquire<SupportToolUnit>();
        }

        HamJet::Models::SystemModels::AVX3::VesselControlUnit* AcquireVCU() final
        {
            return Acquire<VesselControlUnit>();
        }

        HamJet::Models::SystemModels::AVX3::VoyageDataRecorderInterfaceUnit* AcquireVDRIU() final
        {
            return Acquire<VoyageDataRecorderInterfaceUnit>();
        }

        HamJet::Models::SystemModels::AVX3::ExternalControlInterfaceUnit* AcquireXCIU() final
        {
            return Acquire<ExternalControlInterfaceUnit>();
        }

        HamJet::Models::SystemModels::AVX3::ExternalInterfaceUnit* AcquireXIU() final
        {
            return Acquire<ExternalInterfaceUnit>();
        }

    private:

        /// Attempt to acquire an item of the type named, but only if that type is also present
        /// in the template parameter pack for the template instantiation of this class.
        ///
        template<typename AttemptT>
        AttemptT* Acquire()
        {
            if constexpr ( std::disjunction<std::is_same<AttemptT, T>...>::value )
            {
                return new ( _heap ) AttemptT();
            }
            else
            {
                return nullptr;
            }
        }

        HamJet::RTE::Memory::Heap _heap;
    };

}
