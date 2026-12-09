using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;

using HamJet.Data.Utilities;

namespace HamJet.Protocols.BaseProtocol
{
    /// A Parameter Group based Protocol consists of (at least) a PGNumber enum with a value for each Parameter Group in the Protocol,
    /// and a set of classes implementing IParameterGroup, each corresponding to a Parameter Group Number.
    /// An instance of this class can be created per-Protocol to provide the ability to map a Parameter Group Number to the corresponding
    /// IParameterGroup implementation, to assist with decoding.
    public class Protocol<PGNumber> where PGNumber : struct
    {
        private Dictionary<PGNumber, TypeInfo> _parameterGroups;
        // An assembly can optionally define a static method in ProtocolDefinitions that acts as a de-multiplex function,
        // to explicitly disambiguate between multiple Parameter Groups with the same PGN.
        // It requires the parameter group provided to have already been unpacked.
        // It returns an empty parameter group of the correct type, or null if the parameter group is not multiplexed.
        // Signature: static IParameterGroup Demultiplex( IParameterGroup basePG, byte sourceAddress, byte destinationAddress )
        private Func<IParameterGroup, byte, byte, IParameterGroup> _demultiplex;

        /// Construct a Protocol. Performs runtime reflection on the Assembly that defines the given PGNumber enum,
        /// to populate a dictionary that maps each PGNumber to a Type that implements IParameterGroup.
        ///
        public Protocol()
        {
            _parameterGroups = new Dictionary<PGNumber, TypeInfo>();

            var protocolAssembly = Assembly.GetAssembly( typeof( PGNumber ) );
            var parameterGroups = protocolAssembly
                .DefinedTypes
                .Where( ( t ) => t.ImplementedInterfaces.Contains( typeof( IParameterGroup ) ) );

            var includingDuplicates = new Dictionary<PGNumber, List<TypeInfo>>();
            foreach ( var parameterGroup in parameterGroups)
            {
                if ( Enum.TryParse( $"PGN{parameterGroup.Name}", out PGNumber pgn ) )
                {
                    if ( includingDuplicates.TryGetValue( pgn, out var alreadyAdded ) )
                    {
                        alreadyAdded.Add( parameterGroup );
                    }
                    else
                    {
                        includingDuplicates.Add( pgn, new List<TypeInfo> { parameterGroup } );
                    }
                }
            }

            // If multiple Parameter Groups exist with the same PGN, choose the one with the fewest number of fields,
            // as a rough heuristic. It is assumed in this case that we are dealing with a "multiplexed" Parameter Group,
            // where one field acts as the discriminant. In this case the base PG should always have the fewest number of fields,
            // as the "extended" Parameter Group definitions will contain both the discriminant (as a fixed value field) and their own fields.
            foreach ( var maybeDuplicateEntry in includingDuplicates )
            {
                // Note: OrderBy is a stable sort, while List.Sort is unstable. If there are multiple PGs with the same number of fields,
                // a stable sort will choose the one that appears first in the Assembly, which should be a good tie-breaker.
                var chosenPGType = maybeDuplicateEntry.Value.OrderBy( ( pg ) => pg.DeclaredFields.Count() ).First();
                _parameterGroups.Add( maybeDuplicateEntry.Key, chosenPGType );
            }

            _demultiplex = FindDemultiplexFunction( protocolAssembly );
        }

        /// Get the Parameter Group class corresponding to the given PGN.
        /// Returns an empty instance (i.e. not yet unpacked) of the IParameterGroup corresponding to the given PGN,
        /// or null if no such PGN exists in this Protocol.
        ///
        public IParameterGroup GetParameterGroup( PGNumber pgn )
        {
            if ( _parameterGroups.TryGetValue( pgn, out var pgType))
            {
                return (IParameterGroup)Activator.CreateInstance( pgType );
            }
            return null;
        }

        /// Decode a Parameter Group from the given PGN, source address, destination address, and data.
        /// Returns an unpacked instance of the IParameterGroup corresponding to the given PGN,
        /// or null if no such PGN exists in this Protocol.
        /// Automatically invokes the demultiplexor if one is defined in ProtocolDefinitions,
        /// to disambiguate between multiple Parameter Groups with the same PGN.
        ///
        public IParameterGroup Decode( PGNumber pgn, byte sourceAddress, byte destinationAddress, byte[] data )
        {
            // Get the first defined PG for a given PGN, and unpack it.
            // This is chosen as the "base" PG for a given PGN, and usually contains a discriminant field that can be used by the demultiplexor.
            var pg = GetParameterGroup( pgn );
            pg?.Unpack( new Unpacker( data ) );
            // The demultiplex function only has access to the base PG, so it returns an empty PG.
            // We need to then unpack the original data again, into the new context.
            var demux = _demultiplex?.Invoke( pg, sourceAddress, destinationAddress );
            demux?.Unpack( new Unpacker( data ) );
            return demux ?? pg;
        }

        private static Func<IParameterGroup, byte, byte, IParameterGroup> FindDemultiplexFunction( Assembly protocolAssembly )
        {
            // Signature: static IParameterGroup Demultiplex( IParameterGroup firstInSet, byte sourceAddress, byte destinationAddress )
            Type definitions = protocolAssembly.DefinedTypes
                .FirstOrDefault( type => type is { IsClass: true, Name: "ProtocolDefinitions" } );

            MethodInfo method = definitions?.GetMethod(
                "Demultiplex",
                BindingFlags.Public | BindingFlags.Static,
                binder: null,
                types: [typeof( IParameterGroup ), typeof( byte ), typeof( byte )],
                modifiers: null );

            return method?.CreateDelegate<Func<IParameterGroup, byte, byte, IParameterGroup>>();
        }
    }
}
