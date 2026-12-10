#pragma once

#include "SystemModelManager.h"
#include "Dummies/MockSystemModels.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3::MockSystemModels;

namespace HamJet::Models::SystemModels::AVX3::MockSystemModels
{
    class MockSystemModelManager : public SystemModelManager
    {
    public:
        MockSystemModelManager() :
            _unitHeap( _unitMemory, _RequiredSizeOfUnitHeap ) {}

    private:

        // Inherited via SystemModelManager
        virtual HamJet::Models::SystemModels::AVX3::UnitHeap& UnitHeap() override
        {
            return _unitHeap;
        }
        virtual void UpdateSystemModel() override
        {
        }
        virtual bool FailedToAcquire() const override
        {
            return false;
        }
        virtual void ClearModel() override
        {
        }

        // Unit heap
        // This is purely to keep the compiler happy... the choice of unit is arbitrary
        HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<
            HamJet::Models::SystemModels::AVX3::PropulsionControlUnit> _unitHeap;
        static const uint32_t _RequiredSizeOfUnitHeap =
            HamJet::Models::SystemModels::AVX3::UnitHeap::PCUHeapSize;
        uint8_t _unitMemory[_RequiredSizeOfUnitHeap];

        // Only lives as long as this Manager.
        ElectricalSystemLookup _lookup;
    };

    class TwinJetSystemModelManager : public MockSystemModelManager
    {
    public:
        TwinJetSystemModelManager()
        {
            AddPropulsionLine( _model, _port, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter );
            AddPropulsionLine( _model, _stbd, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter );

            ElectricalSystemLookup::InitIfExists( SystemModel().ElectricalSystemInterfaces() );
        }

    private:
        PropulsionLine _port;
        PropulsionLine _stbd;
    };

    class QuadJetSystemModelManager : public MockSystemModelManager
    {
    public:
        QuadJetSystemModelManager()
        {
            AddPropulsionLine( _model, _portOuter, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter );
            AddPropulsionLine( _model, _portInner, HamJet::Types::HJTypes::PropulsionLineLocation::PortInner );
            AddPropulsionLine( _model, _stbdInner, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner );
            AddPropulsionLine( _model, _stbdOuter, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter );

            ElectricalSystemLookup::InitIfExists( SystemModel().ElectricalSystemInterfaces() );
        }

    private:
        PropulsionLine _portOuter;
        PropulsionLine _portInner;
        PropulsionLine _stbdInner;
        PropulsionLine _stbdOuter;
    };

    // Helper classes for building mock Hybrid / Electric System Models
    struct ElectricPropulsionLine
    {
        PropulsionLine PLine;
        ElectricMachineInterface EMInterface;
    };

    struct ElectricalSystemWithBatteriesIncluded
    {
        explicit ElectricalSystemWithBatteriesIncluded( HamJet::Types::HJTypes::ElectricalSystemScope scope ) :
            ElectricalSystem( scope )
        { }
        ElectricalSystem ElectricalSystem;
        EnergyStorageSystem Battery;
    };

    class QuadElectricSystemModelManager : public MockSystemModelManager
    {
    public:
        QuadElectricSystemModelManager()
        {
            AddElectricalSystemInterface( _model, _portESInterface );
            AddElectricalSystem( _portESInterface, _portES.ElectricalSystem, ECSCount );
            AddEnergyStorageSystem( _portES.ElectricalSystem, _portES.Battery, StringGroupCount, StringCount, NominalStringCountPerStringGroup );

            AddElectricalSystemInterface( _model, _starboardESInterface );
            AddElectricalSystem( _starboardESInterface, _starboardES.ElectricalSystem, ECSCount );
            AddEnergyStorageSystem( _starboardES.ElectricalSystem, _starboardES.Battery, StringGroupCount, StringCount, NominalStringCountPerStringGroup );

            AddPropulsionLine( _model, _portOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter );
            AddElectricMachineInterface( _portOuter.PLine, _portOuter.EMInterface, InvertersPerEM, &_portESInterface );

            AddPropulsionLine( _model, _portInner.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::PortInner  );
            AddElectricMachineInterface( _portInner.PLine, _portInner.EMInterface, InvertersPerEM, &_starboardESInterface );

            AddPropulsionLine( _model, _starboardInner.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner );
            AddElectricMachineInterface( _starboardInner.PLine, _portInner.EMInterface, InvertersPerEM, &_portESInterface );

            AddPropulsionLine( _model, _starboardOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter );
            AddElectricMachineInterface( _starboardOuter.PLine, _portOuter.EMInterface, InvertersPerEM, &_starboardESInterface );

            ElectricalSystemLookup::InitIfExists( SystemModel().ElectricalSystemInterfaces() );
        }


