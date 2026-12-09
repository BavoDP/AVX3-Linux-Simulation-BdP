using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class GPIOChannel : HALChannel
    {
        private ChangeDetector<GPIOPinLevel> _defaultLevel;
        private ChangeDetector<GPIOPinLevel> _level;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public GPIOChannel()
        {
            this.Type = GPIOPinType.Input;
            this.AlternateIdentifier = default( UInt32 );
            this.Mode = GPIOPinMode.NA;
            this.Pull = GPIOPinPull.None;
            this.Sense = GPIOPinSense.Normal;
            this.InitialState = GPIOPinState.Inactive;

            _defaultLevel = new ChangeDetector<GPIOPinLevel>();
            _level = new ChangeDetector<GPIOPinLevel>( GPIOPinLevel.Floating );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "type" )]
        public GPIOPinType Type { get; set; }

        [XmlAttribute( "alternateid" )]
        public UInt32 AlternateIdentifier { get; set; }

        [XmlAttribute( "mode" )]
        public GPIOPinMode Mode { get; set; }

        [XmlAttribute( "pull" )]
        public GPIOPinPull Pull { get; set; }

        [XmlAttribute( "sense" )]
        public GPIOPinSense Sense { get; set; }

        [XmlAttribute( "initial" )]
        public GPIOPinState InitialState
        {
            // "Initial State" is effectively the same as "simdefault" for Output channels.
            // Yes, if you really, really want to you can set up your XML to have them in conflict - but this captures
            // the 99% use-case...
            get
            {
                if ( this.Sense == GPIOPinSense.Inverted )
                {
                    return ( _defaultLevel == GPIOPinLevel.Lo ) ? GPIOPinState.Active : GPIOPinState.Inactive;
                }
                else
                {
                    return ( _defaultLevel == GPIOPinLevel.Hi ) ? GPIOPinState.Active : GPIOPinState.Inactive;
                }
            }
            set
            {
                // Only override the Default if we're an Output
                if ( this.Type == GPIOPinType.Output )
                {
                    this.State = value;
                    this.DefaultLevel = this.Level;
                }
            }
        }

        [XmlAttribute( "simdefault" )]
        public GPIOPinLevel DefaultLevel
        {
            get { return _defaultLevel; }
            set
            {
                if ( _defaultLevel.Update( value ) )
                {
                    this.Level = _defaultLevel;
                }
            }
        }

        [XmlIgnore()]
        public GPIOPinLevel Level
        {
            get
            {
                return _level;
            }
            set
            {
                if ( _level.Update( value ) )
                {
                    base.SignalPropertyChanged( nameof( this.Level ) );
                    base.SignalPropertyChanged( nameof( this.State ) );
                }
            }
        }

        [XmlIgnore()]
        public GPIOPinState State
        {
            get
            {
                // 'Floating' pins return as 'Inactive' - this is deliberate
                if ( this.Sense == GPIOPinSense.Inverted )
                {
                    return ( _level == GPIOPinLevel.Lo ) ? GPIOPinState.Active : GPIOPinState.Inactive;
                }
                else
                {
                    return ( _level == GPIOPinLevel.Hi ) ? GPIOPinState.Active : GPIOPinState.Inactive;
                }
            }
            set
            {
                // Cannot set a pin to 'Floating' level via State - this is deliberate
                if ( this.Sense == GPIOPinSense.Inverted )
                {
                    this.Level = ( GPIOPinState.Active == value ) ? GPIOPinLevel.Lo : GPIOPinLevel.Hi;
                }
                else
                {
                    this.Level = ( GPIOPinState.Active == value ) ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;
                }
            }
        }

    }
}
