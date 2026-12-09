using System;
using System.ComponentModel;
using System.Linq.Expressions;

namespace HamJet.HWEmulation.ViewModel
{
    public enum WireIdentifier : ushort
    {
        // Engine
        VoltageThrottle,
        CurrentThrottle,
        EngineRunning,
        EngineRPM,
        // Gearbox
        GearboxDriveSolenoid,
        GearboxNeutralSolenoid,
        GearboxBackflushSolenoid,
        GearboxDriveFeedback,
        GearboxNeutralFeedback,
        GearboxBackflushFeedback,
        ShiftInhibit1,
        // Jet
        SteeringPortSolenoid,
        SteeringStbdSolenoid,
        SteeringFeedbackA,
        SteeringFeedbackB,
        ReverseDownSolenoid,
        ReverseUpSolenoid,
        ReverseFeedbackA,
        ReverseFeedbackB,
        JetShaftRPM,
        // Aux Relays
        AuxRelay1,
        AuxRelay2,
        // Gearbox (continued)
        ShiftInhibit2,
        // Throttle switches
        ThrottleInc,
        ThrottleDec
    }

    // A simple class to split the 16-bit WireIdentifier into 8-bit module and 8-bit channel number, for use with the RIO Emulator.
    public readonly struct RIOWireIdentifier : IEquatable<RIOWireIdentifier>
    {
        public byte Module { get; }
        public byte Channel { get; }

        public RIOWireIdentifier( byte module, byte channel )
        {
            Module = module;
            Channel = channel;
        }

        public ushort Value => (ushort)( ( Module << 8 ) | Channel );

        public bool Equals( RIOWireIdentifier other ) => Module == other.Module && Channel == other.Channel;
        public override bool Equals( object obj ) => obj is RIOWireIdentifier other && Equals( other );
        public override int GetHashCode() => HashCode.Combine( Module, Channel );
    }

    public class LoomWire
    {
        public LoomWire( WireIdentifier identifier )
        {
            this.Identifier = identifier;
        }

        public WireIdentifier Identifier;

        public bool Matches( ushort identifier ) => ( identifier == (ushort)this.Identifier );
    }

    public interface ISourceWire
    {
        event PropertyChangedEventHandler PropertyChanged;

        void SignalUpdate();
    }

    // Source Wires provide a value from the Application in which they are hosted to another application, via a LoomViewModel.
    // They are all constructed by providing a channel ID, a "source" class that implements INotifyPropertyChanged,
    // and an expression that returns a Property of that class, of the correct type.
    // example usage with:
    // public class BooleanHaver : INotifyPropertyChanged
    // {
    //     private bool _value;
    //     public event PropertyChangedEventHandler PropertyChanged;
    //     public BooleanHaver() {}
    //
    //     bool Value
    //     {
    //         get => _value;
    //         set
    //         {
    //             _value = value;
    //             PropertyChanged?.Invoke( this, new PropertyChangedEventArgs( nameof( this.Value ) ) );
    //         }
    //     }
    // }
    // ...
    // var booleanHaver = new BooleanHaver();
    // var wire = SourceWire<bool>( LoomChannel.N, booleanHaver, booleanHaver.Value );
    // wire.PropertyChanged will be fired whenever booleanHaver.Value is set.
    // wire.Value will also return the value of booleanHaver.Value.
    //
    // All LoomWires express their values in natural units. It is the responsibility of the Source provider to convert their emulated
    // HW outputs into the natural units, and the Sink provider to convert from natural units to their representation in their emulated HW.
    //
    public class SourceWire<T> : LoomWire, ISourceWire
    {
        private string _propertyName;
        protected Func<T> _value;
        public event PropertyChangedEventHandler PropertyChanged;

        public SourceWire( WireIdentifier identifier, INotifyPropertyChanged source, Expression<Func<T>> property ) :
            base( identifier )
        {
            source.PropertyChanged += this.SourcePropertyChanged;
            _propertyName = ( (MemberExpression)property.Body ).Member.Name;
            _value = property.Compile();
        }

