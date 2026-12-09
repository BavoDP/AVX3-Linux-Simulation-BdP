using System;
using System.ComponentModel;
using System.Collections.Generic;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.Data.Utilities;

namespace AVX3.HWEmulators.ViewModel
{
    public class CHIMUVRUViewModel : VRUViewModel
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public CHIMUVRUViewModel( String name, VRU vru, USART usart ) : base( name, vru )
        {
            _usart = usart;

            _messageBuffer = new byte[_MessageBufferSize];
            _writeIndex = 0;
            _headerState = HeaderState.Waiting;

            _messageLength = 0;
            _messageErrorCount = 0;

            this.ReceivedMessageAsText = "No message";
            this.LastResponseAsText = "No response sent";

            // The CHIMU reports the orientation angle from 0 to 2 * Pi
            this.MinOrientationAngle = 0f;
            this.MaxOrientationAngle = 6.28318f;

            this.COMLink = new USARTCOMLinkViewModel( _usart );
            // Override name for "no port"
            this.COMLink.PortNone = "Emulated";
            // Make sure Transmission mode changes when ConnectedPort changes
            this.COMLink.PropertyChanged += UpdateTransmissionMode;
            // Doesn't need to be started yet
            this.COMLink.UpdateTimer.Stop();
            if ( _usart != null )
            {
                _usart.DataReceivedEvent -= this.COMLink.OnUSARTDataReceived;
                _usart.DataReceivedEvent += OnDataReceived;
            }
            else
            {
                // Better not carry on with that
                throw new ArgumentNullException( "USART cannot be null" );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Properties
        ///////////////////////////////////////////////////////////////////////

        public USARTCOMLinkViewModel COMLink { get; private set; }

        // Debugging text fer lookin' at
        public string LastResponseAsText { get; set; }

        public string ReceivedMessageAsText { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Private functions
        ///////////////////////////////////////////////////////////////////////

        // Change whether emulator is emulating VRU or passing through from COM port
        private void UpdateTransmissionMode( object sender, PropertyChangedEventArgs e )
        {
            // If connected port was changed, update behaviour
            if ( e.PropertyName == "ConnectedPort" )
            {
                if ( this.COMLink.COMPort == null )
                {
                    _usart.DataReceivedEvent += OnDataReceived;
                }
                else
                {
                    _usart.DataReceivedEvent -= OnDataReceived;
                }
            }
        }

        // Decides on the handler to used based on packageID of given message
        private byte[] HandleRequest( byte[] requestMessage )
        {
            // decipher request messageID
            RXCommand messageID = (RXCommand)requestMessage[ _PingRequestDataField ];

            return PackResponse( messageID );
        }


        // Pack the requested data into a properly formatted CHIMU response
        private byte[] PackResponse( RXCommand requestedResponse )
        {
            List<byte> messageData = new List<byte>();
            int messageDataSize = 0;

            // Add the correct data to the response, **in the correct order**
            switch ( requestedResponse )
            {
                case RXCommand.Attitude:
                    messageDataSize = _AttitudeMessageSizeBytes;
                    messageData.AddRange( BitConverter.GetBytes( OrientationRoll ) );
                    messageData.AddRange( BitConverter.GetBytes( OrientationPitch ) );
                    messageData.AddRange( BitConverter.GetBytes( OrientationYaw ) );
                    messageData.AddRange( BitConverter.GetBytes( VelocityRoll ) );
                    messageData.AddRange( BitConverter.GetBytes( VelocityPitch ) );
                    messageData.AddRange( BitConverter.GetBytes( VelocityYaw ) );
                    break;

                case RXCommand.IMUFP:
                    messageDataSize = _IMUFPMessageSizeBytes;
                    messageData.AddRange( _FourBytePadding );
                    messageData.AddRange( BitConverter.GetBytes(AccelerationX) );
                    messageData.AddRange( BitConverter.GetBytes(AccelerationY) );
                    messageData.AddRange( BitConverter.GetBytes(AccelerationZ) );
                    break;

                default:
                    // This method shouldn't be able to be called with and invalid request
                    return null;
            }

            // Zero out the remaining values because we don't use them (yet)
            // PENDING: Maybe the last 3 bytes for Attitude (Calibration status, BIT status, configuration info) will
            //          actually need something valid-ish, in case of causing errors on the ACU
            for ( int i = messageData.Count; i < messageDataSize; i++ )
            {
                messageData.Add( 0x00 );
            }

            // Message data is completed, now build the packet
            List<byte> fullResponse = new List<byte>();
            // Fill full message structure with packing values
            fullResponse.Add( _HeaderByte );
            fullResponse.Add( _HeaderByte );
            fullResponse.Add( (byte)messageDataSize );
            fullResponse.Add( _DeviceID );
            fullResponse.Add( (byte)requestedResponse );

            // Load the message into the final response
            fullResponse.AddRange( messageData );

            // Calculate checksum and fill checksum slot
            byte[] responseSansChecksum = fullResponse.ToArray();
            CRC32 crc = new CRC32();
            crc.ComputeHash( responseSansChecksum, (uint)responseSansChecksum.Length );
            fullResponse.Add( (byte) ( crc.Hash() & 0xFF ) );

            // Ready to Send
            return fullResponse.ToArray();
        }


        // The Request Message may come in as an arbitrary number of separate DataReceived events.
        // The message buffer will be populated with a single message at a time.
        // The message will always start from 0 and be written to at the write index.
        // Once the write index hits the end of the message, one of the message handlers will be called.
        private void HandleDataReceived()
        {
            int maximumReadCount = _usart.RXBuffer.Count;
            int totalRead = 0;
            int nbytesToRead = 0;
            byte readByte;

            do
            {
                nbytesToRead = _usart.RXBuffer.Count;
                if ( nbytesToRead == 0 )
                {
                    // No more data, the loop will stop
                }
                else
                {
                    // Read a byte in from the buffer
                    readByte = _usart.RXBuffer[0];
                    _usart.RXBuffer.RemoveAt( 0 );
                    totalRead += 1;

                    if ( _writeIndex == 0 )
                    {
                        if ( _headerState == HeaderState.Waiting )
                        {
                            if ( readByte == _HeaderByte )
                            {
                                _headerState = HeaderState.GotFirstByte;
                            }
                            else
                            {
                                // Keep looking
                            }
                        }
                        else if ( _headerState == HeaderState.GotFirstByte )
                        {
                            if ( readByte == _HeaderByte )
                            {
                                _headerState = HeaderState.Complete;
                            }
                            else
                            {
                                _headerState = HeaderState.Waiting;
                            }
                        }
                        else if ( _headerState == HeaderState.Complete )
                        {
                            // Got the whole header, start populating the message buffer
                            _messageBuffer[(int)( HeaderField.HeaderByte0 )] = _HeaderByte;
                            _messageBuffer[(int)( HeaderField.HeaderByte1 )] = _HeaderByte;
                            _messageBuffer[(int)( HeaderField.Length )] = readByte;
                            _writeIndex = 3;
                            // The total message length is the length of the Header plus the length given plus the length of the checksum
                            _messageLength = _DataStartIndex + readByte + 1;

                            if ( _messageLength > _MessageBufferSize )
                            {
                                // Give up on this message
                                _messageLength = 0;
                                _writeIndex = 0;
                                _headerState = HeaderState.Waiting;
                            }
                        }
                        else
                        {
                            // Invalid Header State
                            _headerState = HeaderState.Waiting;
                        }
                    }
                    else
                    {
                        // We've got the entire header and are in the process of populating the message buffer
                        _messageBuffer[_writeIndex] = readByte;

                        if ( _writeIndex == ( _messageLength - 1 ) )
                        {
                            // The checksum is the last byte of the message
                            byte theirChecksum = _messageBuffer[_writeIndex];
                            CRC32 crc = new CRC32();
                            crc.ComputeHash( _messageBuffer, (uint)_writeIndex );
                            byte check = (byte)( crc.Hash() & 0xFF );

                            if ( theirChecksum != check )
                            {
                                // Checksum error
                                _messageErrorCount++;
                            }
                            else
                            {
                                byte messageDeviceID = _messageBuffer[(byte)( HeaderField.DeviceID )];
                                if ( ( _DeviceID != _BroadcastDeviceID ) && ( _DeviceID != messageDeviceID ) )
                                {
                                    // We're not in broadcast mode and the message's device ID doesn't match ours.
                                    // Ignore this message and continue
                                }
                                else
                                {
                                    // Ready to go - trigger handling of message
                                    HandleMessage();
                                }
                            }

                            // Start waiting for the next message
                            _writeIndex = 0;
                            _headerState = HeaderState.Waiting;
                        }
                        else if ( _writeIndex >= _messageLength )
                        {
                            // A coding error has allowed the write index to overrun the actual message length
                            _writeIndex = 0;
                            _headerState = HeaderState.Waiting;
                        }
                        else
                        {
                            // Continue
                            _writeIndex++;
                        }
                    }
                }
            } while ( ( _usart.RXBuffer.Count != 0 ) && ( totalRead < maximumReadCount ) );
        }


        // Work out what message needs to be sent, then send it
        private void HandleMessage()
        {
            // Check received Input Message and handle it
            switch ( _messageBuffer[(int)HeaderField.MessageID] )
            {
                case (byte)TXCommand.Ping:
                    // Ping command with a MessageID in the data field is currently used to request data
                    // Figure out if/what we're supposed to send back
                    byte[] response = HandleRequest( _messageBuffer );

                    // If we got a valid response back, send it
                    if ( response != null )
                    {
                        _usart.AddBytesToTXBuffer( response );
                        HandleMessageTextOutput( response, _messageBuffer );
                    }
                    else
                    {
                        // Couldn't build a response to that request, carry on
                    }
                    break;

                default:
                    // Do nothing - no supported input Message
                    break;
            }
        }


        // Debugging message output to VRU tab
        private void HandleMessageTextOutput( byte[] response, byte[] fullMessage )
        {
            // Overwrite the output text and set so event knows to change text
            this.LastResponseAsText = BitConverter.ToString( response ).Replace( '-',' ' );
            // HeaderField count plus the data byte and the checksum byte
            byte[] pingReq = new byte[(int)HeaderField.FieldCount + 2];
            Array.Copy( fullMessage, pingReq, (int)HeaderField.FieldCount + 2 );
            this.ReceivedMessageAsText = BitConverter.ToString( pingReq ).Replace( '-', ' ' );

            // Signal text property changes
            SignalPropertyChanged( nameof( this.LastResponseAsText ) );
            SignalPropertyChanged( nameof( this.ReceivedMessageAsText ) );
            SignalPropertyChanged( nameof( this.OrientationRoll ) );
            SignalPropertyChanged( nameof( this.OrientationYaw ) );
            SignalPropertyChanged( nameof( this.OrientationPitch ) );
            SignalPropertyChanged( nameof( this.VelocityRoll ) );
            SignalPropertyChanged( nameof( this.VelocityYaw ) );
            SignalPropertyChanged( nameof( this.VelocityPitch ) );
            SignalPropertyChanged( nameof( this.AccelerationX ) );
            SignalPropertyChanged( nameof( this.AccelerationY ) );
            SignalPropertyChanged( nameof( this.AccelerationZ ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnDataReceived( object sender, EventArgs arguments )
        {
            HandleDataReceived();
            HandleMessage();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private members
        ///////////////////////////////////////////////////////////////////////

        private USART _usart;

        // A message and its checksum are combined
        private byte[] _messageBuffer;

        // Each field in the Header is one byte, so the first data byte index is just the count of fields of the Header
        private const int _DataStartIndex = (int)( HeaderField.FieldCount );

        // Message structure constants
        // See UM1000_CHIMU_User_Manual_REV_G.pdf, page 17, 4.1.1 Number Formats
        private const int _HeaderSizeBytes = 2;
        private const int _MessageFieldSizeBytes = 1;
        private const int _DeviceIDSizeBytes = 1;
        private const int _MessageIDSizeBytes = 1;
        private const int _CheckSumSizeBytes = 1;

        private static readonly byte[] _FourBytePadding = { 0x01, 0x02, 0x03, 0x04 };

        // The header for CHIMU messages is two of these bytes - see UM1000_CHIMU_User_Manual_REV_G.pdf, page 17, 4.1.1 Message format
        private const byte _HeaderByte = 0xAE;

        // The device ID to use if we want to broadcast a message
        private const byte _BroadcastDeviceID = 0xAA;

        // See UM1000_CHIMU_User_Manual_REV_G.pdf, page 50, 6.2.4 Attitude (ID 3)
        private const int _AttitudeMessageSizeBytes = 59;

        // See UM1000_CHIMU_User_Manual_REV_G.pdf, page 49, 6.2.3 IMU FP (ID 2)
        private const int _IMUFPMessageSizeBytes = 48;

        // See UM1000_CHIMU_User_Manual_REV_G.pdf, page 20, 5.2.1 PING (ID 0x00)
        private const byte _PingRequestDataField = 0x05;

        private const byte _DeviceID = _BroadcastDeviceID;

        // The receive message buffer size.  Must hold the largest message we want to support.
        // Any message that reports itself larger than this will be skipped.
        // This is currently set to len(Header) + len(MsgBiasAndScaleFactor) + len(checkByte), which is the largest message in the current protocol
        private const int _MessageBufferSize = _DataStartIndex + 66 + 1;

        private int _writeIndex;
        private int _messageLength;
        private int _messageErrorCount;
        private HeaderState _headerState;

        // The message header fields - this enum borrowed directly from the CHIMUVRU driver
        private enum HeaderField : byte
        {
            HeaderByte0 = 0,
            HeaderByte1,
            Length,
            DeviceID,
            MessageID,

            FieldCount
        };

        // The communication states
        private enum HeaderState : int
        {
            Waiting = 0,
            GotFirstByte,
            Complete
        };

        // The command bytes.  Taken from the 'Command Set Summary' table
        // These are the "Input Messages" we can send to the CHIMU - this enum borrowed directly from the CHIMUVRU driver
        private enum TXCommand : byte
        {
            Ping = 0x00,
            BiasAndScaleFactor = 0x01,
            DACMode = 0x02,
            AccelerometerCalibration = 0x03,
            MagnetometerCalibration = 0x04,
            ConfigurationClear = 0x06,
            ConfigurationSet = 0x07,
            GyroBiasSave = 0x08,
            GyroSFCheck = 0x0A,
            CentripetalVelocity = 0x0B,
            DeviceIDChange = 0x0D,
            MagneticReferenceVector = 0x0E,
            Reset = 0x0F,
            UARTRateAndMaskSettings = 0x10,
            UserPinOptionSelect = 0x12,
            GPSSubstituteHeading = 0x13,
            AdvancedMagnetometerCalibration = 0x14,
            UserDefinedOrientation = 0x17
        };

        // These are the "Output Messages" we get from the CHIMU - this enum borrowed directly from the CHIMUVRU driver
        private enum RXCommand : byte
        {
            Ping = 0x00,
            IMURaw = 0x01,
            IMUFP = 0x02,
            Attitude = 0x03,
            BiasAndScaleFactor = 0x04,
            ModeBIT = 0x05,
            MagnetometerCal = 0x06,
            GyroBias = 0x07,
            TemperatureCalData = 0x08,
            DACOffsets = 0x09,
            UserPinSelectOptions = 0x0A,
            MagRefVector = 0x0E,
            ScaleFactorCheck = 0x0F,
            UserOrientation = 0x11
        };

        // The Attitude value byte offsets - this enum borrowed directly from the CHIMUVRU driver
        private enum AttitudeFields : byte
        {
            RollAngle = 0,
            PitchAngle = 4,
            YawAngle = 8,
            RollAngleRate = 12,
            PitchAngleRate = 16,
            YawAngleRate = 20,
            // We don't unpack Quaternion values but they will need to be packed to complete the response message
            QuaternionW = 24,
            QuaternionX = 28,
            QuaternionY = 32,
            QuaternionZ = 36,
            QuaternionWRate = 40,
            QuaternionXRate = 44,
            QuaternionYRate = 48,
            QuaternionZRate = 52,
            Calibration = 56,
            BuiltInTest = 57,
            Configuration = 58
        }

        // The IMUFP (Acceleration) value byte offsets - this enum borrowed directly from the CHIMUVRU driver
        private enum IMUFPFields : byte
        {
            XAcceleration = 4,
            YAcceleration = 8,
            ZAcceleration = 12,
            // The below fields are not unpacked here, but they will need to be packed to complete the response message
            XGyro = 16,
            YGyro = 20,
            ZGyro = 24,
            XMagnetic = 28,
            YMagnetic = 32,
            ZMagnetic = 36,
            Spare = 40,
            Time = 44,
        };
    }
}
