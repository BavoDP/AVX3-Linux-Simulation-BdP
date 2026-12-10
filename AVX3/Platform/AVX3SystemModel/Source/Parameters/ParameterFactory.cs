using System;
using System.Xml;
using System.Diagnostics;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3
{
    public static class ParameterFactory
    {
        public static BaseParameter Create( LayoutMap layoutMap, decimal targetPackageVersion,
                                            PGNumber pgn, FieldMetadata field, ParameterInstance instance, ParameterScope scope,
                                            string layoutLocation, XmlElement definition )
        {
            // pgn must be from the SystemParameters Collection
            Debug.Assert( (PGNumber)PGNCollection.SystemParametersStart <= pgn );
            Debug.Assert( pgn <= (PGNumber)PGNCollection.SystemParametersEnd );

            bool isApplicable = DataHelpers.PackageIsApplicable( targetPackageVersion, definition );
            bool isRelevant = BaseParameter.IsRelevant( layoutMap, definition );

            BaseParameter created = null;
            if ( field.Type.IsPrimitive )
            {
                switch ( field.Type.Name )
                {
                    case "Boolean":
                        if ( definition?.Name != "BoolParameter" )
                        {
                            Debug.WriteLine( $"Warning - {definition?.Name ?? "null"} element used for Bool field {pgn}.{field.Name}" );
                        }
                        created = new BoolParameter( pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant );
                        break;
                    default:
                        // If you are here because you used a uint8_t in a parameter definition, use 'HJTypes::Validated UInt8' instead
                        Debug.WriteLine( $"Unsupported Primitive: {field.Type.Name}" );
                        break;
                }
            }
            else if ( field.Type.IsEnum )
            {
                if ( definition?.Name != "EnumParameter" )
                {
                    Debug.WriteLine( $"Warning - {definition?.Name ?? "null"} element used for Enum field {pgn}.{field.Name}" );
                }
                created = new EnumParameter( pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant );
            }
            else if ( field.Type.IsArray )
            {
                if ( field.Type.GetElementType() == typeof( byte ) )
                {
                    // PENDING: We may want to add a string type to protocol - for now we're just assuming all byte[] where
                    // the field width is 8-bits are strings ...
                    // which of course means we can't actually use 8-bit width byte[] for other purposes ...
                    // We can deal with it here, as long as we have a specialised Parameter definition,
                    // However:
                    // "
                    // Pretty much all the CAP (so you _could_ skip this, for this release) unpacking is routed
                    // through the PGHelpers.FieldString() method ... you'll see that 8-bit byte[] is decoded with
                    // ASCII.GetString ... so that's where the assumption that 8-bit byte[] are strings comes from.
                    // If there is anything in the FieldMetadata that could be used to distinguish the two cases,
                    // that would be an easy tweak ... or potentially the FieldString helper method could be pushed
                    // down into the protocol code gen, by making FieldString() an actual method of the pg ...
                    // which is how I implemented SetFieldValue()
                    //
                    // For the NodeRecords, the field packing / unpacking is routed through the ParameterStoreProxy
                    // class (the NodeRecord code gen calls the Fetch or Assign methods - there are a set for normal fields,
                    // and a set for Arrays - start by taking a look at IParameterStore to see the intent. Right now the
                    // assumption is that all arrays are NumericArrayParameter, but you should be able add the IPAddressParameter
                    // cases to FetchIntendedArraySize(), FetchIntendedArrayValue() and AssignRetrievedArrayValue() easily.
                    // "
                    if ( definition?.Name == "TextParameter" )
                    {
                        created = new TextParameter( pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant );
                    }
                    else if ( definition?.Name == "IPAddressParameter" )
                    {
                        created = new IPAddressParameter( pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant );
                    }
                    else if ( ( definition?.Name == "NumericArrayParameter" ) && ( field.Width != 8 ) )
                    {
                        created = new ArrayParameter( layoutMap, targetPackageVersion, pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant );
                    }
                    else
                    {
                        Debug.WriteLine( $"Warning - {definition?.Name ?? "null"} element used for text field {pgn}.{field.Name}" );
                    }
                }
                else
                {
                    created = new ArrayParameter( layoutMap, targetPackageVersion, pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant );
                }
            }
            else
            {
                if ( definition?.Name == "IPAddressParameter" )
                {
                    created = new IPAddressParameter( pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant );
                }
                else
                {
                    if ( definition?.Name != "NumericParameter" )
                    {
                        Debug.WriteLine( $"Warning - {definition?.Name ?? "null"} element used for Numeric field {pgn}.{field.Name}" );
                    }
                    created = new NumericParameter( pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant );
                }
            }
            if ( created is null )
            {
                throw new NotSupportedException( $"Unsupported - Unable to create instance of: {field.Type.Name} for PGN.Field={pgn}.{field.Name} ({field.FieldNo})" );
            }


            return created;
        }
    }

}
