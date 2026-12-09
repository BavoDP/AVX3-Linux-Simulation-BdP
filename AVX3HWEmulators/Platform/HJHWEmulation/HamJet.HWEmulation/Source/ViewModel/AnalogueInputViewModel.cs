using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Threading;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class AnalogueInputViewModel : BaseViewModel
    {
        private uint _initialValue = 0;
        private uint? _activeValue = null;
        private uint _value = 0;

        private ADCChannel _channelA;
        private ADCChannel _channelB;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        // Note that to use the IsActive property an active value must be specified.
        // If this functionality is not required it may be safely left as null.
        public AnalogueInputViewModel( string name, uint initialValue, uint minimum, uint maximum,
                                       ADCChannel channelA, ADCChannel channelB,
                                       uint? activeValue = null, uint arrowKeyDelta = 1, uint pageKeyDelta = 10 ) :
            base( name )
        {
            _initialValue = initialValue;
            this.MinimumInput = minimum;
            this.MaximumInput = maximum;
            _channelA = channelA;
            _channelB = channelB;
            _activeValue = activeValue;
            this.Input = _initialValue;
            this.ArrowKeyDelta = arrowKeyDelta;
            this.PageKeyDelta = pageKeyDelta;
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public uint Input
        {
            get { return _value; }
            set
            {
                _value = Math.Max( Math.Min( value, this.MaximumInput ), this.MinimumInput );
                if ( _channelA != null )
                {
                    _channelA.Value = _value;
                }
                if ( _channelB != null )
                {
                    _channelB.Value = _value;
                }

                base.SignalPropertyChanged( nameof( this.Input ) );
                base.SignalPropertyChanged( nameof( this.IsActive ) );
            }
        }

        public bool IsActive
        {
            get => ( _value == _activeValue );
            set
            {
                if ( _activeValue != null )
                {
                    this.Input = value ? (uint)_activeValue : _initialValue;
                }
                base.SignalPropertyChanged( nameof( this.Input ) );
                base.SignalPropertyChanged( nameof( this.IsActive ) );
            }
        }

        public uint MinimumInput { get; private set; }
        public uint MaximumInput { get; private set; }

        public uint ArrowKeyDelta { get; private set; }
        public uint PageKeyDelta { get; private set; }
    }
}

