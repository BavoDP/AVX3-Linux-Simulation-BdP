/// Provides definition of the interface for a ParameterGroup message, the base class for all ISO11783 CAN based protocols.
///
/// @file   IParameterGroup.cs
/// @date   08/03/2016
///

using HamJet.Data.Utilities;
using System;

namespace HamJet.Protocols.BaseProtocol
{
    public interface IParameterGroup : IPackable
    {

        /// @return  The PGN for this parameter group.
        ///
        uint PGN();

        /// @return  The priority of this parameter group.
        ///
        byte Priority();

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        bool IsFastPacket();

        /// <summary>
        /// Describes the parameters that make up the ParameterGroup, and provides
        /// access to the parameter values.
        /// </summary>
        FieldMetadata[] ParameterGroupFieldMetadata { get; }

        object FieldValue( string fieldName );

        /// <summary>
        /// Sets the field value.
        /// The fieldNo is 1-based
        /// </summary>
        void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 );

        /// @return The TimeStamp assigned to the parameter group
        ///
        uint TimeStamp { get; set; }
    }
}
