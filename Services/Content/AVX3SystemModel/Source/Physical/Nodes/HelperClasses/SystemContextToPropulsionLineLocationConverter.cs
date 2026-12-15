
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public static class SystemContextToPropulsionLineLocationConverter
    {
        public static HJTypes.PropulsionLineLocation Convert( AVX3Types.SystemContext systemContext )
        {
            HJTypes.PropulsionLineLocation location = HJTypes.PropulsionLineLocation.Unknown;

            switch ( systemContext )
            {
                case AVX3Types.SystemContext.PortOuter:
                    location = HJTypes.PropulsionLineLocation.PortOuter;
                    break;

                case AVX3Types.SystemContext.PortInner:
                    location = HJTypes.PropulsionLineLocation.PortInner;
                    break;

                case AVX3Types.SystemContext.StarboardOuter:
                    location = HJTypes.PropulsionLineLocation.StarboardOuter;
                    break;

                case AVX3Types.SystemContext.StarboardInner:
                    location = HJTypes.PropulsionLineLocation.StarboardInner;
                    break;

                case AVX3Types.SystemContext.CentrePort:
                    location = HJTypes.PropulsionLineLocation.CentrePort;
                    break;

                case AVX3Types.SystemContext.CentreStarboard:
                    location = HJTypes.PropulsionLineLocation.CentreStarboard;
                    break;

                case AVX3Types.SystemContext.Centre:
                    location = HJTypes.PropulsionLineLocation.Centre;
                    break;

                default:
                    // Not relevant to Propulsion Line Location - Leave Unknown
                    break;
            }

            return location;
        }
    }
}
