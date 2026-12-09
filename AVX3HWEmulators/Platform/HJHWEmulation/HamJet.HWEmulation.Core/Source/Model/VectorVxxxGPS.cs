using HamJet.Data.Utilities;
using System;
using System.ComponentModel;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading;
using System.Diagnostics;


namespace HamJet.HWEmulation.Model
{
    /// From the BIN1 Message, GNSS Technical Reference Page 366
    /// v1.08 / June 21, 2017
    public enum NavigationMode
    {
        NoFix = 0,
        Fix2DNoDiff = 1,
        Fix3DNoDiff = 2,
        Fix2DWithDiff = 3,
        Fix3DWithDiff = 4,
        RTKFloat = 5,
        RTKFixedInteger = 6
    };

     public enum GPSQualityIndicator
     {
        NoGPS = 0,
        GPSFix = 1,
        DGPSFix = 2,
        PreciseGPS = 3,
        RTKFixedInteger = 4,
        RTKFloat = 5,
        Error = 14,
        Null,
     }

    public enum HeadingMode
    {
        [Description("\0")]
        Unknown,
        [Description( "G" )]
        Gyro,
        [Description( "N" )]
        GPS
    }
    public enum GGAMessageType
    {
        [Description( "GPGGA" )]
        GPGGA,
        [Description( "GNGGA" )]
        GNGGA
    }

    public enum VTGMessageType
    {
        [Description( "GPVTG" )]
        GPVTG,
        [Description( "GNVTG" )]
        GNVTG
    }

    public enum ROTMessageType
    {
        [Description( "GPROT" )]
        GPROT,
        [Description( "HEROT" )]
        HEROT,
        [Description( "TIROT" )]
        TIROT
    }

    public enum MessageGroup
    {
        [Description( "Mixed" )]
        Mixed,
        [Description( "Generic" )]
        Generic,
        [Description( "Hemisphere" )]
        Hemisphere
    }

public class NMEABuilder
    {
        public NMEABuilder( int capacity )
        {
            _data = new byte[capacity];
            _dataCount = 0;
        }

        public void StartBin( ushort binID )
        {
            _isASCII = false;

            // Add the $BINXXNLL header
            this.Write( _MessageStartCharacter );
            this.Write( _BinSpecifier );
            this.Write( (ushort) binID );
            // Write placeholder data length
            _lengthLocation = _dataCount;
            this.Write( (ushort) 0 );

            // Checksum starts here - the checksum is the sum of the data bytes from here (i.e., skipping the $BINXXNLL header)
            _checksum = 0;
            _xorsum = 0;
        }

        public void StartASCII( string Id )
        {
            _isASCII = true;
            this.Write( _MessageStartCharacter );

            // Checksum starts here
            _checksum = 0;
            _xorsum = 0;

            this.Write( Id );
        }

        public void End( bool createChecksumError )
        {
            if ( createChecksumError )
            {
                // Break the checksum
                _checksum ^= 0xFFFF;
                _xorsum ^= 0xFF;
            }

            if ( _isASCII )
            {
                // ASCII Checksum is 8-bit and does not include _CheckSumStart character
                var checkbyte = _xorsum;
                this.Write( _CheckSumStart );
                this.Write( checkbyte.ToString( "X2" ) );
                this.Write( _CRLF );
            }
            else
            {
                // Update the length - into the space we left in StartBin()
                var dataLength = _dataCount - _lengthLocation - 2;
                _data[_lengthLocation] = (byte) dataLength;
                _data[_lengthLocation+1] = (byte)(dataLength>>8);

                // Add the Checksum - 16 bits for Binary frames
                this.Write( (ushort) _checksum );

                this.Write( _CRLF );
            }
        }

        public void AddField( double value, int decimalPlaces = 0 )
        {
            Debug.Assert( _isASCII );
            this.Write( ',' );
            this.Write( string.Format( new NumberFormatInfo() { NumberDecimalDigits = decimalPlaces }, "{0:F}", value ) );
        }

