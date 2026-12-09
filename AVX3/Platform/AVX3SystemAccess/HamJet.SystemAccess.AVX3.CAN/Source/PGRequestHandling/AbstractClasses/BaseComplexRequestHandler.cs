using System;
using System.Collections.Generic;

using HamJet.Protocols.BaseProtocol;
using HamJet.RTE.Collections;
using HamJet.Protocols.NMEA2000Protocol;
using HamJet.Data.Utilities;
using HamJet.Models.Support;
using HamJet.RTE.Utilities;

namespace HamJet.SystemAccess.AVX3.PGRequestHandling
{
    public abstract class BaseComplexRequestHandler : IPGComplexRequestHandler
    {
        private readonly FieldMetadata[] _fieldMetadata;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BaseComplexRequestHandler( FieldMetadata[] fieldMetadata )
        {
            _fieldMetadata = fieldMetadata;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        // WARNING: BaseComplexRequestHandler's are shared between networks and between requests ...
        //          so ensure any members do not carry request-level information that would be at
        //          risk of being overwritten by concurrent requests

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement? HandleRequest(RequestGroupFunction pg, NodeAddress sourceAddress)
        {
            // Unpack
            var parameterDictionary = new Dictionary<string, object>( _fieldMetadata.Length );

            int nParamPairs = pg.NumberOfPairsOfRequestParameters;

            var unpacker = new Unpacker( pg.Parameters.Data(), (int)pg.Parameters.Count() );
            for ( var i = 0; i < nParamPairs; i++ )
            {
                uint fieldNumber = unpacker.Get( 8 );
                if ( 0 < fieldNumber && fieldNumber <= _fieldMetadata.Length )
                {
                    var fieldDefinition = _fieldMetadata[fieldNumber - 1];

                    // Blobs should not appear as parameter pairs, as we can't currently handle their variable length
                    if ( fieldDefinition.Type != typeof( Blob ) )
                    {
                        parameterDictionary[fieldDefinition.Name] = CreateValue( unpacker.GetULong( fieldDefinition.Width ), fieldDefinition.Type );

                        unpacker.SkipToBoundary();
                    }
                }
            }

            // Hand off to child class to process
            return this.ProcessRequest(sourceAddress, parameterDictionary );
        }

        public abstract HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement? ProcessRequest(NodeAddress sourceAddress, Dictionary<string, object> parameters);

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        private static object CreateValue( ulong value, Type type )
        {
            if ( type == typeof( System.Enum ) )
            {
                return Enum.ToObject( type, value );
            }
            else if ( type.IsSubclassOf( typeof( BaseNumericType ) ) )
            {
                // This is a HamJet numeric type
                BaseNumericType typedValue = Activator.CreateInstance( type ) as BaseNumericType;
                typedValue.BaseValue = (long) value;
                return typedValue;
            }
            else
            {
                // Some other type
                // Hope that a blind convert works.
                return Convert.ChangeType( value, type );
            }
        }
    }
}
