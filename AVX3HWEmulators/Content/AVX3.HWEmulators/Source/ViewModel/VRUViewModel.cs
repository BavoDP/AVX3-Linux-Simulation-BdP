using HamJet.HWEmulation.Model;
using HamJet.MVVM.ViewModel;
using HamJet.Types.HJTypes;

namespace AVX3.HWEmulators.ViewModel
{
    public class VRUViewModel : BaseViewModel
    {
        private float _orientationRoll;
        private float _orientationPitch;
        private float _orientationYaw;
        private float _velocityRoll;
        private float _velocityPitch;
        private float _velocityYaw;
        private float _accelerationX;
        private float _accelerationY;
        private float _accelerationZ;

        private VRU _vru;
        private bool _bridgeExternalPipe;

        public VRUViewModel( string name, VRU vru ) : base( name )
        {

            // Default value initialisation - Flat and Stationary
            this.OrientationRoll = 0.00f;
            this.OrientationPitch = 0.00f;
            this.OrientationYaw = 0.00f;
            this.VelocityRoll = 0.00f;
            this.VelocityPitch = 0.00f;
            this.VelocityYaw = 0.00f;
            this.AccelerationX = 0.00f;
            this.AccelerationY = 0.00f;
            this.AccelerationZ = -9.8066f;

            // Most VRUs report the orientation angle from -pi to +pi
            this.MinOrientationAngle = -3.14159f;
            this.MaxOrientationAngle = 3.14159f;
            // Min/Max of the "Angular, Velocity Bipolar" type
            this.MinVelocity = -3.275f;
            this.MaxVelocity = 3.275f;
            // Min/Max of the "Acceleration, Bipolar" type
            this.MinAcceleration = -65.5f;
            this.MaxAcceleration = 65.5f;

            _vru = vru;

            this.BridgeExternalPipe = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Properties
        ///////////////////////////////////////////////////////////////////////
        public bool BridgeExternalPipe
        {
            get => _bridgeExternalPipe;
            set
            {
                _bridgeExternalPipe = value;
                this.ValuesAreEditable = !value;
                this.SignalPropertyChanged( nameof( this.BridgeExternalPipe ) );
                this.SignalPropertyChanged( nameof( this.ValuesAreEditable ) );
            }
        }

        public bool ValuesAreEditable { get; private set; }

        public float OrientationRoll
        {
            get => _orientationRoll;

            set
            {
                _orientationRoll = value;
                this.SignalPropertyChanged( nameof( this.OrientationRoll ) );
                if ( _vru != null )
                {
                    _vru.OrientationRoll = new AngleRadiansBipolar(value);
                }
            }
        }

        public float OrientationPitch
        {
            get => _orientationPitch;

            set
            {
                _orientationPitch = value;
                this.SignalPropertyChanged( nameof( this.OrientationPitch ) );
                if ( _vru != null )
                {
                    _vru.OrientationPitch = new AngleRadiansBipolar( value );
                }
            }
        }

        public float OrientationYaw
        {
            get => _orientationYaw;

            set
            {
                _orientationYaw = value;
                this.SignalPropertyChanged( nameof( this.OrientationYaw ) );
                if ( _vru != null )
                {
                    _vru.OrientationYaw = new AngleRadiansBipolar( value );
                }
            }
        }

        public float VelocityRoll
        {
            get => _velocityRoll;

            set
            {
                _velocityRoll = value;
                this.SignalPropertyChanged( nameof( this.VelocityRoll ) );
                if ( _vru != null )
                {
                    _vru.VelocityRoll = new AngularVelocityBipolar( value );
                }
            }
        }

        public float VelocityPitch
        {
            get => _velocityPitch;

            set
            {
                _velocityPitch = value;
                this.SignalPropertyChanged( nameof( this.VelocityPitch ) );
                if ( _vru != null )
                {
                    _vru.VelocityPitch = new AngularVelocityBipolar( value );
                }
            }
        }

        public float VelocityYaw
        {
            get => _velocityYaw;

            set
            {
                _velocityYaw = value;
                this.SignalPropertyChanged( nameof( this.VelocityYaw ) );
                if ( _vru != null )
                {
                    _vru.VelocityYaw = new AngularVelocityBipolar( value );
                }
            }
        }

        public float AccelerationX
        {
            get => _accelerationX;

            set
            {
                _accelerationX = value;
                this.SignalPropertyChanged( nameof( this.AccelerationX ) );
                if ( _vru != null )
                {
                    _vru.AccelerationX = new AccelerationBipolar( value );
                }
            }
        }

        public float AccelerationY
        {
            get => _accelerationY;

            set
            {
                _accelerationY = value;
                this.SignalPropertyChanged( nameof( this.AccelerationY ) );
                if ( _vru != null )
                {
                    _vru.AccelerationY = new AccelerationBipolar( value );
                }
            }
        }

        public float AccelerationZ
        {
            get => _accelerationZ;

            set
            {
                _accelerationZ = value;
                this.SignalPropertyChanged( nameof( this.AccelerationZ ) );
                if ( _vru != null )
                {
                    _vru.AccelerationZ = new AccelerationBipolar( value );
                }
            }
        }

        public float MinOrientationAngle { get; protected set; }

        public float MaxOrientationAngle { get; protected set; }

        public float MinAcceleration { get; protected set; }

        public float MaxAcceleration { get; private set; }

        public float MinVelocity { get; protected set; }

        public float MaxVelocity { get; protected set; }


    }
}