        public void AddField( float value, int decimalPlaces = 0 )
        {
            Debug.Assert( _isASCII );
            this.Write( ',' );
            this.Write( string.Format(new NumberFormatInfo() { NumberDecimalDigits = decimalPlaces }, "{0:F}", value ) );
        }

        public void AddField( string value )
        {
            Debug.Assert( _isASCII );
            this.Write( ',' );
            this.Write( value );
        }

        public void AddLatitudeFields( double lat )
        {
            StringBuilder latitude = new StringBuilder();

            bool isNegative = lat < 0;

            lat = Math.Abs( lat );
            double degrees = Math.Floor( lat );
            double minutes = Math.Floor( ( lat - degrees ) * 60.0 );
            double seconds = ( ( lat - degrees ) * 3600 ) - ( minutes * 60.0 );

            minutes += seconds / 60.0;

            latitude.Append( degrees.ToString( "00" ) );
            latitude.Append( minutes.ToString( "00.0000000", CultureInfo.InvariantCulture ) );

            AddField( latitude.ToString() );
            AddField( isNegative ? "S" : "N" );
        }

        public void AddLongitudeFields( double lon )
        {
            StringBuilder longitude = new StringBuilder();

            bool isNegative = lon < 0;

            lon = Math.Abs( lon );
            double degrees = Math.Floor( lon );
            double minutes = Math.Floor( ( lon - degrees ) * 60.0 );
            double seconds = ( ( lon - degrees ) * 3600 ) - ( minutes * 60.0 );

            minutes += seconds / 60.0;

            longitude.Append( degrees.ToString( "000" ) );
            longitude.Append( minutes.ToString( "00.0000000", CultureInfo.InvariantCulture ) );

            AddField( longitude.ToString() );
            AddField( isNegative ? "W" : "E" );
        }

        public byte[] ToArray()
        {
            Array.Resize( ref _data, _dataCount );

            return _data;
        }

        public void Skip( int count )
        {
            while (count-- > 0)
            {
                this.Write( (byte) 0 );
            }
        }

        public void Write(string data)
        {
            this.Write( Encoding.ASCII.GetBytes( data ) );
        }

        public void Write( float field)
        {
            this.Write( BitConverter.GetBytes( field ) );
        }

        public void Write( double field )
        {
            this.Write( BitConverter.GetBytes( field ) );
        }

        public void Write( ulong field )
        {
            this.Write( BitConverter.GetBytes( field ) );
        }

        public void Write( uint field )
        {
            this.Write( BitConverter.GetBytes( field ) );
        }

        public void Write( ushort field )
        {
            this.Write( BitConverter.GetBytes( field ) );
        }

        public void Write( byte[] data )
        {
            foreach( byte b in data )
            {
                this.Write( b );
            }
        }

        public void Write( char c )
        {
            _checksum += (byte)c;
            _xorsum ^= (byte) c;
            _data[_dataCount++] = (byte)c;
        }

        public void Write( byte b )
        {
            _checksum += b;
            _xorsum ^= b;
            _data[_dataCount++] = b;
        }


        private byte[] _data;
        private int _dataCount;
        private ushort _checksum;
        private byte _xorsum;
        private long _lengthLocation;
        private bool _isASCII;

        private const string _CRLF = "\r\n";
        private const string _BinSpecifier = "BIN";
        private const char _MessageStartCharacter = '$';
        private const char _CheckSumStart = '*';
    }


    ///////////////////////////////////////////////////////////////////////
    // Vector Vxxx GPS Class
    ///////////////////////////////////////////////////////////////////////
    public class VectorVxxxGPS
    {
        private const float _MinimumHDOPPercent = 0;
        private const float _MaximumHDOPPercent = 1;

        private const uint _MaxGPSSoftwareVersionLength = 32;

        private string _softwareVersion;
        private float _hdop = 0.42f;

