namespace HamJet.Types.HJTypes
{
    /// Utility functions for operating on HJ Types.
    public static class Utilities
    {
        /// Determine whether an ElectricalSystemScope matches a PropulsionLineLocation.
        public static bool Matches( ElectricalSystemScope scope, PropulsionLineLocation location )
        {
            switch ( location )
            {
                case PropulsionLineLocation.PortOuter:
                    return ( scope == ElectricalSystemScope.PortOuter ) ||
                           ( scope == ElectricalSystemScope.Port );
                case PropulsionLineLocation.StarboardOuter:
                    return ( scope == ElectricalSystemScope.StarboardOuter ) ||
                           ( scope == ElectricalSystemScope.Starboard );
                case PropulsionLineLocation.PortInner:
                    return ( scope == ElectricalSystemScope.PortInner ) ||
                           ( scope == ElectricalSystemScope.Port );
                case PropulsionLineLocation.StarboardInner:
                    return ( scope == ElectricalSystemScope.StarboardInner ) ||
                           ( scope == ElectricalSystemScope.Starboard );
                case PropulsionLineLocation.CentrePort:
                    return ( scope == ElectricalSystemScope.CentrePort ) ||
                           ( scope == ElectricalSystemScope.Port );
                case PropulsionLineLocation.Centre:
                    return ( scope == ElectricalSystemScope.Centre );
                case PropulsionLineLocation.CentreStarboard:
                    return ( scope == ElectricalSystemScope.CentreStarboard ) ||
                           ( scope == ElectricalSystemScope.Starboard );
                case PropulsionLineLocation.Unknown:
                default:
                    return false;
            }
        }
    }
}
