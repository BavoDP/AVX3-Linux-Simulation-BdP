using System;
using System.IO;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System.Collections.Generic;
using System.Diagnostics;

namespace HamJet.Models.SystemModels.AVX3
{
    /// <summary>
    /// A helper class for the System Model.
    /// Converts a PropulsionLineLocation into an index suitable for arrays
    /// </summary>
    public static class PropulsionLineMap
    {
        private static readonly int CentreJetIndexMask =          ( 1 << PropulsionLineMap.Index( PropulsionLineLocation.Centre ) );
        private static readonly int PortOuterJetIndexMask =       ( 1 << PropulsionLineMap.Index( PropulsionLineLocation.PortOuter ) );
        private static readonly int StarboardOuterJetIndexMask =  ( 1 << PropulsionLineMap.Index( PropulsionLineLocation.StarboardOuter ) );
        private static readonly int PortInnerJetIndexMask =       ( 1 << PropulsionLineMap.Index( PropulsionLineLocation.PortInner ) );
        private static readonly int StarboardInnerJetIndexMask =  ( 1 << PropulsionLineMap.Index( PropulsionLineLocation.StarboardInner ) );
        private static readonly int CentrePortJetIndexMask =      ( 1 << PropulsionLineMap.Index( PropulsionLineLocation.CentrePort ) );
        private static readonly int CentreStarboardJetIndexMask = ( 1 << PropulsionLineMap.Index( PropulsionLineLocation.CentreStarboard ) );

        private static readonly int TwinJetIndexMap =   ( PortOuterJetIndexMask + StarboardOuterJetIndexMask );
        private static readonly int TripleJetIndexMap = ( PortOuterJetIndexMask + StarboardOuterJetIndexMask + CentreJetIndexMask );
        private static readonly int QuadJetIndexMap =   ( PortOuterJetIndexMask + StarboardOuterJetIndexMask + PortInnerJetIndexMask + StarboardInnerJetIndexMask );
        private static readonly int QuinJetIndexMap =   ( PortOuterJetIndexMask + StarboardOuterJetIndexMask + PortInnerJetIndexMask +
                                                          StarboardInnerJetIndexMask + CentreJetIndexMask );
        private static readonly int HexJetIndexMap =    ( PortOuterJetIndexMask + StarboardOuterJetIndexMask + PortInnerJetIndexMask +
                                                          StarboardInnerJetIndexMask + CentrePortJetIndexMask + CentreStarboardJetIndexMask );

        private static readonly int[] PropulsionLineIndexMap = { CentreJetIndexMask, TwinJetIndexMap, TripleJetIndexMap, QuadJetIndexMap, QuinJetIndexMap, HexJetIndexMap };

        private static readonly int[] SingleJetIndexMapList = { 4 };
        private static readonly int[] TwinJetIndexMapList = { 0, 1 };
        private static readonly int[] TripleJetIndexMapList = { 0, 4, 1 };
        private static readonly int[] QuadJetIndexMapList = { 0, 2, 3, 1 };
        private static readonly int[] QuinJetIndexMapList = { 0, 2, 4, 3, 1};
        private static readonly int[] HexJetIndexMapList = { 0, 2, 4, 5, 3, 1 };

        public static readonly Dictionary<int, List<PropulsionLineLocation>> Locations =
        new()
        {
            [0] = new()
            {
            },
            [1] = new()
            {
                    PropulsionLineLocation.Centre
            },
            [2] = new()
            {
                    PropulsionLineLocation.PortOuter,
                    PropulsionLineLocation.StarboardOuter
            },
            [3] = new()
            {
                    PropulsionLineLocation.PortOuter,
                    PropulsionLineLocation.Centre,
                    PropulsionLineLocation.StarboardOuter
            },
            [4] = new()
            {
                    PropulsionLineLocation.PortOuter,
                    PropulsionLineLocation.PortInner,
                    PropulsionLineLocation.StarboardInner,
                    PropulsionLineLocation.StarboardOuter
            }
        };

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        //IMPORTANT: This function MUST be kept aligned to its C++ equivalent
        //           (see PropulsionLineMap.cpp which should be in the same directory as this file).
        //PENDING: This would be improved if code generation or swig...or anything else
        //         would force this to be kept aligned.
        public static int Index( PropulsionLineLocation location )
        {
            int mapIndex = -1;

            switch ( location )
            {
                case PropulsionLineLocation.PortOuter:
                    mapIndex = 0;
                    break;
                case PropulsionLineLocation.StarboardOuter:
                    mapIndex = 1;
                    break;
                case PropulsionLineLocation.PortInner:
                    mapIndex = 2;
                    break;
                case PropulsionLineLocation.StarboardInner:
                    mapIndex = 3;
                    break;
                case PropulsionLineLocation.Centre:
                case PropulsionLineLocation.CentrePort:
                    mapIndex = 4;
                    break;
                case PropulsionLineLocation.CentreStarboard:
                    mapIndex = 5;
                    break;
                case PropulsionLineLocation.Unknown:
                default:
                    // Do nothing, leave as -1.
                    break;
            }

            return mapIndex;
        }

