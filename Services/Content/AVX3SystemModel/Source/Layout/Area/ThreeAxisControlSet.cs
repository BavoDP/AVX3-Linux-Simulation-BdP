using System.Collections.Generic;
using System.Linq;
using System.Xml.Serialization;

using HamJet.Models.Support;
using HamJet.Models.Support.Vessels;

namespace HamJet.Models.SystemModels.AVX3
{
    public enum ThreeAxisControlSetType
    {
        MouseBoat = 0,
        ManoeuvringJoystick = 1,
        HandheldRemote = 2,
        TwoAxisManoeuvringJoystick = 3,
    }

    public class ThreeAxisControlSet : RemoteControlSet
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ThreeAxisControlSet()
        {
            this.Type = new EnumDataValue<ThreeAxisControlSetType>( ThreeAxisControlSetType.MouseBoat );
            this.GainInputsAreFitted = new BooleanDataValue( false );
            this.ThrustHoldModeInputIsFitted = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement("Type")]
        public EnumDataValue<ThreeAxisControlSetType> Type { get; set; }

        [XmlElement( "GainInputsAreFitted" )]
        public BooleanDataValue GainInputsAreFitted { get; set; }

        [XmlElement( "GainInputs" )]
        public GainInputs GainInputs { get; set; }

        [XmlElement( "ThrustHoldModeInputIsFitted" )]
        public BooleanDataValue ThrustHoldModeInputIsFitted { get; set; }

        [XmlElement("ThrustHoldModeInput")]
        public Input ThrustHoldModeInput { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        static public IEnumerable<ThreeAxisControlSetType> AvailableTypes( PropulsionLineConfiguration propulsionLineConfiguration )
        {
            if ( propulsionLineConfiguration == PropulsionLineConfiguration.Single )
            {
                // PENDING: HRU is possible when we have hardware support.
                //          For now, we hide it from the user.
                return new[] { ThreeAxisControlSetType.TwoAxisManoeuvringJoystick };
            }
            else if ( propulsionLineConfiguration != PropulsionLineConfiguration.Invalid )
            {
                return new[] { ThreeAxisControlSetType.MouseBoat,
                               ThreeAxisControlSetType.ManoeuvringJoystick,
                               ThreeAxisControlSetType.TwoAxisManoeuvringJoystick,
                               ThreeAxisControlSetType.HandheldRemote };
            }
            else
            {
                return Enumerable.Empty<ThreeAxisControlSetType>();
            }
        }
    }
}
