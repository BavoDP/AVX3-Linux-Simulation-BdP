/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///
/// Any part of this interface that is USED by the Application must be implemented by the Application.
/// Therefore whether there is an implementation for a specific function should depend on whether
/// there is any code in that Application that needs to know that specific facet of Context.
/// The compiler will let you know if you need to provide an implementation.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"


// Types

namespace AVX3
{
    /// PENDING: This is intended to be added to all nodes on an as-needed basis and provide things like:
    /// Area, Control Station, Operating Position, Control Set Index, Control Set Type, Propulsion-Line Location, etc
    /// to allow classes to be completely independent of the Node App/Node Record.
    /// This makes it much easier to mock for Unit Tests.
    /// This is captured in http://hamctl/trac/ticket/5656
    ///
    class Context
    {
    public:
        /// Get the PropulsionLine Count according to this Node.
        /// Nodes that are not bound or will never be bound to any propulsion-lines will report 0.
        /// Nodes that are bound to a single propulsion-line will report 1.
        /// Nodes that are bound to all propulsion-lines will report the total number in the System.
        /// The implementation is specialised per Node App.
        ///
        static uint_fast8_t PropulsionLineCount();

        /// Get the Propulsion-Line Location of the Unit of which this Node is a part.
        /// Returns Unknown if it is not yet bound or not relevant to this node.
        /// The implementation is specialised per Node App.
        ///
        static HamJet::Types::HJTypes::PropulsionLineLocation PropulsionLineLocation();

        /// Get the Propulsion-Line Role of the Unit of which this Node is a part.
        /// Returns Unknown if it is not yet bound or not relevant to this node.
        /// The implementation is specialised per Node App.
        ///
        static HamJet::Types::HJTypes::JetRole JetRole();

        /// Get the vessel control Area this Node is assigned to.
        /// Returns Area::None if the Node is unbound or will never be assigned to an Area.
        /// The implementation is specialised per Node App.
        ///
        static HamJet::Types::HJTypes::AreaIndex AreaIndex();

        static bool IsBoundToOperatingPosition();

        static HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex();

        static HamJet::Types::HJTypes::OperatingPositionIndex OperatingPositionIndex();

        static bool Matches( HamJet::Models::SystemModels::AVX3::ControlSetContext context );

    };

}