        // 13 String Groups, 12 having 2 Strings each and the last one having 5
        static constexpr uint8_t StringGroupCount = 13;
        static constexpr uint8_t StringCount = 31;
        static constexpr uint8_t NominalStringCountPerStringGroup = 2;
        static constexpr uint8_t InvertersPerEM = 3;
        static constexpr uint8_t ECSCount = 2;

    private:
        ElectricPropulsionLine _portOuter;
        ElectricPropulsionLine _portInner;
        ElectricPropulsionLine _starboardInner;
        ElectricPropulsionLine _starboardOuter;

        ElectricalSystemInterface _portESInterface;
        ElectricalSystemInterface _starboardESInterface;

        ElectricalSystemWithBatteriesIncluded _portES{ HamJet::Types::HJTypes::ElectricalSystemScope::Port };
        ElectricalSystemWithBatteriesIncluded _starboardES{ HamJet::Types::HJTypes::ElectricalSystemScope::Starboard };
    };

    // Quin Hybrid System Model Manager - Like the QuadElectricSystemModelManagaer, but with
    // a non-electric centre propulsion line!
    class QuinHybridSystemModelManager : public MockSystemModelManager
    {
    public:
        QuinHybridSystemModelManager()
        {
            AddElectricalSystemInterface( _model, _portESInterface );
            AddElectricalSystem( _portESInterface, _portES.ElectricalSystem, ECSCount );
            AddEnergyStorageSystem( _portES.ElectricalSystem, _portES.Battery, StringGroupCount, StringCount, NominalStringCountPerStringGroup );

            AddElectricalSystemInterface( _model, _starboardESInterface );
            AddElectricalSystem( _starboardESInterface, _starboardES.ElectricalSystem, ECSCount );
            AddEnergyStorageSystem( _starboardES.ElectricalSystem, _starboardES.Battery, StringGroupCount, StringCount, NominalStringCountPerStringGroup );

            AddPropulsionLine( _model, _portOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter );
            AddElectricMachineInterface( _portOuter.PLine, _portOuter.EMInterface, InvertersPerEM, &_portESInterface );

            AddPropulsionLine( _model, _portInner.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::PortInner  );
            AddElectricMachineInterface( _portInner.PLine, _portInner.EMInterface, InvertersPerEM, &_starboardESInterface );

            AddPropulsionLine( _model, _centre, HamJet::Types::HJTypes::PropulsionLineLocation::Centre );

            AddPropulsionLine( _model, _starboardInner.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner );
            AddElectricMachineInterface( _starboardInner.PLine, _portInner.EMInterface, InvertersPerEM, &_portESInterface );

            AddPropulsionLine( _model, _starboardOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter );
            AddElectricMachineInterface( _starboardOuter.PLine, _portOuter.EMInterface, InvertersPerEM, &_starboardESInterface );

            ElectricalSystemLookup::InitIfExists( SystemModel().ElectricalSystemInterfaces() );
        }

        // 2 String Groups, each with 2 Strings:
        static constexpr uint8_t StringGroupCount = 2;
        static constexpr uint8_t StringCount = 4;
        static constexpr uint8_t NominalStringCountPerStringGroup = 2;
        static constexpr uint8_t InvertersPerEM = 3;
        static constexpr uint8_t ECSCount = 1;

    private:
        ElectricPropulsionLine _portOuter;
        ElectricPropulsionLine _portInner;
        PropulsionLine _centre;
        ElectricPropulsionLine _starboardInner;
        ElectricPropulsionLine _starboardOuter;

        ElectricalSystemInterface _portESInterface;
        ElectricalSystemInterface _starboardESInterface;

        ElectricalSystemWithBatteriesIncluded _portES{ HamJet::Types::HJTypes::ElectricalSystemScope::Port };
        ElectricalSystemWithBatteriesIncluded _starboardES{ HamJet::Types::HJTypes::ElectricalSystemScope::Starboard };
    };

