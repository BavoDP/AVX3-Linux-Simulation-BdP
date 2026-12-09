/// A set of namespaced using declarations to make usage of the templated HJECS Model a little simpler.
/// It is expected that application-level users (not test apps or Unit Tests) will only include
/// and use the aliases from either the Client or Server side, never both.
///

#pragma once

#include "HJECSModel/HJECSModel.h"
#include "SystemModelBase/ModbusSource.h"
#include "HJECSModel/ElectricalSystem.h"
#include "HJECSModel/ElectricalSystemController.h"

// Application-level users can refer to these items via (at least) the following strategies:
// 1) Fully qualified name, e.g. HamJet::Models::System::HJECS::Server::ElectricalSystemController
// 2) Using declaration, e.g. using HamJet::Models::System::HJECS::Server::ElectricalSystemController;
// 3) Using directive, e.g. using namespace HamJet::Models::System::HJECS::Server;
// 4) Partial using directive, e.g. using namespace HamJet::Models::System; (common)
//                                  then HJECS::Server::ElectricalSystemController
// 5) Namespace alias, e.g. namespace HJECSModel = HamJet::Models::System::HJECS::Server;
//                          then HJECSModel::ElectricalSystemController
namespace HamJet::Models::System::HJECS::Server
{
    static constexpr ModbusRole Role = ModbusRole::Server;
    using HJECSModel = HamJet::Models::System::HJECS::Generic::HJECSModel<Role>;
    using ElectricalSystem = HamJet::Models::System::HJECS::Generic::ElectricalSystem<Role>;
    using ElectricalSystemController = HamJet::Models::System::HJECS::Generic::ElectricalSystemController<Role>;
}