        private void SourcePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == _propertyName )
            {
                this.SignalUpdate();
            }
        }

        public void SignalUpdate()
        {
            this.PropertyChanged?.Invoke( this, new PropertyChangedEventArgs( "Value" ) );
        }
    }

    // bool Value: true: Active; false: Inactive
    public class LevelSourceWire : SourceWire<bool>
    {
        public LevelSourceWire( WireIdentifier identifier, INotifyPropertyChanged source, Expression<Func<bool>> property ) :
            base( identifier, source, property )
        {
        }

        public bool Value => ( _value != null ) ? _value.Invoke() : false;
    }

    // double Value: Voltage in V
    public class VoltageSourceWire : SourceWire<double>
    {
        public VoltageSourceWire( WireIdentifier identifier, INotifyPropertyChanged source, Expression<Func<double>> property ) :
            base( identifier, source, property )
        {
        }

        public double Value => ( _value != null ) ? _value.Invoke() : 0.0;
    }

    // double Value: Current in A
    public class CurrentSourceWire : SourceWire<double>
    {
        public CurrentSourceWire( WireIdentifier identifier, INotifyPropertyChanged source, Expression<Func<double>> property ) :
            base( identifier, source, property )
        {
        }

        public double Value => ( _value != null ) ? _value.Invoke() : 0.0;
    }

    // double Value: Frequency in Hz
    public class PulseSourceWire : SourceWire<double>
    {
        public PulseSourceWire( WireIdentifier identifier, INotifyPropertyChanged source, Expression<Func<double>> property ) :
            base( identifier, source, property )
        {
        }

        public double Value => ( _value != null ) ? _value.Invoke() : 0.0;
    }

    // Sink Wires provide a value from a matching SourceWire in another Application.
    // They are constructed with a channel ID and an update action to be called any time
    // Update is called (by the LoomViewModel).
    // example usage (with the same example class in the Source Wire example):
    // var boolHaver = new BoolHaver();
    // var wire = SinkWire<bool>( LoomChannel.N, (value) => boolHaver.Value = value );
    // Now whenever the boolHaver connected to the Source Wire in the other Application changes,
    // the value in the sink application will change to match it, via the SinkWire.
    //
    // All LoomWires express their values in natural units. It is the responsibility of the Source provider to convert their emulated
    // HW outputs into the natural units, and the Sink provider to convert from natural units to their representation in their emulated HW.
    //
    public class SinkWire<T> : LoomWire
    {
        private Action<T> _update;

        public SinkWire( WireIdentifier identifier, Action<T> update ) :
            base( identifier )
        {
            _update = update;
        }

        public void Update( T value )
        {
            _update?.Invoke( value );
        }
    }

    // bool Value: true: Active; false: Inactive
    public class LevelSinkWire : SinkWire<bool>
    {
        public LevelSinkWire( WireIdentifier identifier, Action<bool> updateIsHigh ) :
           base( identifier, updateIsHigh )
        {
        }
    }

    // double Value: Voltage in V
    public class VoltageSinkWire : SinkWire<double>
    {
        public VoltageSinkWire( WireIdentifier identifier, Action<double> updateVoltage ) :
            base( identifier, updateVoltage )
        {
        }
    }

    // double Value: Current in A
    public class CurrentSinkWire : SinkWire<double>
    {
        public CurrentSinkWire( WireIdentifier identifier, Action<double> updateCurrent ) :
            base( identifier, updateCurrent )
        {
        }
    }

    // double Value: Frequency in Hz
    public class PulseSinkWire : SinkWire<double>
    {
        public PulseSinkWire( WireIdentifier identifier, Action<double> updateFrequency ) :
            base( identifier, updateFrequency )
        {
        }
    }
}
