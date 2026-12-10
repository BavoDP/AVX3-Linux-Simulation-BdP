/// A set of Mock System Models for use in Unit Tests.
/// Intended to be the minimum required for the tests that depend on them, with the option of filling out, renaming
/// and re-factoring as and when required.
/// If a unit test depends on a certain mocked layout and you break it, it'll tell you itself!
///

#pragma once

#include "AVX3SystemModel/SystemModel.h"

namespace HamJet::Models::SystemModels::AVX3::MockSystemModels
{
    void AddArea( SystemModel& systemModel, Area& area );

    void AddControlStation( ControlStation& controlStation, Area& area );

    void AddOperatingPosition( OperatingPosition& operatingPosition, ControlStation& controlStation );

    void AddControlSet( StandardControlSet& controlSet, OperatingPosition& operatingPosition );

    void AddControlSet( ThreeAxisControlSet& controlSet, OperatingPosition& operatingPosition );

    void AddOperatorHMI( SystemModel& systemModel, OperatorHMI& operatorHMI, OperatingPosition& operatingPosition );

    void AddFireFightingControlSet( FireFightingControlSet& fifiControlSet,
                                    ControlStation& controlStation,
                                    HamJet::Types::HJTypes::PropulsionLineLocation targetLocation );

    void AddPropulsionLine( SystemModel& systemModel, PropulsionLine& pline,
                            HamJet::Types::HJTypes::PropulsionLineLocation location );

    void AddElectricMachineInterface( PropulsionLine& pline,
                                      ElectricMachineInterface& emInterface,
                                      HamJet::Types::HJTypes::CountShorter inverterCount,
                                      ElectricalSystemInterface* providerInterface = nullptr );

    void AddElectricalSystemInterface( SystemModel& systemModel,
                                       ElectricalSystemInterface& electricalSystemInterface );

    void AddElectricalSystem( ElectricalSystemInterface& electricalSystemInterface,
                              ElectricalSystem& electricalSystem,
                              uint8_t ecsCount );

    void AddEnergyStorageSystem( ElectricalSystem& electricalSystem,
                                 EnergyStorageSystem& energyStorageSystem,
                                 uint8_t stringGroupCount,
                                 uint8_t totalStringCount,
                                 uint8_t nominalStringCountPerGroup );

    class EmptySystemModel : public SystemModel
    {
    public:
        EmptySystemModel()
        {
            // Do nothing
        }
    };

    class OneStandardControlSetSystemModel : public SystemModel
    {
    public:
        OneStandardControlSetSystemModel() :
            _operatorHMI( HamJet::Types::AVX3Types::OperatorHMIRole::Primary )
        {
            AddArea( *this, _area );
            AddControlStation( _controlStation, _area );
            AddOperatingPosition( _operatingPosition, _controlStation );
            AddControlSet( _controlSet, _operatingPosition );
            AddOperatorHMI( *this, _operatorHMI, _operatingPosition );
        }
    private:
        Area _area;
        ControlStation _controlStation;
        OperatingPosition _operatingPosition;
        StandardControlSet _controlSet;
        OperatorHMI _operatorHMI;
    };


    class OneStandardControlSetWithFireFightingControlSetSystemModel : public SystemModel
    {
    public:
        OneStandardControlSetWithFireFightingControlSetSystemModel() :
            _operatorHMI( HamJet::Types::AVX3Types::OperatorHMIRole::Primary )
        {
            AddArea( *this, _area );
            AddControlStation( _controlStation, _area );
            AddOperatingPosition( _operatingPosition, _controlStation );
            AddControlSet( _controlSet, _operatingPosition );
            AddOperatorHMI( *this, _operatorHMI, _operatingPosition );
            AddFireFightingControlSet( _fifiControlSet, _controlStation, HamJet::Types::HJTypes::PropulsionLineLocation::Centre );
        }


    private:
        Area _area;
        ControlStation _controlStation;
        OperatingPosition _operatingPosition;
        StandardControlSet _controlSet;
        OperatorHMI _operatorHMI;
        FireFightingControlSet _fifiControlSet;
    };

    class TwoStandardControlSetSystemModel : public SystemModel
    {
    public:
        TwoStandardControlSetSystemModel()
        {
            AddArea( *this, _area );

            // Main
            AddControlStation( _controlStationMain, _area );
            AddOperatingPosition( _operatingPositionMain, _controlStationMain );
            AddControlSet( _controlSetMain, _operatingPositionMain );

            // Aft
            AddControlStation( _controlStationAft, _area );
            AddOperatingPosition( _operatingPositionAft, _controlStationAft );
            AddControlSet( _controlSetAft, _operatingPositionAft );
        }

    private:
        // One area, with Main and Aft Control Stations
        Area _area;
        ControlStation _controlStationMain;
        OperatingPosition _operatingPositionMain;
        StandardControlSet _controlSetMain;

        ControlStation _controlStationAft;
        OperatingPosition _operatingPositionAft;
        StandardControlSet _controlSetAft;
    };

    class OneThreeAxisControlSetSystemModel : public SystemModel
    {
    public:
        OneThreeAxisControlSetSystemModel()
        {
            AddArea( *this, _area );
            AddControlStation( _controlStation, _area );
            AddOperatingPosition( _operatingPosition, _controlStation );
            AddControlSet( _controlSet, _operatingPosition );
        }