        public VectorVxxxGPS( string softwareVersion )
        {
            _softwareVersion = softwareVersion;

            // Typical number of satellites that could be in use in NZ
            this.SatelliteCount = 9;
            // The coordinates should be on the roof by the pool
            this.Latitude = -43.541234779538868;
            this.Longitude = -172.57610629883234;

            this.SoftwareVersionIsSupported = true;

            this.Missing = false;

            this.VelocityNorth = 0.00f;
            this.VelocityEast = 0.00f;

            this.Time = 182332.44;
            this.Heading = 143.55f;
            this.Pitch = -2.05f;
            this.Roll = 2.3f;
            this.HeadingMode = HeadingMode.GPS;
            this.NavigationMode = NavigationMode.Fix3DWithDiff;
            this.AgeOfDiff = 0;
            this.ExtendedAgeOfDiff = 0;
            this.RateOfTurn = 0.00f;
            this.GGAMessageType = GGAMessageType.GPGGA;
            this.VTGMessageType = VTGMessageType.GPVTG;
            this.ROTMessageType = ROTMessageType.GPROT;
            this.MessageGroup = MessageGroup.Hemisphere;
        }


        ///////////////////////////////////////////////////////////////////////
        // Public Functions
        ///////////////////////////////////////////////////////////////////////

        public byte[] HandleMessageRecieved( byte[] message )
        {
            // If we get the JI message, this is a request for our SW version. Respond in kind.
            byte[] jimessage = Encoding.ASCII.GetBytes( "$JI\r\n" );
            if ( message.SequenceEqual( jimessage ) )
            {
                string response = $"$>JI,19020283,20,1,30012015,01/01/1900,01/01/3000,{_softwareVersion},46\r\n";

                return Encoding.ASCII.GetBytes( response );
            }
            return null;
        }

        public byte[] BuildSentences()
        {
            var builder = new NMEABuilder( 1024 );

            if ( this.BIN1MessageEnabled )
            {
                this.AddBin1( builder );
            }
            if ( this.BIN2MessageEnabled )
            {
                this.AddBin2( builder );
            }
            if ( this.HPRMessageEnabled )
            {
                this.AddHPR( builder );
            }
            if ( this.ROTMessageEnabled )
            {
                this.AddRateOfTurn( builder );
            }
            if ( HDTMessageEnabled )
            {
                this.AddHDT( builder );
            }
            if ( GGAMessageEnabled )
            {
                this.AddGGA( builder );
            }
            if ( VTGMessageEnabled )
            {
                this.AddVTG( builder );
            }
            this.AddTimeAndDate( builder );

            return builder.ToArray();
        }


        ///////////////////////////////////////////////////////////////////////
        // Properties
        ///////////////////////////////////////////////////////////////////////
        public uint SatelliteCount { get; set; }

        public double Latitude { get; set; }

        public double Longitude { get; set; }

        public string SoftwareVersion => _softwareVersion;

        public bool SetLengthCheckedSoftwareVersion( string softwareVersion )
        {
            bool success = false;

            if ( softwareVersion.Length <= _MaxGPSSoftwareVersionLength )
            {
                _softwareVersion = softwareVersion;
                success = true;
            }

            return success;
        }

        public bool SoftwareVersionIsSupported { get; set; }

        public bool Missing { get; set; }

        // Metres per second
        public float VelocityNorth { get; set; }

        public float VelocityEast { get; set; }

        public float TrackMadeGood { get; set; }

        public float Speed { get; set; }

        // Percent of horizontal dilution of precision
        public float HDOP => _hdop;

        public bool SetRangeCheckedHDOP( float value, Func<float, float, float, bool> rangeCheck )
        {
            bool setOK = rangeCheck( value, _MinimumHDOPPercent, _MaximumHDOPPercent );

            if ( setOK )
            {
                _hdop = value;
            }

            return setOK;
        }

        // PSAT,HPR values
        public double Time { get; set; }

        // Degrees
        public float Heading { get; set; }

        public float Pitch { get; set; }

        public float Roll { get; set; }

        public HeadingMode HeadingMode { get; set; }

        public NavigationMode NavigationMode { get; set; }

        public ushort AgeOfDiff { get; set; }

        public ushort ExtendedAgeOfDiff { get; set; }

        // GPROT value
        // Degrees/Minute
        public float RateOfTurn { get; set; }