    class AriaLikeSystemModelManager : public MockSystemModelManager
    {
    public:
        AriaLikeSystemModelManager()
        {
            AddElectricalSystemInterface( _model, _esInterface );
            AddElectricalSystem( _esInterface, _electricalSystem.ElectricalSystem, ECSCount );
            AddEnergyStorageSystem( _electricalSystem.ElectricalSystem, _electricalSystem.Battery, StringGroupCount, StringCount, NominalStringCountPerStringGroup );

            AddPropulsionLine( _model, _portOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter );
            AddElectricMachineInterface( _portOuter.PLine, _portOuter.EMInterface, InvertersPerEM, &_esInterface );

            AddPropulsionLine( _model, _starboardOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter  );
            AddElectricMachineInterface( _starboardOuter.PLine, _starboardOuter.EMInterface, InvertersPerEM, &_esInterface );

            ElectricalSystemLookup::InitIfExists( SystemModel().ElectricalSystemInterfaces() );
        }

        // 2 String Groups, each with 2 Strings:
        static constexpr uint8_t StringGroupCount = 2;
        static constexpr uint8_t StringCount = 4;
        static constexpr uint8_t NominalStringCountPerStringGroup = 2;
        static constexpr uint8_t InvertersPerEM = 3;
        static constexpr uint8_t ECSCount = 1;

    private:
        ElectricPropulsionLine _portOuter;
        ElectricPropulsionLine _starboardOuter;

        ElectricalSystemInterface _esInterface;

        ElectricalSystemWithBatteriesIncluded _electricalSystem{ HamJet::Types::HJTypes::ElectricalSystemScope::Vessel };
    };

    class TwinHybridNoESSNoECSSystemModelManager : public MockSystemModelManager
    {
    public:
        TwinHybridNoESSNoECSSystemModelManager()
        {
            AddElectricalSystemInterface( _model, _portESInterface );
            AddElectricalSystem( _portESInterface, _portES, ECSCount );

            AddElectricalSystemInterface( _model, _starboardESInterface );
            AddElectricalSystem( _starboardESInterface, _starboardES, ECSCount );

            AddPropulsionLine( _model, _portOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter );
            AddElectricMachineInterface( _portOuter.PLine, _portOuter.EMInterface, InvertersPerEM, &_portESInterface );

            AddPropulsionLine( _model, _starboardOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter );
            AddElectricMachineInterface( _starboardOuter.PLine, _portOuter.EMInterface, InvertersPerEM, &_starboardESInterface );

            ElectricalSystemLookup::InitIfExists( SystemModel().ElectricalSystemInterfaces() );
        }

        static constexpr uint8_t InvertersPerEM = 3;
        static constexpr uint8_t ECSCount = 0;

    private:
        ElectricPropulsionLine _portOuter;
        ElectricPropulsionLine _starboardOuter;

        ElectricalSystemInterface _portESInterface;
        ElectricalSystemInterface _starboardESInterface;

        ElectricalSystem _portES{ HamJet::Types::HJTypes::ElectricalSystemScope::Port };
        ElectricalSystem _starboardES{ HamJet::Types::HJTypes::ElectricalSystemScope::Starboard };
    };

    class XCPLikeSystemModelManager : public MockSystemModelManager
    {
    public:
        XCPLikeSystemModelManager()
        {
            AddElectricalSystemInterface( _model, _esInterface );
            AddElectricalSystem( _esInterface, _electricalSystem.ElectricalSystem, ECSCount );
            AddEnergyStorageSystem( _electricalSystem.ElectricalSystem, _electricalSystem.Battery, StringGroupCount, StringCount, NominalStringCountPerStringGroup );

            AddPropulsionLine( _model, _portOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter );
            AddElectricMachineInterface( _portOuter.PLine, _portOuter.EMInterface, InvertersPerEM, &_esInterface );

            AddPropulsionLine( _model, _starboardOuter.PLine, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter  );
            AddElectricMachineInterface( _starboardOuter.PLine, _starboardOuter.EMInterface, InvertersPerEM, &_esInterface );

            ElectricalSystemLookup::InitIfExists( SystemModel().ElectricalSystemInterfaces() );
        }
        static constexpr uint8_t StringGroupCount = 0;
        static constexpr uint8_t StringCount = 0;
        static constexpr uint8_t NominalStringCountPerStringGroup = 0;
        static constexpr auto InvertersPerEM = HamJet::Types::HJTypes::CountShorter::Unknown;
        static constexpr uint8_t ECSCount = 1;

    private:
        ElectricPropulsionLine _portOuter;
        ElectricPropulsionLine _starboardOuter;

        ElectricalSystemInterface _esInterface;

        ElectricalSystemWithBatteriesIncluded _electricalSystem{ HamJet::Types::HJTypes::ElectricalSystemScope::Vessel };
    };


}
