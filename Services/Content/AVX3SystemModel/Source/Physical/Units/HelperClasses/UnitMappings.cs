using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using System;
using System.Collections.Generic;
using System.Linq;

using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class UnitMappings
    {
        private static readonly List<(Type DesignedUnitType, AVX3Types.UnitType UnitType, NodeType NodeType, uint NodeNumber)> _unitNodeConfigurations =
            new List<(Type, AVX3Types.UnitType, NodeType, uint)>
            {
                ( typeof( ACU ), AVX3Types.UnitType.ACU, NodeType.ACUBusGuardian, 0 ),
                ( typeof( ACU ), AVX3Types.UnitType.ACU, NodeType.ACUBusGuardian, 1 ),
                ( typeof( ACU ), AVX3Types.UnitType.ACU, NodeType.ACUControl, 2 ),
                ( typeof( BIU ), AVX3Types.UnitType.BIU, NodeType.BIUConsole, 0 ),
                ( typeof( BIU ), AVX3Types.UnitType.BIU, NodeType.BIUConsole, 1 ),
                ( typeof( BTCU ), AVX3Types.UnitType.BTCU, NodeType.BTCUControl, 0 ),
                ( typeof( BTCU ), AVX3Types.UnitType.BTCU, NodeType.BTCUControl, 1 ),
                ( typeof( CCU ), AVX3Types.UnitType.CCU, NodeType.CCUControl, 0 ),
                ( typeof( CCU ), AVX3Types.UnitType.CCU, NodeType.CCUControl, 1 ),
                ( typeof( DLU ), AVX3Types.UnitType.DLU, NodeType.DLUConsole, 0 ),
                ( typeof( DLU ), AVX3Types.UnitType.DLU, NodeType.DLUConsole, 1 ),
                ( typeof( DPIU ), AVX3Types.UnitType.DPIU, NodeType.DPIUExternalInterface, 0 ),
                ( typeof( DPIU ), AVX3Types.UnitType.DPIU, NodeType.DPIUExternalInterface, 1 ),
                ( typeof( ESIU ), AVX3Types.UnitType.ESIU, NodeType.ESIUBusGuardian, 0 ),
                ( typeof( ESIU ), AVX3Types.UnitType.ESIU, NodeType.ESIUBusGuardian, 1 ),
                ( typeof( ESIU ), AVX3Types.UnitType.ESIU, NodeType.ESIUControlInterface, 2 ),
                ( typeof( FFCU ), AVX3Types.UnitType.FFCU, NodeType.FFCUConsole, 0 ),
                ( typeof( FFCU ), AVX3Types.UnitType.FFCU, NodeType.FFCUConsole, 1 ),
                ( typeof( HJU ), AVX3Types.UnitType.HJU, NodeType.HJUConsole, 0 ),
                ( typeof( HJU ), AVX3Types.UnitType.HJU, NodeType.HJUConsole, 1 ),
                ( typeof( HRIU ), AVX3Types.UnitType.HRIU, NodeType.HRIURemoteInterface, 0 ),
                ( typeof( HRIU ), AVX3Types.UnitType.HRIU, NodeType.HRIURemoteInterface, 1 ),
                ( typeof( HRJU ), AVX3Types.UnitType.HRJU, NodeType.HRJUConsole, 0 ),
                ( typeof( HRJU ), AVX3Types.UnitType.HRJU, NodeType.HRJUConsole, 1 ),
                ( typeof( HTU ), AVX3Types.UnitType.HTU, NodeType.HTUConsole, 0 ),
                ( typeof( HTU ), AVX3Types.UnitType.HTU, NodeType.HTUConsole, 1 ),
                ( typeof( HWU ), AVX3Types.UnitType.HWU, NodeType.HWUConsole, 0 ),
                ( typeof( HWU ), AVX3Types.UnitType.HWU, NodeType.HWUConsole, 1 ),
                ( typeof( JCU ), AVX3Types.UnitType.JCU, NodeType.JCUControl, 0 ),
                ( typeof( JCU ), AVX3Types.UnitType.JCU, NodeType.JCUControl, 1 ),
                ( typeof( LCU ), AVX3Types.UnitType.LCU, NodeType.LCULocalControl, 0 ),
                ( typeof( MBU ), AVX3Types.UnitType.MBU, NodeType.MBUConsole, 0 ),
                ( typeof( MBU ), AVX3Types.UnitType.MBU, NodeType.MBUConsole, 1 ),
                ( typeof( MJU ), AVX3Types.UnitType.MJU, NodeType.MJUConsole, 0 ),
                ( typeof( MJU ), AVX3Types.UnitType.MJU, NodeType.MJUConsole, 1 ),
                ( typeof( SMJU ), AVX3Types.UnitType.SMJU, NodeType.SMJUConsole, 0 ),
                ( typeof( SMJU ), AVX3Types.UnitType.SMJU, NodeType.SMJUConsole, 1 ),
                ( typeof( NTU ), AVX3Types.UnitType.NTU, NodeType.NTUMonitor, 0 ),
                ( typeof( PCU ), AVX3Types.UnitType.PCU, NodeType.PCUPropulsionLine, 0 ),
                ( typeof( PCU ), AVX3Types.UnitType.PCU, NodeType.PCUPropulsionLine, 1 ),
                ( typeof( PCU ), AVX3Types.UnitType.PCU, NodeType.PCUBackupControl, 2 ),
                ( typeof( PCXU ), AVX3Types.UnitType.PCXU, NodeType.PCXUInputOutput, 0 ),
                ( typeof( PCXU ), AVX3Types.UnitType.PCXU, NodeType.PCXUInputOutput, 1 ),
                ( typeof( SDU ), AVX3Types.UnitType.SDU, NodeType.SDUConsole, 0 ),
                ( typeof( SDU ), AVX3Types.UnitType.SDU, NodeType.SDUConsole, 1 ),
                ( typeof( SDU ), AVX3Types.UnitType.SDU, NodeType.SDUDisplay, 2 ),
                ( typeof( SDU ), AVX3Types.UnitType.SDU, NodeType.SDUAPI, 3 ),
                ( typeof( SDU ), AVX3Types.UnitType.SDU, NodeType.SDUSupport, 4 ),
                ( typeof( SJU ), AVX3Types.UnitType.SJU, NodeType.SJUConsole, 0 ),
                ( typeof( SJU ), AVX3Types.UnitType.SJU, NodeType.SJUConsole, 1 ),
                ( typeof( VCU ), AVX3Types.UnitType.VCU, NodeType.VCUControl, 0 ),
                ( typeof( VCU ), AVX3Types.UnitType.VCU, NodeType.VCUGateKeeper, 1 ),
                ( typeof( VDRIU ), AVX3Types.UnitType.VDRIU, NodeType.VDRIUBusGuardian, 0 ),
                ( typeof( VDRIU ), AVX3Types.UnitType.VDRIU, NodeType.VDRIUBusGuardian, 1 ),
                ( typeof( VDRIU ), AVX3Types.UnitType.VDRIU, NodeType.VDRIUExternalInterface, 2 ),
                ( typeof( XCIU ), AVX3Types.UnitType.XCIU, NodeType.XCIUBusGuardian, 0 ),
                ( typeof( XCIU ), AVX3Types.UnitType.XCIU, NodeType.XCIUBusGuardian, 1 ),
                ( typeof( XCIU ), AVX3Types.UnitType.XCIU, NodeType.XCIUControlInterface, 2 ),
                ( typeof( XIU ), AVX3Types.UnitType.XIU, NodeType.XIUBusGuardian, 0 ),
                ( typeof( XIU ), AVX3Types.UnitType.XIU, NodeType.XIUBusGuardian, 1 ),
                ( typeof( XIU ), AVX3Types.UnitType.XIU, NodeType.XIUExternalInterface, 2 ),
            };

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////


        ///////////////////////////////////////////////////////////////////////
        // Public routines
        ///////////////////////////////////////////////////////////////////////

        public static AVX3Types.UnitType AVX3UnitTypeOf( Unit designedUnit )
        {
            var designedUnitType = designedUnit.GetType();

            var result = _unitNodeConfigurations.First( x => x.DesignedUnitType == designedUnitType );

            return result.UnitType;
        }

        public static Type DesignedUnitTypeFrom( AVX3Types.UnitType unitType )
        {
            var result = _unitNodeConfigurations.First( x => x.UnitType == unitType );

            return result.DesignedUnitType;
        }

        public static NodeType NodeTypeFrom( AVX3Types.UnitType unitType, uint nodeNumber )
        {
            var result = _unitNodeConfigurations.FirstOrDefault( x => x.UnitType == unitType &&
                                                                 x.NodeNumber == nodeNumber );


            return ( result == default ) ? NodeType.Unknown : result.NodeType;
        }

        public static AVX3Types.UnitType UnitTypeFrom( NodeType nodeType )
        {
            var result = _unitNodeConfigurations.FirstOrDefault( x => x.NodeType == nodeType );

            return ( result == default ) ? AVX3Types.UnitType.Unknown : result.UnitType;
        }

        public static IEnumerable<NodeNumber> NodeNumbersOf( AVX3Types.UnitType unitType, NodeType nodeType )
        {
            return _unitNodeConfigurations.Where( x => x.UnitType == unitType &&
                                                       x.NodeType == nodeType )
                                          .Select( x => (NodeNumber)x.NodeNumber );
        }

        public static IEnumerable<(NodeType NodeType, uint NodeNumber)> NodesOf( AVX3Types.UnitType unitType )
        {
            return _unitNodeConfigurations.Where( x => x.UnitType == unitType )
                                          .Select( x => ( x.NodeType, x.NodeNumber ) );
        }

        public static uint FirstNodeNumberOf( NodeType nodeType )
        {
            return _unitNodeConfigurations.First( x => x.NodeType == nodeType ).NodeNumber;
        }

        public static IEnumerable<(NodeType NodeType, uint NodeNumber)> NodesOf( Unit designedUnit )
        {
            return _unitNodeConfigurations.Where( x => x.DesignedUnitType == designedUnit.GetType() )
                                          .Select( x => (x.NodeType, x.NodeNumber) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private routines
        ///////////////////////////////////////////////////////////////////////

    }
}
