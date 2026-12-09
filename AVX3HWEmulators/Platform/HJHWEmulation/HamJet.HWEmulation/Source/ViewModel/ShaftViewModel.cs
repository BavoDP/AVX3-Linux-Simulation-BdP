using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class ShaftViewModel : BaseViewModel
    {
        private CaptureChannel _rpmSensorAChannel;
        private CaptureChannel _rpmSensorBChannel;

        private double _rpm = 0;
        private double[] _intervalModifiers = null;
        private uint _featureCount = 3;

        ////////////////////////////////////////////////////////////////////////
        // Static constants
        ////////////////////////////////////////////////////////////////////////
        public const double RPMMin = 0;
        public const double RPMMax = 8500;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ShaftViewModel( string shaftName, CaptureChannel rpmSensorAChannel, CaptureChannel rpmSensorBChannel,
                                uint featureCount = 3, double[] featureSpacing = null  ) :
            base( shaftName )
        {
            _rpmSensorAChannel = rpmSensorAChannel;
            _rpmSensorBChannel = rpmSensorBChannel;

            _featureCount = featureCount;
            _intervalModifiers = new double[_featureCount];
            for ( int i = 0; i < _featureCount; i++ )
            {
                _intervalModifiers[i] = 1.0;
            }
            if ( featureSpacing != null )
            {
                if ( featureSpacing.Length > _featureCount )
                {
                    Array.Resize( ref featureSpacing, (int)_featureCount );
                }
                featureSpacing.CopyTo( _intervalModifiers, 0 );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public double RPM
        {
            get => _rpm;
            set
            {
                _rpm = Math.Min( Math.Max( value, RPMMin ), RPMMax );
                UInt16[] counts = new ushort[_featureCount];
                // RPM less than 50 counts as stopped - which has NO counts
                if ( _rpm > 50 )
                {
                    var baseIntervalCount = ( ( CaptureChannel.Frequency * 60 ) / _rpm ) / _featureCount;
                    for ( uint i = 0; i < _featureCount; i++  )
                    {
                        counts[i] = Convert.ToUInt16( baseIntervalCount * _intervalModifiers[i] );
                    }
                }
                else
                {
                    Array.Resize( ref counts, 0 );
                }
                _rpmSensorAChannel.Counts = counts;
                _rpmSensorBChannel.Counts = counts;

                this.SignalPropertyChanged();
            }
        }

        public double Frequency { set => this.RPM = Math.Abs( value * 60 ); }

        public double MinimumInput => RPMMin;

        public double MaximumInput => RPMMax;

    }
}