        public double TimeOffset { get; set; }

        // Toggle sending of messages
        public bool HPRMessageEnabled { get; set; } = true;

        public bool ROTMessageEnabled { get; set; } = true;

        public bool BIN1MessageEnabled { get; set; } = true;

        public bool BIN2MessageEnabled { get; set; } = true;

        public bool HDTMessageEnabled { get; set; } = false;

        public bool GGAMessageEnabled { get; set; } = false;

        public bool VTGMessageEnabled { get; set; } = false;

        public bool ChecksumErrorEnabled { get; set; } = false;

        public MessageGroup MessageGroup
        {
            get => DetermineMessageGroup();
            set
            {
                switch ( value )
                {
                    case MessageGroup.Generic:
                        HDTMessageEnabled = true;
                        GGAMessageEnabled = true;
                        VTGMessageEnabled = true;
                        HPRMessageEnabled = false;
                        ROTMessageEnabled = true;
                        BIN1MessageEnabled = false;
                        BIN2MessageEnabled = false;
                        break;
                    case MessageGroup.Hemisphere:
                        HDTMessageEnabled = false;
                        GGAMessageEnabled = false;
                        VTGMessageEnabled = false;
                        HPRMessageEnabled = true;
                        ROTMessageEnabled = true;
                        BIN1MessageEnabled = true;
                        BIN2MessageEnabled = true;
                        break;
                    case MessageGroup.Mixed:
                    default:
                        break;
                }
            }
        }
        public GGAMessageType GGAMessageType { get; set; }

        public VTGMessageType VTGMessageType { get; set; }