        //IMPORTANT: This function MUST be kept aligned to its C++ equivalent
        //           (see PropulsionLineMap.cpp which should be in the same directory as this file).
        //PENDING: This would be improved if code generation or swig...or anything else
        //         would force this to be kept aligned.
        public static PropulsionLineLocation Location( int mapIndex, int numberOfPropulsionLines )
        {
            PropulsionLineLocation location = PropulsionLineLocation.Unknown;

            switch ( mapIndex )
            {
                case 0:
                    location = PropulsionLineLocation.PortOuter;
                    break;
                case 1:
                    location = PropulsionLineLocation.StarboardOuter;
                    break;
                case 2:
                    location = PropulsionLineLocation.PortInner;
                    break;
                case 3:
                    location = PropulsionLineLocation.StarboardInner;
                    break;
                case 4:
                    // This has a centre jet if the number of Propulsion-Lines is odd:
                    if ( numberOfPropulsionLines % 2 == 1 )
                    {
                        location = PropulsionLineLocation.Centre;
                    }
                    else
                    {
                        location = PropulsionLineLocation.CentrePort;
                    }
                    break;
                case 5:
                    location = PropulsionLineLocation.CentreStarboard;
                    break;
                default:
                    // Do nothing, leave as Unknown.
                    break;
            }

            return location;
        }

        // WARNING: This should only be used for ordering propulsion lines from
        //          PortOuter to StarboardOuter in logical location order
        //          i.e. PO - PI - PC - C - SC- SI - SO
        //
        // NOTE: Centre and PC/SC cannot exist at the same time
        public static int PhysicalLocationOrder( PropulsionLineLocation location )
        {
            int physicalLocationOrder = -1;

            // This return index in LogicalPropulsionLines
            switch ( location )
            {
                case PropulsionLineLocation.PortOuter:
                    physicalLocationOrder = 0;
                    break;
                case PropulsionLineLocation.PortInner:
                    physicalLocationOrder = 1;
                    break;
                case PropulsionLineLocation.Centre:
                case PropulsionLineLocation.CentrePort:
                    physicalLocationOrder = 2;
                    break;
                case PropulsionLineLocation.CentreStarboard:
                    physicalLocationOrder = 3;
                    break;
                case PropulsionLineLocation.StarboardInner:
                    physicalLocationOrder = 4;
                    break;
                case PropulsionLineLocation.StarboardOuter:
                    physicalLocationOrder = 5;
                    break;
                case PropulsionLineLocation.Unknown:
                default:
                    // Do nothing, leave as -1.
                    break;
            }

            return physicalLocationOrder;
        }

        // WARNING: This should only be used for ordering electrical systems scopes
        //          in logical location order.
        //          This assumes the set of scopes present on a vessel with either be
        //          - Vessel Only
        //          - Port & Starboard Only
        //          - Propulsion-Line specific only (which makes the same assumptions as PhysicalLocationOrder)
        //
        public static int PhysicalScopeOrder( ElectricalSystemScope scope )
        {
            int physicalLocationOrder = -1;

            // This return index in LogicalPropulsionLines
            switch ( scope )
            {
                case ElectricalSystemScope.Vessel:
                case ElectricalSystemScope.Port:
                case ElectricalSystemScope.PortOuter:
                    physicalLocationOrder = 0;
                    break;
                case ElectricalSystemScope.Starboard:
                case ElectricalSystemScope.PortInner:
                    physicalLocationOrder = 1;
                    break;
                case ElectricalSystemScope.Centre:
                case ElectricalSystemScope.CentrePort:
                    physicalLocationOrder = 2;
                    break;
                case ElectricalSystemScope.CentreStarboard:
                    physicalLocationOrder = 3;
                    break;
                case ElectricalSystemScope.StarboardInner:
                    physicalLocationOrder = 4;
                    break;
                case ElectricalSystemScope.StarboardOuter:
                    physicalLocationOrder = 5;
                    break;
                case ElectricalSystemScope.Unknown:
                default:
                    // Do nothing, leave as -1.
                    break;
            }

            return physicalLocationOrder;
        }

        public static bool PropulsionLineIndexIsRelevant( int numberOfPropulsionLines, int index )
        {
            int indexMap = 0;

            if ( ( numberOfPropulsionLines >= 1 ) && ( numberOfPropulsionLines <= 6 ) )
            {
                indexMap = PropulsionLineIndexMap[numberOfPropulsionLines - 1];
            }
            else
            {
                // Unusable P-Line Count given
                Record.Error( "Unusable Propulsion-Line Count given", "PropulsionLineMap", default, true );
            }

            return ( ( ( indexMap >> index ) & 1 ) == 1 );
        }

        public static PropulsionLineLocation[] PropulsionLineIndexMapFromNumPropulsionLines( int numberOfPropulsionLines )
        {
            int[] indexMap = new int[numberOfPropulsionLines];


            // This return index in LogicalPropulsionLines
            switch (numberOfPropulsionLines)
            {
                case 1:
                    indexMap = SingleJetIndexMapList;
                    break;
                case 2:
                    indexMap = TwinJetIndexMapList;
                    break;
                case 3:
                    indexMap = TripleJetIndexMapList;
                    break;
                case 4:
                    indexMap = QuadJetIndexMapList;
                    break;
                case 5:
                    indexMap = QuinJetIndexMapList;
                    break;
                case 6:
                    indexMap = HexJetIndexMapList;
                    break;
                default:
                    // Do nothing, leave as -1.
                    break;
            }

            PropulsionLineLocation[] indexMapToPropulsionLine = new PropulsionLineLocation[numberOfPropulsionLines];

            for (int i = 0; i < indexMap.Length; i++)
            {
                indexMapToPropulsionLine[i] = Location( indexMap[i], numberOfPropulsionLines );
            }

            return indexMapToPropulsionLine;
        }
    }

    public class PropulsionLineIndexed<T> where T : new()
    {
        private readonly Dictionary<PropulsionLineLocation, T> _items = new Dictionary<PropulsionLineLocation, T>();

        public T this[PropulsionLineLocation location]
        {
            get
            {
                if ( !_items.ContainsKey( location ) )
                {
                    _items[location] = new T();
                }
                return _items[location];
            }
        }

    }
}