    private:
        Area _area;
        ControlStation _controlStation;
        OperatingPosition _operatingPosition;
        ThreeAxisControlSet _controlSet;
    };

    class TwoThreeAxisControlSetSystemModel : public SystemModel
    {
    public:
        TwoThreeAxisControlSetSystemModel()
        {
            AddArea( *this, _area );

            // Main
            AddControlStation( _controlStationMain, _area );
            AddOperatingPosition( _operatingPositionMain, _controlStationMain );
            AddControlSet( _controlSetMain, _operatingPositionMain );

            // Aft
            AddControlStation( _controlStationAft, _area );
            AddOperatingPosition( _operatingPositionAft, _controlStationAft );
            AddControlSet( _controlSetAft, _operatingPositionAft );
        }

    private:
        // One area, with Main and Aft Control Stations
        Area _area;
        ControlStation _controlStationMain;
        OperatingPosition _operatingPositionMain;
        ThreeAxisControlSet _controlSetMain;

        ControlStation _controlStationAft;
        OperatingPosition _operatingPositionAft;
        ThreeAxisControlSet _controlSetAft;
    };

    class ZimmerframeSystemModel : public SystemModel
    {
    public:
        ZimmerframeSystemModel() :
            _operatorHMIMain( HamJet::Types::AVX3Types::OperatorHMIRole::Primary ),
            _operatorHMIAft( HamJet::Types::AVX3Types::OperatorHMIRole::Primary )
        {
            AddArea( *this, _area );

            // Main
            AddControlStation( _controlStationMain, _area );
            AddOperatingPosition( _operatingPositionMain, _controlStationMain );
            AddControlSet( _standardControlSetMain, _operatingPositionMain );
            AddControlSet( _threeAxisControlSetMain, _operatingPositionMain );
            AddOperatorHMI( *this, _operatorHMIMain, _operatingPositionMain );

            // Aft
            AddControlStation( _controlStationAft, _area );
            AddOperatingPosition( _operatingPositionAft, _controlStationAft );
            AddControlSet( _standardControlSetAft, _operatingPositionAft );
            AddControlSet( _threeAxisControlSetAft, _operatingPositionAft );
            AddOperatorHMI( *this, _operatorHMIAft, _operatingPositionAft );
        }

    private:
        // One Area, with Main and Aft Control Stations,
        // each with a Standard and a ThreeAxis Control Set
        Area _area;
        ControlStation _controlStationMain;
        OperatingPosition _operatingPositionMain;
        StandardControlSet _standardControlSetMain;
        ThreeAxisControlSet _threeAxisControlSetMain;
        OperatorHMI _operatorHMIMain;

        ControlStation _controlStationAft;
        OperatingPosition _operatingPositionAft;
        StandardControlSet _standardControlSetAft;
        ThreeAxisControlSet _threeAxisControlSetAft;
        OperatorHMI _operatorHMIAft;
    };

    class FullersSystemModel : public SystemModel
    {
    public:
        FullersSystemModel() :
            _operatorHMIMainPrimary( HamJet::Types::AVX3Types::OperatorHMIRole::Primary ),
            _operatorHMIMainAssociated( HamJet::Types::AVX3Types::OperatorHMIRole::ExternalAssociated ),
            _operatorHMIWingPrimary( HamJet::Types::AVX3Types::OperatorHMIRole::Primary ),
            _operatorHMIWingAssociated( HamJet::Types::AVX3Types::OperatorHMIRole::ExternalAssociated )
        {
            AddArea( *this, _area );

            // Main
            AddControlStation( _controlStationMain, _area );
            AddOperatingPosition( _operatingPositionMain, _controlStationMain );
            AddControlSet( _standardControlSetMain, _operatingPositionMain );
            AddControlSet( _threeAxisControlSetMain, _operatingPositionMain );
            AddOperatorHMI( *this, _operatorHMIMainPrimary, _operatingPositionMain );
            AddOperatorHMI( *this, _operatorHMIMainAssociated, _operatingPositionMain );

            // Aft
            AddOperatingPosition( _operatingPositionWing, _controlStationMain );
            AddControlSet( _threeAxisControlSetWing, _operatingPositionWing );
            AddOperatorHMI( *this, _operatorHMIWingPrimary, _operatingPositionWing );
            AddOperatorHMI( *this, _operatorHMIWingAssociated, _operatingPositionWing );
        }

    private:
        // One Area, with a single Main Control Station,
        // containing Main and Wing Operation Positions.
        // Main has a Standard and a ThreeAxis Control Set,
        // while Wing has just ThreeAxis.
        // Both Operating Positions have 2 Operator HMIs: One Primary and one External Associated.
        Area _area;
        ControlStation _controlStationMain;
        // Main OP:
        OperatingPosition _operatingPositionMain;
        StandardControlSet _standardControlSetMain;
        ThreeAxisControlSet _threeAxisControlSetMain;
        OperatorHMI _operatorHMIMainPrimary;
        OperatorHMI _operatorHMIMainAssociated;

        // Wing OP:
        OperatingPosition _operatingPositionWing;
        ThreeAxisControlSet _threeAxisControlSetWing;
        OperatorHMI _operatorHMIWingPrimary;
        OperatorHMI _operatorHMIWingAssociated;
    };

}
