/// Provides definition of the interface for a ParameterGroup message, the base class for all ISO11783 CAN based protocols.
///
/// @file   IParameterGroup.h
/// @date   20/08/2015
///

#ifndef __IPARAMETERGROUP_H__
#define __IPARAMETERGROUP_H__

// Includes
#include <stdint.h>
#include "HJDataUtilities/IPackable.h"


// Defines & Macros

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
    // Types

    /// Defines a common interface for ParameterGroup classes.
    /// All parameter groups must implement this interface.
    ///
    struct IParameterGroup : public HamJet::Data::Utilities::IPackable
    {
        /// @return  The PGN for this parameter group.
        ///
        virtual uint32_t PGN() const = 0;

        /// @return  The prority of this parameter group.
        ///
        virtual uint8_t Priority() const = 0;

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        virtual bool IsFastPacket() const = 0;
    };

}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet

#endif //__IPARAMETERGROUP_H__