        public ROTMessageType ROTMessageType { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Private functions
        ///////////////////////////////////////////////////////////////////////

        private MessageGroup DetermineMessageGroup()
        {
            MessageGroup group = MessageGroup.Mixed;
            if ( HPRMessageEnabled && ROTMessageEnabled && BIN1MessageEnabled && BIN2MessageEnabled &&
                 !HDTMessageEnabled && !GGAMessageEnabled && !VTGMessageEnabled )
            {
                group = MessageGroup.Hemisphere;
            }
            else if ( HDTMessageEnabled && ROTMessageEnabled && GGAMessageEnabled && VTGMessageEnabled &&
                      !HPRMessageEnabled && !BIN1MessageEnabled && !BIN2MessageEnabled )
            {
                group = MessageGroup.Generic;
            }
            else
            {
                group = MessageGroup.Mixed;
            }
            return group;
        }

        // Build the Time And Date message, ready to be written to USART
        private void AddTimeAndDate( NMEABuilder builder )
        {
            var offset = new TimeSpan( 0, 0, (int)this.TimeOffset );
            var now = DateTime.UtcNow + offset;
            string utc = now.Hour.ToString( "D2" ) + now.Minute.ToString( "D2" ) + now.Second.ToString( "D2" ) +
                        '.' + ( now.Millisecond / 10 ).ToString( "D2" );

            builder.StartASCII( _TimeAndDateMessageStart );

            builder.AddField( utc );
            builder.AddField( $"{now.Day:D2}" );
            builder.AddField( $"{now.Month:D2}" );
            builder.AddField( $"{now.Year:D4}" );
            builder.AddField( "12" );
            builder.AddField( "00" );

            builder.End( this.ChecksumErrorEnabled );
        }


        // Build the rate of turn message, ready to be written to USART
        private void AddRateOfTurn( NMEABuilder builder )
        {
            string talkerId = _TalkerIdGP;
            switch (ROTMessageType)
            {
                case ROTMessageType.HEROT:
                    talkerId = _TalkerIdHE;
                    break;
                case ROTMessageType.TIROT:
                    talkerId = _TalkerIdTI;
                    break;
                case ROTMessageType.GPROT:
                default:
                    talkerId = _TalkerIdGP;
                    break;
            }
            builder.StartASCII( talkerId + _RateOfTurnMessageStart );

            builder.AddField( this.RateOfTurn, 1 );
            builder.AddField( _NMEA0183ValidData );

            builder.End( this.ChecksumErrorEnabled );
        }


        // Build the heading, pitch, roll message, ready to be written to USART
        private void AddHPR( NMEABuilder builder )
        {
            builder.StartASCII( _hprMessageStart );

            builder.AddField( this.Time, 2 );
            builder.AddField( this.Heading, 1 );
            builder.AddField( this.Pitch, 1 );
            builder.AddField( this.Roll, 1 );
            builder.AddField( ToString( this.HeadingMode ) );

            builder.End( this.ChecksumErrorEnabled );
        }

        private static string ToString( HeadingMode headingMode )
        {
            switch ( headingMode )
            {
                case HeadingMode.Gyro:
                    return "G";
                case HeadingMode.GPS:
                    return "N";
                case HeadingMode.Unknown:
                default:
                    return "";
            }
        }

        private void AddBin1( NMEABuilder builder )
        {
            // Unapologetically reverse engineered from the C++ HemisphereGNSSProtocol library.
            // See that code for a better documented implementation, including the definition
            // of the fields that are skipped here. This is not intended to be a reference implementation,
            // just one that works. You'll know pretty quickly if it doesn't.
            //                 '$'    'B'   'I'   'N'   #1     0   #52     0

            // Duh...
            builder.StartBin( 1 );

            builder.Write( (byte) this.AgeOfDiff );
            builder.Write( (byte) this.SatelliteCount );
            builder.Write( (ushort) 0 );
            builder.Write( (ulong) 0 );
            builder.Write( (double) this.Latitude );
            builder.Write( (double) this.Longitude );
            builder.Write( (uint) 0 );
            builder.Write( (float) this.VelocityNorth );
            builder.Write( (float) this.VelocityEast );
            builder.Write( (uint) 0 );
            builder.Write( (uint) 0 );
            builder.Write( (ushort) this.NavigationMode );
            builder.Write( (ushort) this.ExtendedAgeOfDiff );

            builder.End( this.ChecksumErrorEnabled );
        }

        private void AddBin2( NMEABuilder builder )
        {
            // Unapologetically reverse engineered from the C++ HemisphereGNSSProtocol library.
            // See that code for a better documented implementation, including the definition
            // of the fields that are skipped here. This is not intended to be a reference implementation,
            // just one that works. You'll know pretty quickly if it doesn't.

            // Duh...
            builder.StartBin( 2 );

            builder.Skip( 4 );
            builder.Skip( 4 );
            builder.Skip( 2 );
            builder.Write( (ushort)( this.HDOP * 10 ) );
            builder.Skip( 2 );
            builder.Skip( 2 );

            builder.End( this.ChecksumErrorEnabled );
        }

        // Build the heading from true north message, ready to be written to USART
        // FieldFormat: ['*Heading Degrees', 'T']
        private void AddHDT( NMEABuilder builder )
        {
            builder.StartASCII( _TalkerIdGP + _HDTMessageStart );

            builder.AddField( this.Heading, 1 );
            builder.AddField( "T" );

            builder.End( this.ChecksumErrorEnabled );
        }

        // Build the Time, position, and fix related data message, ready to be written to USART
        // FieldFormat: ['*UTC Time', '*Latitude', '*Latitude NS', '*Longitude', '*Longitude EW',
        //               '*GPS Quality', '*Num Of Sats', '*HDOP', '*Orthometric Height', 'M',
        //               '*Geoid Seperation', 'M', '*Age Of Diff GPS', '*Reference station ID']

        private void AddGGA( NMEABuilder builder )
        {
            var offset = new TimeSpan( 0, 0, (int)this.TimeOffset );
            var now = DateTime.UtcNow + offset;
            string utc = now.Hour.ToString( "D2" ) + now.Minute.ToString( "D2" ) + now.Second.ToString( "D2" ) +
                        '.' + ( now.Millisecond / 10 ).ToString( "D2" );

            string talkerId = "";
            string ageOfDiff = "";
            switch ( GGAMessageType )
            {
                case GGAMessageType.GPGGA:
                    talkerId = _TalkerIdGP;
                    ageOfDiff = this.AgeOfDiff.ToString();
                    break;
                case GGAMessageType.GNGGA:
                    talkerId = _TalkerIdGN;
                    break;
                default:
                    break;
            }

            builder.StartASCII( talkerId + _GGAMessageStart );
            builder.AddField( utc );
            builder.AddLatitudeFields( this.Latitude );
            builder.AddLongitudeFields( this.Longitude );
            builder.AddField( (double)NavigationModeToGPSQuality( this.NavigationMode ) );
            builder.AddField( this.SatelliteCount );
            builder.AddField( this.HDOP, 2 );
            builder.AddField( "" );
            builder.AddField( "M" );
            builder.AddField( "" );
            builder.AddField( "M" );
            builder.AddField( "" );
            builder.AddField( "" );
            builder.End( this.ChecksumErrorEnabled );
        }

        // Build Track made good and speed over ground message, ready to be written to USART
        // FieldFormat: ['*TrackMadeGoodTrue', 'T', '*TrackMadeGoodMagnetic', 'M', '*SpeedKnots', 'N', '*SpeedOverGroundKmPerHour', 'K', 'A']
        private void AddVTG( NMEABuilder builder )
        {
            string talkerId = "";
            switch ( VTGMessageType )
            {
                case VTGMessageType.GPVTG:
                    talkerId = _TalkerIdGP;
                    break;
                case VTGMessageType.GNVTG:
                    talkerId = _TalkerIdGN;
                    break;
                default:
                    break;
            }
            builder.StartASCII( talkerId + _VTGMessageStart );
            builder.AddField( this.TrackMadeGood, 2 );
            builder.AddField( "T" );
            builder.AddField( "" );
            builder.AddField( "M" );
            builder.AddField( this.Speed, 2 );
            builder.AddField( "N" );
            builder.AddField( "" );
            builder.AddField( "K" );
            builder.AddField( "A" );
            builder.End( this.ChecksumErrorEnabled );
        }

        private GPSQualityIndicator NavigationModeToGPSQuality( NavigationMode mode )
        {
            GPSQualityIndicator indicator = GPSQualityIndicator.Error;

            switch ( mode )
            {
                case NavigationMode.Fix2DNoDiff:
                case NavigationMode.Fix3DNoDiff:
                    indicator = GPSQualityIndicator.GPSFix;
                    break;
                case NavigationMode.Fix2DWithDiff:
                case NavigationMode.Fix3DWithDiff:
                    indicator = GPSQualityIndicator.DGPSFix;
                    break;
                case NavigationMode.RTKFloat:
                    indicator = GPSQualityIndicator.RTKFloat;
                    break;
                case NavigationMode.RTKFixedInteger:
                    indicator = GPSQualityIndicator.RTKFixedInteger;
                    break;

                case NavigationMode.NoFix:
                    indicator = GPSQualityIndicator.NoGPS;
                    break;
                default:
                    indicator = GPSQualityIndicator.Error;
                    break;
            }

            return indicator;
        }
///////////////////////////////////////////////////////////////////////
// Event Handlers
///////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////
// Private members
///////////////////////////////////////////////////////////////////////

        private const string _TalkerIdGP = "GP";
        private const string _TalkerIdGN = "GN";
        private const string _TalkerIdHE = "HE";
        private const string _TalkerIdTI = "GP";
        private const char _ProprietaryMessageStart = 'P';
        private const string _MnemonicCode = "SAT";
        private const string _HPRMessageCode = "HPR";
        private const string _RateOfTurnMessageStart = "ROT";
        private const string _TimeAndDateMessageStart = "GPZDA";
        private const string _GGAMessageStart = "GGA";
        private const string _HDTMessageStart = "HDT";
        private const string _VTGMessageStart = "VTG";
        private const char _NMEA0183ValidData = 'A';
        private const char _NMEA0183InvalidData = 'V';

        private string _hprMessageStart = _ProprietaryMessageStart + _MnemonicCode + "," + _HPRMessageCode;
    }
}
