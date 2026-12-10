/// Functions used internally to the Code-Gen XCPErrorCheckers implementation.
///

#pragma once

#include "Cyclers.h"
#include "XCPElectricalSystemModel.h"
#include "XCPElectricalSystemModelManager.h"

namespace AVX3::XCPErrors
{
    AVX3::XCPElectricalSystemModel::ElectricalSystemController* FindElectricalSystemController()
    {
        if ( XCPElectricalSystemModelManager::Exists() )
        {
            auto& electricalSystemModel = XCPElectricalSystemModelManager::Instance().SystemModel();
            return electricalSystemModel.ElectricalSystemController();
        }
        return nullptr;
    }

    AVX3::XCPElectricalSystemModel::ElectricalSystemController* Find( const BatteryStringGroupCycler& cycler )
    {
        // Ignore the cycler totally for XCP
        (void)cycler;
        return FindElectricalSystemController();
    }

    AVX3::XCPElectricalSystemModel::ElectricalSystemController* Find( const ElectricalSystemCycler& cycler )
    {
        // Ignore the cycler totally for XCP
        (void)cycler;
        return FindElectricalSystemController();
    }

    AVX3::XCPElectricalSystemModel::ElectricalSystemController* Find( const ElectricalControlSystemCycler& cycler )
    {
        // Ignore the cycler totally for XCP
        (void)cycler;
        return FindElectricalSystemController();
    }

    XCPElectricalSystemModel::ElectricPropulsionLine* Find( const ElectricPropulsionLineCycler& cycler )
    {
        if ( XCPElectricalSystemModelManager::Exists() )
        {
            auto& electricalSystemModel = XCPElectricalSystemModelManager::Instance().SystemModel();
            return electricalSystemModel.FindElectricPropulsionLine( cycler.Location() );
        }
        return nullptr;
    }

    XCPElectricalSystemModel::ElectricPropulsionLine* Find( const PropulsionInverterCycler& cycler )
    {
        if ( XCPElectricalSystemModelManager::Exists() )
        {
            auto& electricalSystemModel = XCPElectricalSystemModelManager::Instance().SystemModel();
            return electricalSystemModel.FindElectricPropulsionLine( cycler.Location() );
        }
        return nullptr;
    }

    bool ContainsAny( const XCPElectricalSystemModel::ElectricalSystemController& controller, XCPElectricalSystemModel::ElectricalSystemFaultFlags flags )
    {
        return controller.Faults().Value( {} ).ContainsAny( flags );
    }

    bool ContainsAny( const XCPElectricalSystemModel::ElectricPropulsionLine& pline, XCPElectricalSystemModel::ElectricPropulsionFaultFlags flags )
    {
        return pline.Faults().Value( {} ).ContainsAny( flags );
    }
}