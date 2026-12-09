using System;
using System.Collections.Generic;
using System.Xml.Serialization;
using HamJet.Types.HJTypes;

namespace HamJet.HWEmulation.Model
{
    public class VRU : HALPort
    {
        private static ushort _vruPortCount = 0;

        private ChangeDetector<AngleRadiansBipolar> _orientationRoll;
        private ChangeDetector<AngleRadiansBipolar> _orientationPitch;
        private ChangeDetector<AngleRadiansBipolar> _orientationYaw;
        private ChangeDetector<AccelerationBipolar> _accelerationX;
        private ChangeDetector<AccelerationBipolar> _accelerationY;
        private ChangeDetector<AccelerationBipolar> _accelerationZ;
        private ChangeDetector<AngularVelocityBipolar> _velocityRoll;
        private ChangeDetector<AngularVelocityBipolar> _velocityPitch;
        private ChangeDetector<AngularVelocityBipolar> _velocityYaw;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public VRU() : base( _vruPortCount++ )
        {
            this.Type = default( UInt32 );

            // Default value initialisation - Flat and Stationary
            _orientationRoll = new ChangeDetector<AngleRadiansBipolar>( new AngleRadiansBipolar( 0.0 ) );
            _orientationPitch = new ChangeDetector<AngleRadiansBipolar>( new AngleRadiansBipolar( 0.0 ) );
            _orientationYaw = new ChangeDetector<AngleRadiansBipolar>( new AngleRadiansBipolar( 0.0 ) );
            _velocityRoll = new ChangeDetector<AngularVelocityBipolar>( new AngularVelocityBipolar( 0.0 ) );
            _velocityPitch = new ChangeDetector<AngularVelocityBipolar>( new AngularVelocityBipolar( 0.0 ) );
            _velocityYaw = new ChangeDetector<AngularVelocityBipolar>( new AngularVelocityBipolar( 0.0 ) );
            _accelerationX = new ChangeDetector<AccelerationBipolar>( new AccelerationBipolar( 0.0 ) );
            _accelerationY = new ChangeDetector<AccelerationBipolar>( new AccelerationBipolar( 0.0 ) );
            _accelerationZ = new ChangeDetector<AccelerationBipolar>( new AccelerationBipolar( -9.8066 ) );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "type" )]
        public VRUType Type { get; set; }

        [XmlIgnore]
        public AngleRadiansBipolar OrientationRoll
        {
            get => _orientationRoll;

            set
            {
                if ( _orientationRoll.Update(value) )
                {
                    this.SignalPropertyChanged( nameof( this.OrientationRoll ) );
                }
            }
        }

        [XmlIgnore]
        public AngleRadiansBipolar OrientationPitch
        {
            get => _orientationPitch;

            set
            {
                if ( _orientationPitch.Update( value ) )
                {
                    this.SignalPropertyChanged( nameof( this.OrientationPitch ) );
                }
            }
        }

        [XmlIgnore]
        public AngleRadiansBipolar OrientationYaw
        {
            get => _orientationYaw;

            set
            {
                if ( _orientationYaw.Update(value) )
                {
                    this.SignalPropertyChanged( nameof( this.OrientationYaw ) );
                }
            }
        }

        [XmlIgnore]
        public AccelerationBipolar AccelerationX
        {
            get => _accelerationX;

            set
            {
                if (_accelerationX.Update(value))
                {
                    this.SignalPropertyChanged( nameof( this.AccelerationX ) );
                }
            }
        }

        [XmlIgnore]
        public AccelerationBipolar AccelerationY
        {
            get => _accelerationY;

            set
            {
                if (_accelerationY.Update( value ))
                {
                    this.SignalPropertyChanged( nameof( this.AccelerationY ) );
                }
            }
        }

        [XmlIgnore]
        public AccelerationBipolar AccelerationZ
        {
            get => _accelerationZ;

            set
            {
                if(_accelerationZ.Update(value))
                {
                    this.SignalPropertyChanged( nameof( this.AccelerationZ ) );
                }
            }
        }

        [XmlIgnore]
        public AngularVelocityBipolar VelocityRoll
        {
            get => _velocityRoll;

            set
            {
                if (_velocityRoll.Update(value))
                {
                    this.SignalPropertyChanged( nameof( this.VelocityRoll ) );
                }
            }
        }

        [XmlIgnore]
        public AngularVelocityBipolar VelocityPitch
        {
            get => _velocityPitch;

            set
            {
                if (_velocityPitch.Update(value))
                {
                    this.SignalPropertyChanged( nameof( this.VelocityPitch ) );
                }
            }
        }

        [XmlIgnore]
        public AngularVelocityBipolar VelocityYaw
        {
            get => _velocityYaw;

            set
            {
                if (_velocityYaw.Update(value))
                {
                    this.SignalPropertyChanged( nameof( this.VelocityYaw ) );
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _vruPortCount = 0;
        }
    }
}
