/// Packable struct declaration for HJ Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/HJProtocol/Protocol.cs -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///

using System;

using HamJet.Data.Utilities;
using HamJet.Protocols.BaseProtocol;
using System.Collections.Generic;
using System.Linq;

// Defines

// Types
namespace HamJet.Protocols.HJProtocol
{

    //////////////////////////////////////////////////////////////////////////////
    //  A simple Diagnostic that only reports the immediate value and it's status.
    //  NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd0
    //////////////////////////////////////////////////////////////////////////////
    public class ValueDiagnostic : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.DiagnosticCode Diagnostic = new HamJet.Types.HJTypes.DiagnosticCode();
        public uint Reading = new uint();
        public HamJet.Types.HJTypes.FailureCode Failure = new HamJet.Types.HJTypes.FailureCode();
        public HamJet.Types.HJTypes.DiagnosticInstance Instance = new HamJet.Types.HJTypes.DiagnosticInstance();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DiagnosticMetadata = new FieldMetadata(nameof(Diagnostic), 1, 1, 16, typeof(HamJet.Types.HJTypes.DiagnosticCode));
        public static FieldMetadata ReadingMetadata = new FieldMetadata(nameof(Reading), 2, 1, 32, typeof(uint));
        public static FieldMetadata FailureMetadata = new FieldMetadata(nameof(Failure), 3, 1, 4, typeof(HamJet.Types.HJTypes.FailureCode));
        public static FieldMetadata InstanceMetadata = new FieldMetadata(nameof(Instance), 4, 1, 4, typeof(HamJet.Types.HJTypes.DiagnosticInstance));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DiagnosticMetadata,
            ReadingMetadata,
            FailureMetadata,
            InstanceMetadata,
        };


        /// Create a new, unfilled parameter group
        public ValueDiagnostic()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ValueDiagnostic(HamJet.Types.HJTypes.DiagnosticCode diagnostic, uint reading, HamJet.Types.HJTypes.FailureCode failure, HamJet.Types.HJTypes.DiagnosticInstance instance)
        {
            
            this.Diagnostic = diagnostic;
            this.Reading = reading;
            this.Failure = failure;
            this.Instance = instance;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Diagnostic=" + Diagnostic.ToString()
                     + " " +
                    "Reading=" + Reading.ToString()
                     + " " +
                    "Failure=" + Failure.ToString()
                     + " " +
                    "Instance=" + Instance.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNValueDiagnostic; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Diagnostic.PackInto( packer );

                Reading.PackInto( 32, packer );

                Failure.PackInto( packer );

                //
                // Extension. 2022-EHXGlassBridge extension

                Instance.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            Diagnostic.UnpackFrom( unpacker );

            Reading.UnpackFrom( 32, unpacker );

            Failure.UnpackFrom( unpacker );

            if ( bufferLength < 7 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. 2022-EHXGlassBridge extension
            //

            Instance.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Diagnostic):
                    value = this.Diagnostic;
                    break;
                case nameof(this.Reading):
                    value = this.Reading;
                    break;
                case nameof(this.Failure):
                    value = this.Failure;
                    break;
                case nameof(this.Instance):
                    value = this.Instance;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Diagnostic = (HamJet.Types.HJTypes.DiagnosticCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Reading = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Failure = (HamJet.Types.HJTypes.FailureCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Instance = (HamJet.Types.HJTypes.DiagnosticInstance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A Diagnostic that reports a measured value and it's status.
    //  NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd1
    //////////////////////////////////////////////////////////////////////////////
    public class LevelDiagnostic : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.DiagnosticCode Diagnostic = new HamJet.Types.HJTypes.DiagnosticCode();
        public ushort Reading = new ushort();
        public ushort Average = new ushort();
        public HamJet.Types.HJTypes.FailureCode Failure = new HamJet.Types.HJTypes.FailureCode();
        public HamJet.Types.HJTypes.DiagnosticInstance Instance = new HamJet.Types.HJTypes.DiagnosticInstance();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DiagnosticMetadata = new FieldMetadata(nameof(Diagnostic), 1, 1, 16, typeof(HamJet.Types.HJTypes.DiagnosticCode));
        public static FieldMetadata ReadingMetadata = new FieldMetadata(nameof(Reading), 2, 1, 16, typeof(ushort));
        public static FieldMetadata AverageMetadata = new FieldMetadata(nameof(Average), 3, 1, 16, typeof(ushort));
        public static FieldMetadata FailureMetadata = new FieldMetadata(nameof(Failure), 4, 1, 4, typeof(HamJet.Types.HJTypes.FailureCode));
        public static FieldMetadata InstanceMetadata = new FieldMetadata(nameof(Instance), 5, 1, 4, typeof(HamJet.Types.HJTypes.DiagnosticInstance));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DiagnosticMetadata,
            ReadingMetadata,
            AverageMetadata,
            FailureMetadata,
            InstanceMetadata,
        };


        /// Create a new, unfilled parameter group
        public LevelDiagnostic()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public LevelDiagnostic(HamJet.Types.HJTypes.DiagnosticCode diagnostic, ushort reading, ushort average, HamJet.Types.HJTypes.FailureCode failure, HamJet.Types.HJTypes.DiagnosticInstance instance)
        {
            
            this.Diagnostic = diagnostic;
            this.Reading = reading;
            this.Average = average;
            this.Failure = failure;
            this.Instance = instance;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Diagnostic=" + Diagnostic.ToString()
                     + " " +
                    "Reading=" + Reading.ToString()
                     + " " +
                    "Average=" + Average.ToString()
                     + " " +
                    "Failure=" + Failure.ToString()
                     + " " +
                    "Instance=" + Instance.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNLevelDiagnostic; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Diagnostic.PackInto( packer );

                Reading.PackInto( 16, packer );

                Average.PackInto( 16, packer );

                Failure.PackInto( packer );

                //
                // Extension. 2022-EHXGlassBridge extension

                Instance.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            Diagnostic.UnpackFrom( unpacker );

            Reading.UnpackFrom( 16, unpacker );

            Average.UnpackFrom( 16, unpacker );

            Failure.UnpackFrom( unpacker );

            if ( bufferLength < 7 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. 2022-EHXGlassBridge extension
            //

            Instance.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Diagnostic):
                    value = this.Diagnostic;
                    break;
                case nameof(this.Reading):
                    value = this.Reading;
                    break;
                case nameof(this.Average):
                    value = this.Average;
                    break;
                case nameof(this.Failure):
                    value = this.Failure;
                    break;
                case nameof(this.Instance):
                    value = this.Instance;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Diagnostic = (HamJet.Types.HJTypes.DiagnosticCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Reading = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Average = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Failure = (HamJet.Types.HJTypes.FailureCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Instance = (HamJet.Types.HJTypes.DiagnosticInstance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Application Software Version information. This must be restricted to 7 bytes
    //  as it may need to be sent to a specific address (which uses up a byte).
    //  This is actually packed into 6 bytes - so that the same packing could also be
    //  used in the Bootloader - tho' that would require a change to the Bootloader...
    //  BUT if I had my time over, I would actually make this the same as the Bootloader.
    //  I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
    //  Hence, the addition of 'Application Version Extended'.: 0xfff0
    //////////////////////////////////////////////////////////////////////////////
    public class ApplicationVersion : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte Major = new byte();
        public ushort Minor = new ushort();
        public uint Build = new uint();
        public HamJet.Types.HJTypes.VersionStage Stage = new HamJet.Types.HJTypes.VersionStage();
        public HamJet.Types.HJTypes.PatchNumberShort PatchNumber = new HamJet.Types.HJTypes.PatchNumberShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata MajorMetadata = new FieldMetadata(nameof(Major), 1, 1, 4, typeof(byte));
        public static FieldMetadata MinorMetadata = new FieldMetadata(nameof(Minor), 2, 1, 12, typeof(ushort));
        public static FieldMetadata BuildMetadata = new FieldMetadata(nameof(Build), 3, 1, 24, typeof(uint));
        public static FieldMetadata StageMetadata = new FieldMetadata(nameof(Stage), 4, 1, 4, typeof(HamJet.Types.HJTypes.VersionStage));
        public static FieldMetadata PatchNumberMetadata = new FieldMetadata(nameof(PatchNumber), 5, 1, 4, typeof(HamJet.Types.HJTypes.PatchNumberShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            MajorMetadata,
            MinorMetadata,
            BuildMetadata,
            StageMetadata,
            PatchNumberMetadata,
        };


        /// Create a new, unfilled parameter group
        public ApplicationVersion()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ApplicationVersion(byte major, ushort minor, uint build, HamJet.Types.HJTypes.VersionStage stage, HamJet.Types.HJTypes.PatchNumberShort patchnumber)
        {
            
            this.Major = major;
            this.Minor = minor;
            this.Build = build;
            this.Stage = stage;
            this.PatchNumber = patchnumber;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Major=" + Major.ToString()
                     + " " +
                    "Minor=" + Minor.ToString()
                     + " " +
                    "Build=" + Build.ToString()
                     + " " +
                    "Stage=" + Stage.ToString()
                     + " " +
                    "PatchNumber=" + PatchNumber.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNApplicationVersion; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Major.PackInto( 4, packer );

                Minor.PackInto( 12, packer );

                Build.PackInto( 24, packer );

                Stage.PackInto( packer );

                PatchNumber.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }

            Major.UnpackFrom( 4, unpacker );

            Minor.UnpackFrom( 12, unpacker );

            Build.UnpackFrom( 24, unpacker );

            Stage.UnpackFrom( unpacker );

            PatchNumber.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Major):
                    value = this.Major;
                    break;
                case nameof(this.Minor):
                    value = this.Minor;
                    break;
                case nameof(this.Build):
                    value = this.Build;
                    break;
                case nameof(this.Stage):
                    value = this.Stage;
                    break;
                case nameof(this.PatchNumber):
                    value = this.PatchNumber;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Major = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Minor = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Build = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Stage = (HamJet.Types.HJTypes.VersionStage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.PatchNumber = (HamJet.Types.HJTypes.PatchNumberShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Bootloader Software Version information. This must be restricted to 7 bytes
    //  as it may need to be sent to a specific address (which uses up a byte).
    //  This is actually packed into 6 bytes - so that the same packing could also be
    //  used in the Bootloader - tho' that would require a change to the Bootloader...
    //  BUT if I had my time over, I would actually make this the same as the Bootloader.
    //  I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
    //  Hence, the addition of 'Bootloader Version Extended'.: 0xfff1
    //////////////////////////////////////////////////////////////////////////////
    public class BootloaderVersion : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte Major = new byte();
        public ushort Minor = new ushort();
        public uint Build = new uint();
        public HamJet.Types.HJTypes.VersionStage Stage = new HamJet.Types.HJTypes.VersionStage();
        public HamJet.Types.HJTypes.PatchNumberShort PatchNumber = new HamJet.Types.HJTypes.PatchNumberShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata MajorMetadata = new FieldMetadata(nameof(Major), 1, 1, 4, typeof(byte));
        public static FieldMetadata MinorMetadata = new FieldMetadata(nameof(Minor), 2, 1, 12, typeof(ushort));
        public static FieldMetadata BuildMetadata = new FieldMetadata(nameof(Build), 3, 1, 24, typeof(uint));
        public static FieldMetadata StageMetadata = new FieldMetadata(nameof(Stage), 4, 1, 4, typeof(HamJet.Types.HJTypes.VersionStage));
        public static FieldMetadata PatchNumberMetadata = new FieldMetadata(nameof(PatchNumber), 5, 1, 4, typeof(HamJet.Types.HJTypes.PatchNumberShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            MajorMetadata,
            MinorMetadata,
            BuildMetadata,
            StageMetadata,
            PatchNumberMetadata,
        };


        /// Create a new, unfilled parameter group
        public BootloaderVersion()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BootloaderVersion(byte major, ushort minor, uint build, HamJet.Types.HJTypes.VersionStage stage, HamJet.Types.HJTypes.PatchNumberShort patchnumber)
        {
            
            this.Major = major;
            this.Minor = minor;
            this.Build = build;
            this.Stage = stage;
            this.PatchNumber = patchnumber;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Major=" + Major.ToString()
                     + " " +
                    "Minor=" + Minor.ToString()
                     + " " +
                    "Build=" + Build.ToString()
                     + " " +
                    "Stage=" + Stage.ToString()
                     + " " +
                    "PatchNumber=" + PatchNumber.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBootloaderVersion; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Major.PackInto( 4, packer );

                Minor.PackInto( 12, packer );

                Build.PackInto( 24, packer );

                Stage.PackInto( packer );

                PatchNumber.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }

            Major.UnpackFrom( 4, unpacker );

            Minor.UnpackFrom( 12, unpacker );

            Build.UnpackFrom( 24, unpacker );

            Stage.UnpackFrom( unpacker );

            PatchNumber.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Major):
                    value = this.Major;
                    break;
                case nameof(this.Minor):
                    value = this.Minor;
                    break;
                case nameof(this.Build):
                    value = this.Build;
                    break;
                case nameof(this.Stage):
                    value = this.Stage;
                    break;
                case nameof(this.PatchNumber):
                    value = this.PatchNumber;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Major = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Minor = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Build = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Stage = (HamJet.Types.HJTypes.VersionStage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.PatchNumber = (HamJet.Types.HJTypes.PatchNumberShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Application Software Package information. This must be restricted to 7 bytes
    //  as it may need to be sent to a specific address (which uses up a byte).
    //  This is actually packed into 6 bytes - so that the same packing could also be used
    //  in the Bootloader - tho' that would require a change to the Bootloader...
    //  BUT if I had my time over, I would make this the same as the Bootloader.
    //  I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
    //  Hence, the addition of 'Package Version Extended'.: 0xfff2
    //////////////////////////////////////////////////////////////////////////////
    public class PackageVersion : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public ushort Set = new ushort();
        public uint Build = new uint();
        public HamJet.Types.HJTypes.VersionStage Stage = new HamJet.Types.HJTypes.VersionStage();
        public HamJet.Types.HJTypes.PatchNumberShort PatchNumber = new HamJet.Types.HJTypes.PatchNumberShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SetMetadata = new FieldMetadata(nameof(Set), 1, 1, 16, typeof(ushort));
        public static FieldMetadata BuildMetadata = new FieldMetadata(nameof(Build), 2, 1, 24, typeof(uint));
        public static FieldMetadata StageMetadata = new FieldMetadata(nameof(Stage), 3, 1, 4, typeof(HamJet.Types.HJTypes.VersionStage));
        public static FieldMetadata PatchNumberMetadata = new FieldMetadata(nameof(PatchNumber), 4, 1, 4, typeof(HamJet.Types.HJTypes.PatchNumberShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SetMetadata,
            BuildMetadata,
            StageMetadata,
            PatchNumberMetadata,
        };


        /// Create a new, unfilled parameter group
        public PackageVersion()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public PackageVersion(ushort set, uint build, HamJet.Types.HJTypes.VersionStage stage, HamJet.Types.HJTypes.PatchNumberShort patchnumber)
        {
            
            this.Set = set;
            this.Build = build;
            this.Stage = stage;
            this.PatchNumber = patchnumber;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Set=" + Set.ToString()
                     + " " +
                    "Build=" + Build.ToString()
                     + " " +
                    "Stage=" + Stage.ToString()
                     + " " +
                    "PatchNumber=" + PatchNumber.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNPackageVersion; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Set.PackInto( 16, packer );

                Build.PackInto( 24, packer );

                Stage.PackInto( packer );

                PatchNumber.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }

            Set.UnpackFrom( 16, unpacker );

            Build.UnpackFrom( 24, unpacker );

            Stage.UnpackFrom( unpacker );

            PatchNumber.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Set):
                    value = this.Set;
                    break;
                case nameof(this.Build):
                    value = this.Build;
                    break;
                case nameof(this.Stage):
                    value = this.Stage;
                    break;
                case nameof(this.PatchNumber):
                    value = this.PatchNumber;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Set = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Build = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Stage = (HamJet.Types.HJTypes.VersionStage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PatchNumber = (HamJet.Types.HJTypes.PatchNumberShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xfff3
    //////////////////////////////////////////////////////////////////////////////
    public class PoolCounters : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte RXCANFramePoolMaxClaimed = new byte();
        public ushort RXCANFramePoolRejectedClaims = new ushort();
        public byte TXCANFramePoolMaxClaimed = new byte();
        public ushort TXCANFramePoolRejectedClaims = new ushort();
        public byte PDUPoolMaxClaimed = new byte();
        public ushort PDUPoolRejectedClaims = new ushort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata RXCANFramePoolMaxClaimedMetadata = new FieldMetadata(nameof(RXCANFramePoolMaxClaimed), 1, 1, 5, typeof(byte));
        public static FieldMetadata RXCANFramePoolRejectedClaimsMetadata = new FieldMetadata(nameof(RXCANFramePoolRejectedClaims), 2, 1, 15, typeof(ushort));
        public static FieldMetadata TXCANFramePoolMaxClaimedMetadata = new FieldMetadata(nameof(TXCANFramePoolMaxClaimed), 3, 1, 5, typeof(byte));
        public static FieldMetadata TXCANFramePoolRejectedClaimsMetadata = new FieldMetadata(nameof(TXCANFramePoolRejectedClaims), 4, 1, 15, typeof(ushort));
        public static FieldMetadata PDUPoolMaxClaimedMetadata = new FieldMetadata(nameof(PDUPoolMaxClaimed), 5, 1, 7, typeof(byte));
        public static FieldMetadata PDUPoolRejectedClaimsMetadata = new FieldMetadata(nameof(PDUPoolRejectedClaims), 6, 1, 16, typeof(ushort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            RXCANFramePoolMaxClaimedMetadata,
            RXCANFramePoolRejectedClaimsMetadata,
            TXCANFramePoolMaxClaimedMetadata,
            TXCANFramePoolRejectedClaimsMetadata,
            PDUPoolMaxClaimedMetadata,
            PDUPoolRejectedClaimsMetadata,
        };


        /// Create a new, unfilled parameter group
        public PoolCounters()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public PoolCounters(byte rxcanframepoolmaxclaimed, ushort rxcanframepoolrejectedclaims, byte txcanframepoolmaxclaimed, ushort txcanframepoolrejectedclaims, byte pdupoolmaxclaimed, ushort pdupoolrejectedclaims)
        {
            
            this.RXCANFramePoolMaxClaimed = rxcanframepoolmaxclaimed;
            this.RXCANFramePoolRejectedClaims = rxcanframepoolrejectedclaims;
            this.TXCANFramePoolMaxClaimed = txcanframepoolmaxclaimed;
            this.TXCANFramePoolRejectedClaims = txcanframepoolrejectedclaims;
            this.PDUPoolMaxClaimed = pdupoolmaxclaimed;
            this.PDUPoolRejectedClaims = pdupoolrejectedclaims;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "RXCANFramePoolMaxClaimed=" + RXCANFramePoolMaxClaimed.ToString()
                     + " " +
                    "RXCANFramePoolRejectedClaims=" + RXCANFramePoolRejectedClaims.ToString()
                     + " " +
                    "TXCANFramePoolMaxClaimed=" + TXCANFramePoolMaxClaimed.ToString()
                     + " " +
                    "TXCANFramePoolRejectedClaims=" + TXCANFramePoolRejectedClaims.ToString()
                     + " " +
                    "PDUPoolMaxClaimed=" + PDUPoolMaxClaimed.ToString()
                     + " " +
                    "PDUPoolRejectedClaims=" + PDUPoolRejectedClaims.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNPoolCounters; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                RXCANFramePoolMaxClaimed.PackInto( 5, packer );

                RXCANFramePoolRejectedClaims.PackInto( 15, packer );

                TXCANFramePoolMaxClaimed.PackInto( 5, packer );

                TXCANFramePoolRejectedClaims.PackInto( 15, packer );

                PDUPoolMaxClaimed.PackInto( 7, packer );

                PDUPoolRejectedClaims.PackInto( 16, packer );

                // 1 bit fill
                packer.Add( 0xFFFFFFFFu, 1 );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            RXCANFramePoolMaxClaimed.UnpackFrom( 5, unpacker );

            RXCANFramePoolRejectedClaims.UnpackFrom( 15, unpacker );

            TXCANFramePoolMaxClaimed.UnpackFrom( 5, unpacker );

            TXCANFramePoolRejectedClaims.UnpackFrom( 15, unpacker );

            PDUPoolMaxClaimed.UnpackFrom( 7, unpacker );

            PDUPoolRejectedClaims.UnpackFrom( 16, unpacker );

            // 1 bit fill
            unpacker.Skip(1);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.RXCANFramePoolMaxClaimed):
                    value = this.RXCANFramePoolMaxClaimed;
                    break;
                case nameof(this.RXCANFramePoolRejectedClaims):
                    value = this.RXCANFramePoolRejectedClaims;
                    break;
                case nameof(this.TXCANFramePoolMaxClaimed):
                    value = this.TXCANFramePoolMaxClaimed;
                    break;
                case nameof(this.TXCANFramePoolRejectedClaims):
                    value = this.TXCANFramePoolRejectedClaims;
                    break;
                case nameof(this.PDUPoolMaxClaimed):
                    value = this.PDUPoolMaxClaimed;
                    break;
                case nameof(this.PDUPoolRejectedClaims):
                    value = this.PDUPoolRejectedClaims;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.RXCANFramePoolMaxClaimed = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.RXCANFramePoolRejectedClaims = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.TXCANFramePoolMaxClaimed = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.TXCANFramePoolRejectedClaims = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.PDUPoolMaxClaimed = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.PDUPoolRejectedClaims = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xfff4
    //////////////////////////////////////////////////////////////////////////////
    public class PortCounters : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte PortID = new byte();
        public uint Fetched = new uint();
        public uint Sent = new uint();
        public ushort Unsent = new ushort();
        public ushort Unfetched = new ushort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata PortIDMetadata = new FieldMetadata(nameof(PortID), 1, 1, 4, typeof(byte));
        public static FieldMetadata FetchedMetadata = new FieldMetadata(nameof(Fetched), 2, 1, 20, typeof(uint));
        public static FieldMetadata SentMetadata = new FieldMetadata(nameof(Sent), 3, 1, 20, typeof(uint));
        public static FieldMetadata UnsentMetadata = new FieldMetadata(nameof(Unsent), 4, 1, 10, typeof(ushort));
        public static FieldMetadata UnfetchedMetadata = new FieldMetadata(nameof(Unfetched), 5, 1, 10, typeof(ushort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            PortIDMetadata,
            FetchedMetadata,
            SentMetadata,
            UnsentMetadata,
            UnfetchedMetadata,
        };


        /// Create a new, unfilled parameter group
        public PortCounters()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public PortCounters(byte portid, uint fetched, uint sent, ushort unsent, ushort unfetched)
        {
            
            this.PortID = portid;
            this.Fetched = fetched;
            this.Sent = sent;
            this.Unsent = unsent;
            this.Unfetched = unfetched;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "PortID=" + PortID.ToString()
                     + " " +
                    "Fetched=" + Fetched.ToString()
                     + " " +
                    "Sent=" + Sent.ToString()
                     + " " +
                    "Unsent=" + Unsent.ToString()
                     + " " +
                    "Unfetched=" + Unfetched.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNPortCounters; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                PortID.PackInto( 4, packer );

                Fetched.PackInto( 20, packer );

                Sent.PackInto( 20, packer );

                Unsent.PackInto( 10, packer );

                Unfetched.PackInto( 10, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            PortID.UnpackFrom( 4, unpacker );

            Fetched.UnpackFrom( 20, unpacker );

            Sent.UnpackFrom( 20, unpacker );

            Unsent.UnpackFrom( 10, unpacker );

            Unfetched.UnpackFrom( 10, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.PortID):
                    value = this.PortID;
                    break;
                case nameof(this.Fetched):
                    value = this.Fetched;
                    break;
                case nameof(this.Sent):
                    value = this.Sent;
                    break;
                case nameof(this.Unsent):
                    value = this.Unsent;
                    break;
                case nameof(this.Unfetched):
                    value = this.Unfetched;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.PortID = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Fetched = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Sent = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Unsent = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Unfetched = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Application Software Version information. This must be restricted to 7 bytes
    //  as it may need to be sent to a specific address (which uses up a byte).
    //  This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
    //  Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
    //  This is intended to replace 'Application Version' (which will be deprecated) and provide an extended 'Patch' range as well as
    //  limits that line up with the Bootloader's Software Version message limits.: 0xfff5
    //////////////////////////////////////////////////////////////////////////////
    public class ApplicationVersionExtended : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte Major = new byte();
        public ushort Minor = new ushort();
        public HamJet.Types.HJTypes.PatchNumber Patch = new HamJet.Types.HJTypes.PatchNumber();
        public uint Build = new uint();
        public HamJet.Types.HJTypes.VersionStage Stage = new HamJet.Types.HJTypes.VersionStage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata MajorMetadata = new FieldMetadata(nameof(Major), 1, 1, 6, typeof(byte));
        public static FieldMetadata MinorMetadata = new FieldMetadata(nameof(Minor), 2, 1, 10, typeof(ushort));
        public static FieldMetadata PatchMetadata = new FieldMetadata(nameof(Patch), 3, 1, 8, typeof(HamJet.Types.HJTypes.PatchNumber));
        public static FieldMetadata BuildMetadata = new FieldMetadata(nameof(Build), 4, 1, 20, typeof(uint));
        public static FieldMetadata StageMetadata = new FieldMetadata(nameof(Stage), 5, 1, 4, typeof(HamJet.Types.HJTypes.VersionStage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            MajorMetadata,
            MinorMetadata,
            PatchMetadata,
            BuildMetadata,
            StageMetadata,
        };


        /// Create a new, unfilled parameter group
        public ApplicationVersionExtended()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ApplicationVersionExtended(byte major, ushort minor, HamJet.Types.HJTypes.PatchNumber patch, uint build, HamJet.Types.HJTypes.VersionStage stage)
        {
            
            this.Major = major;
            this.Minor = minor;
            this.Patch = patch;
            this.Build = build;
            this.Stage = stage;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Major=" + Major.ToString()
                     + " " +
                    "Minor=" + Minor.ToString()
                     + " " +
                    "Patch=" + Patch.ToString()
                     + " " +
                    "Build=" + Build.ToString()
                     + " " +
                    "Stage=" + Stage.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNApplicationVersionExtended; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Major.PackInto( 6, packer );

                Minor.PackInto( 10, packer );

                Patch.PackInto( packer );

                Build.PackInto( 20, packer );

                Stage.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }

            Major.UnpackFrom( 6, unpacker );

            Minor.UnpackFrom( 10, unpacker );

            Patch.UnpackFrom( unpacker );

            Build.UnpackFrom( 20, unpacker );

            Stage.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Major):
                    value = this.Major;
                    break;
                case nameof(this.Minor):
                    value = this.Minor;
                    break;
                case nameof(this.Patch):
                    value = this.Patch;
                    break;
                case nameof(this.Build):
                    value = this.Build;
                    break;
                case nameof(this.Stage):
                    value = this.Stage;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Major = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Minor = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Patch = (HamJet.Types.HJTypes.PatchNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Build = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Stage = (HamJet.Types.HJTypes.VersionStage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Bootloader Software Version information. This must be restricted to 7 bytes
    //  as it may need to be sent to a specific address (which uses up a byte).
    //  This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
    //  Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
    //  This is intended to replace 'Bootloader Version' (which will be deprecated) and provide an extended 'Patch' range as well as
    //  limits that line up with the Bootloader's Software Version message limits.: 0xfff6
    //////////////////////////////////////////////////////////////////////////////
    public class BootloaderVersionExtended : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte Major = new byte();
        public ushort Minor = new ushort();
        public HamJet.Types.HJTypes.PatchNumber Patch = new HamJet.Types.HJTypes.PatchNumber();
        public uint Build = new uint();
        public HamJet.Types.HJTypes.VersionStage Stage = new HamJet.Types.HJTypes.VersionStage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata MajorMetadata = new FieldMetadata(nameof(Major), 1, 1, 6, typeof(byte));
        public static FieldMetadata MinorMetadata = new FieldMetadata(nameof(Minor), 2, 1, 10, typeof(ushort));
        public static FieldMetadata PatchMetadata = new FieldMetadata(nameof(Patch), 3, 1, 8, typeof(HamJet.Types.HJTypes.PatchNumber));
        public static FieldMetadata BuildMetadata = new FieldMetadata(nameof(Build), 4, 1, 20, typeof(uint));
        public static FieldMetadata StageMetadata = new FieldMetadata(nameof(Stage), 5, 1, 4, typeof(HamJet.Types.HJTypes.VersionStage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            MajorMetadata,
            MinorMetadata,
            PatchMetadata,
            BuildMetadata,
            StageMetadata,
        };


        /// Create a new, unfilled parameter group
        public BootloaderVersionExtended()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BootloaderVersionExtended(byte major, ushort minor, HamJet.Types.HJTypes.PatchNumber patch, uint build, HamJet.Types.HJTypes.VersionStage stage)
        {
            
            this.Major = major;
            this.Minor = minor;
            this.Patch = patch;
            this.Build = build;
            this.Stage = stage;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Major=" + Major.ToString()
                     + " " +
                    "Minor=" + Minor.ToString()
                     + " " +
                    "Patch=" + Patch.ToString()
                     + " " +
                    "Build=" + Build.ToString()
                     + " " +
                    "Stage=" + Stage.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBootloaderVersionExtended; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Major.PackInto( 6, packer );

                Minor.PackInto( 10, packer );

                Patch.PackInto( packer );

                Build.PackInto( 20, packer );

                Stage.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }

            Major.UnpackFrom( 6, unpacker );

            Minor.UnpackFrom( 10, unpacker );

            Patch.UnpackFrom( unpacker );

            Build.UnpackFrom( 20, unpacker );

            Stage.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Major):
                    value = this.Major;
                    break;
                case nameof(this.Minor):
                    value = this.Minor;
                    break;
                case nameof(this.Patch):
                    value = this.Patch;
                    break;
                case nameof(this.Build):
                    value = this.Build;
                    break;
                case nameof(this.Stage):
                    value = this.Stage;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Major = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Minor = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Patch = (HamJet.Types.HJTypes.PatchNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Build = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Stage = (HamJet.Types.HJTypes.VersionStage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Application Software Package information. This must be restricted to 7 bytes
    //  as it may need to be sent to a specific address (which uses up a byte).
    //  This is actually packed into 6 bytes - and exactly the same as the Bootloader.
    //  I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
    //  This is intended to replace 'Package Version' (which will be deprecated) and provide an extended 'Patch' range as well as
    //  limits that line up with the Bootloader Package Version message limits.: 0xfff7
    //////////////////////////////////////////////////////////////////////////////
    public class PackageVersionExtended : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public ushort Set = new ushort();
        public uint Build = new uint();
        public HamJet.Types.HJTypes.VersionStage Stage = new HamJet.Types.HJTypes.VersionStage();
        public HamJet.Types.HJTypes.PatchNumber Patch = new HamJet.Types.HJTypes.PatchNumber();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SetMetadata = new FieldMetadata(nameof(Set), 1, 1, 16, typeof(ushort));
        public static FieldMetadata BuildMetadata = new FieldMetadata(nameof(Build), 2, 1, 20, typeof(uint));
        public static FieldMetadata StageMetadata = new FieldMetadata(nameof(Stage), 3, 1, 4, typeof(HamJet.Types.HJTypes.VersionStage));
        public static FieldMetadata PatchMetadata = new FieldMetadata(nameof(Patch), 4, 1, 8, typeof(HamJet.Types.HJTypes.PatchNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SetMetadata,
            BuildMetadata,
            StageMetadata,
            PatchMetadata,
        };


        /// Create a new, unfilled parameter group
        public PackageVersionExtended()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public PackageVersionExtended(ushort set, uint build, HamJet.Types.HJTypes.VersionStage stage, HamJet.Types.HJTypes.PatchNumber patch)
        {
            
            this.Set = set;
            this.Build = build;
            this.Stage = stage;
            this.Patch = patch;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Set=" + Set.ToString()
                     + " " +
                    "Build=" + Build.ToString()
                     + " " +
                    "Stage=" + Stage.ToString()
                     + " " +
                    "Patch=" + Patch.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNPackageVersionExtended; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Set.PackInto( 16, packer );

                Build.PackInto( 20, packer );

                Stage.PackInto( packer );

                Patch.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }

            Set.UnpackFrom( 16, unpacker );

            Build.UnpackFrom( 20, unpacker );

            Stage.UnpackFrom( unpacker );

            Patch.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Set):
                    value = this.Set;
                    break;
                case nameof(this.Build):
                    value = this.Build;
                    break;
                case nameof(this.Stage):
                    value = this.Stage;
                    break;
                case nameof(this.Patch):
                    value = this.Patch;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Set = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Build = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Stage = (HamJet.Types.HJTypes.VersionStage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Patch = (HamJet.Types.HJTypes.PatchNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Message used to set or query CAN Termination state. This must be restricted to 7 bytes
    //  as it may need to be sent to a specific address (which uses up a byte).: 0xfff8
    //////////////////////////////////////////////////////////////////////////////
    public class CANTermination : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public ushort Key = new ushort();
        public bool SetState = new bool();
        public HamJet.Types.HJTypes.Discrete State = new HamJet.Types.HJTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata KeyMetadata = new FieldMetadata(nameof(Key), 1, 1, 16, typeof(ushort));
        public static FieldMetadata SetStateMetadata = new FieldMetadata(nameof(SetState), 2, 1, 1, typeof(bool));
        public static FieldMetadata StateMetadata = new FieldMetadata(nameof(State), 3, 1, 2, typeof(HamJet.Types.HJTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            KeyMetadata,
            SetStateMetadata,
            StateMetadata,
        };


        /// Create a new, unfilled parameter group
        public CANTermination()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CANTermination(ushort key, bool setstate, HamJet.Types.HJTypes.Discrete state)
        {
            
            this.Key = key;
            this.SetState = setstate;
            this.State = state;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Key=" + Key.ToString()
                     + " " +
                    "SetState=" + SetState.ToString()
                     + " " +
                    "State=" + State.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCANTermination; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (3); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Key.PackInto( 16, packer );

                SetState.PackInto( 1, packer );

                State.PackInto( packer );

                // 5 bit fill
                packer.Add( 0xFFFFFFFFu, 5 );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 3 )
            {
                // Fail - message too small!
                return false;
            }

            Key.UnpackFrom( 16, unpacker );

            SetState.UnpackFrom( 1, unpacker );

            State.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Key):
                    value = this.Key;
                    break;
                case nameof(this.SetState):
                    value = this.SetState;
                    break;
                case nameof(this.State):
                    value = this.State;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Key = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.SetState = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.State = (HamJet.Types.HJTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used by external Tools to reformat the NV File System.
    //  The Node must be "Stopped", "Non-Participating", or in an equivalent application defined safe state for this to work.
    //  AVX3 performs the reformat based on handling a Request, but sends an Ack rather than the requested PG.
    //  Other HJ Node Apps (possibly also future versions of AVX3), perform the reformat based on handling a Command.
    //  Direct transmission of this PG (not as a Request or Command) has no effect for any implementations.
    //  Requests/Commands for this PG must always be addressed to a specific Node on a Network, broadcast will be ignored (not even a NACK).: 0xfff9
    //////////////////////////////////////////////////////////////////////////////
    public class ReformatNVFileSystem : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields

        
        // Field Bounds

        
        // Field Metadata

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
        };


        /// Create a new, unfilled parameter group
        public ReformatNVFileSystem()
        {
            
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
             ""
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNReformatNVFileSystem; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (0); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used by external Tools to erase a directory from the NV File System.
    //  Only used by Command so always addressed to a specific Node on a Network,
    //  and in AVX3 the Node must be 'Stopped' for this to work.: 0xfffa
    //////////////////////////////////////////////////////////////////////////////
    public class NVEraseDirectory : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.DirectoryID Directory = new HamJet.Types.HJTypes.DirectoryID();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DirectoryMetadata = new FieldMetadata(nameof(Directory), 1, 1, 4, typeof(HamJet.Types.HJTypes.DirectoryID));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DirectoryMetadata,
        };


        /// Create a new, unfilled parameter group
        public NVEraseDirectory()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public NVEraseDirectory(HamJet.Types.HJTypes.DirectoryID directory)
        {
            
            this.Directory = directory;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Directory=" + Directory.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNNVEraseDirectory; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Directory.PackInto( packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 1 )
            {
                // Fail - message too small!
                return false;
            }

            Directory.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Directory):
                    value = this.Directory;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Directory = (HamJet.Types.HJTypes.DirectoryID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xfffc
    //////////////////////////////////////////////////////////////////////////////
    public class HWVCommandBlock : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Data.Utilities.Blob Block = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds
        public const uint BlockCapacity = 8;

        
        // Field Metadata
        public static FieldMetadata BlockMetadata = new FieldMetadata(nameof(Block), 1, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BlockMetadata,
        };


        /// Create a new, unfilled parameter group
        public HWVCommandBlock()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HWVCommandBlock(HamJet.Data.Utilities.Blob block)
        {
            
            this.Block = block;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Block=" + HamJet.Data.Utilities.DataHelpers.DataToString(Block.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHWVCommandBlock; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (0 + Block.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                for (uint i = 0; i < Block.Count(); i++)
                {
                    packer.Add(Block.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Block.Allocate( blobSize );

            for (uint i = 0; i < Block.Count(); i++)
            {
                Block.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Block):
                    value = this.Block;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    // setFieldValue for blobs (Block) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xfffd
    //////////////////////////////////////////////////////////////////////////////
    public class HWVDataBlock : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Data.Utilities.Blob Block = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds
        public const uint BlockCapacity = 8;

        
        // Field Metadata
        public static FieldMetadata BlockMetadata = new FieldMetadata(nameof(Block), 1, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BlockMetadata,
        };


        /// Create a new, unfilled parameter group
        public HWVDataBlock()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HWVDataBlock(HamJet.Data.Utilities.Blob block)
        {
            
            this.Block = block;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Block=" + HamJet.Data.Utilities.DataHelpers.DataToString(Block.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHWVDataBlock; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (0 + Block.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                for (uint i = 0; i < Block.Count(); i++)
                {
                    packer.Add(Block.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Block.Allocate( blobSize );

            for (uint i = 0; i < Block.Count(); i++)
            {
                Block.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Block):
                    value = this.Block;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    // setFieldValue for blobs (Block) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Command sent to or response sent by the Bootloader, OR Reset-to-Boot
    //  commands sent to the application.
    //  All Bootloader commands are encapsulated within this one PGN in a "NMEA2000 Group
    //  Function" style, where the first field identifies the sub-command.
    //  The "Sequence" field is used only for the Start Write and Write sub-commands.
    //  Additional data (0-6 bytes) may be attached in the "Data" field.: 0xffff
    //////////////////////////////////////////////////////////////////////////////
    public class BootMessage : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.BootMessageID MessageID = new HamJet.Types.HJTypes.BootMessageID();
        public byte Sequence = new byte();
        public HamJet.Data.Utilities.Blob Data = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds
        public const uint DataCapacity = 6;

        
        // Field Metadata
        public static FieldMetadata MessageIDMetadata = new FieldMetadata(nameof(MessageID), 1, 1, 8, typeof(HamJet.Types.HJTypes.BootMessageID));
        public static FieldMetadata SequenceMetadata = new FieldMetadata(nameof(Sequence), 2, 1, 8, typeof(byte));
        public static FieldMetadata DataMetadata = new FieldMetadata(nameof(Data), 3, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            MessageIDMetadata,
            SequenceMetadata,
            DataMetadata,
        };


        /// Create a new, unfilled parameter group
        public BootMessage()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BootMessage(HamJet.Types.HJTypes.BootMessageID messageid, byte sequence, HamJet.Data.Utilities.Blob data)
        {
            
            this.MessageID = messageid;
            this.Sequence = sequence;
            this.Data = data;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "MessageID=" + MessageID.ToString()
                     + " " +
                    "Sequence=" + Sequence.ToString()
                     + " " +
                    "Data=" + HamJet.Data.Utilities.DataHelpers.DataToString(Data.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBootMessage; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 7; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (2 + Data.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                MessageID.PackInto( packer );

                Sequence.PackInto( 8, packer );

                for (uint i = 0; i < Data.Count(); i++)
                {
                    packer.Add(Data.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 2 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Data.Allocate( blobSize );

            MessageID.UnpackFrom( unpacker );

            Sequence.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < Data.Count(); i++)
            {
                Data.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.MessageID):
                    value = this.MessageID;
                    break;
                case nameof(this.Sequence):
                    value = this.Sequence;
                    break;
                case nameof(this.Data):
                    value = this.Data;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.MessageID = (HamJet.Types.HJTypes.BootMessageID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Sequence = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    // setFieldValue for blobs (Data) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A Diagnostic that reports the range of a simple value.: 0x1ffd0
    //////////////////////////////////////////////////////////////////////////////
    public class ValueDiagnosticRange : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.DiagnosticCode Diagnostic = new HamJet.Types.HJTypes.DiagnosticCode();
        public uint Reading = new uint();
        public ushort Count = new ushort();
        public uint Maximum = new uint();
        public uint Average = new uint();
        public uint Minimum = new uint();
        public uint StandardDeviation = new uint();
        public ushort FailureCount = new ushort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DiagnosticMetadata = new FieldMetadata(nameof(Diagnostic), 1, 1, 16, typeof(HamJet.Types.HJTypes.DiagnosticCode));
        public static FieldMetadata ReadingMetadata = new FieldMetadata(nameof(Reading), 2, 1, 32, typeof(uint));
        public static FieldMetadata CountMetadata = new FieldMetadata(nameof(Count), 3, 1, 16, typeof(ushort));
        public static FieldMetadata MaximumMetadata = new FieldMetadata(nameof(Maximum), 4, 1, 32, typeof(uint));
        public static FieldMetadata AverageMetadata = new FieldMetadata(nameof(Average), 5, 1, 32, typeof(uint));
        public static FieldMetadata MinimumMetadata = new FieldMetadata(nameof(Minimum), 6, 1, 32, typeof(uint));
        public static FieldMetadata StandardDeviationMetadata = new FieldMetadata(nameof(StandardDeviation), 7, 1, 32, typeof(uint));
        public static FieldMetadata FailureCountMetadata = new FieldMetadata(nameof(FailureCount), 8, 1, 16, typeof(ushort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DiagnosticMetadata,
            ReadingMetadata,
            CountMetadata,
            MaximumMetadata,
            AverageMetadata,
            MinimumMetadata,
            StandardDeviationMetadata,
            FailureCountMetadata,
        };


        /// Create a new, unfilled parameter group
        public ValueDiagnosticRange()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ValueDiagnosticRange(HamJet.Types.HJTypes.DiagnosticCode diagnostic, uint reading, ushort count, uint maximum, uint average, uint minimum, uint standarddeviation, ushort failurecount)
        {
            
            this.Diagnostic = diagnostic;
            this.Reading = reading;
            this.Count = count;
            this.Maximum = maximum;
            this.Average = average;
            this.Minimum = minimum;
            this.StandardDeviation = standarddeviation;
            this.FailureCount = failurecount;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Diagnostic=" + Diagnostic.ToString()
                     + " " +
                    "Reading=" + Reading.ToString()
                     + " " +
                    "Count=" + Count.ToString()
                     + " " +
                    "Maximum=" + Maximum.ToString()
                     + " " +
                    "Average=" + Average.ToString()
                     + " " +
                    "Minimum=" + Minimum.ToString()
                     + " " +
                    "StandardDeviation=" + StandardDeviation.ToString()
                     + " " +
                    "FailureCount=" + FailureCount.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNValueDiagnosticRange; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (26); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Diagnostic.PackInto( packer );

                Reading.PackInto( 32, packer );

                Count.PackInto( 16, packer );

                Maximum.PackInto( 32, packer );

                Average.PackInto( 32, packer );

                Minimum.PackInto( 32, packer );

                StandardDeviation.PackInto( 32, packer );

                FailureCount.PackInto( 16, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 26 )
            {
                // Fail - message too small!
                return false;
            }

            Diagnostic.UnpackFrom( unpacker );

            Reading.UnpackFrom( 32, unpacker );

            Count.UnpackFrom( 16, unpacker );

            Maximum.UnpackFrom( 32, unpacker );

            Average.UnpackFrom( 32, unpacker );

            Minimum.UnpackFrom( 32, unpacker );

            StandardDeviation.UnpackFrom( 32, unpacker );

            FailureCount.UnpackFrom( 16, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Diagnostic):
                    value = this.Diagnostic;
                    break;
                case nameof(this.Reading):
                    value = this.Reading;
                    break;
                case nameof(this.Count):
                    value = this.Count;
                    break;
                case nameof(this.Maximum):
                    value = this.Maximum;
                    break;
                case nameof(this.Average):
                    value = this.Average;
                    break;
                case nameof(this.Minimum):
                    value = this.Minimum;
                    break;
                case nameof(this.StandardDeviation):
                    value = this.StandardDeviation;
                    break;
                case nameof(this.FailureCount):
                    value = this.FailureCount;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Diagnostic = (HamJet.Types.HJTypes.DiagnosticCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Reading = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Count = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Maximum = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Average = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.Minimum = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.StandardDeviation = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.FailureCount = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A Diagnostic that reports the range of a measured value.: 0x1ffd1
    //////////////////////////////////////////////////////////////////////////////
    public class LevelDiagnosticRange : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.DiagnosticCode Diagnostic = new HamJet.Types.HJTypes.DiagnosticCode();
        public ushort Reading = new ushort();
        public ushort Count = new ushort();
        public ushort Maximum = new ushort();
        public ushort Average = new ushort();
        public ushort Minimum = new ushort();
        public ushort StandardDeviation = new ushort();
        public ushort FailureCount = new ushort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DiagnosticMetadata = new FieldMetadata(nameof(Diagnostic), 1, 1, 16, typeof(HamJet.Types.HJTypes.DiagnosticCode));
        public static FieldMetadata ReadingMetadata = new FieldMetadata(nameof(Reading), 2, 1, 16, typeof(ushort));
        public static FieldMetadata CountMetadata = new FieldMetadata(nameof(Count), 3, 1, 16, typeof(ushort));
        public static FieldMetadata MaximumMetadata = new FieldMetadata(nameof(Maximum), 4, 1, 16, typeof(ushort));
        public static FieldMetadata AverageMetadata = new FieldMetadata(nameof(Average), 5, 1, 16, typeof(ushort));
        public static FieldMetadata MinimumMetadata = new FieldMetadata(nameof(Minimum), 6, 1, 16, typeof(ushort));
        public static FieldMetadata StandardDeviationMetadata = new FieldMetadata(nameof(StandardDeviation), 7, 1, 16, typeof(ushort));
        public static FieldMetadata FailureCountMetadata = new FieldMetadata(nameof(FailureCount), 8, 1, 16, typeof(ushort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DiagnosticMetadata,
            ReadingMetadata,
            CountMetadata,
            MaximumMetadata,
            AverageMetadata,
            MinimumMetadata,
            StandardDeviationMetadata,
            FailureCountMetadata,
        };


        /// Create a new, unfilled parameter group
        public LevelDiagnosticRange()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public LevelDiagnosticRange(HamJet.Types.HJTypes.DiagnosticCode diagnostic, ushort reading, ushort count, ushort maximum, ushort average, ushort minimum, ushort standarddeviation, ushort failurecount)
        {
            
            this.Diagnostic = diagnostic;
            this.Reading = reading;
            this.Count = count;
            this.Maximum = maximum;
            this.Average = average;
            this.Minimum = minimum;
            this.StandardDeviation = standarddeviation;
            this.FailureCount = failurecount;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Diagnostic=" + Diagnostic.ToString()
                     + " " +
                    "Reading=" + Reading.ToString()
                     + " " +
                    "Count=" + Count.ToString()
                     + " " +
                    "Maximum=" + Maximum.ToString()
                     + " " +
                    "Average=" + Average.ToString()
                     + " " +
                    "Minimum=" + Minimum.ToString()
                     + " " +
                    "StandardDeviation=" + StandardDeviation.ToString()
                     + " " +
                    "FailureCount=" + FailureCount.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNLevelDiagnosticRange; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (16); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Diagnostic.PackInto( packer );

                Reading.PackInto( 16, packer );

                Count.PackInto( 16, packer );

                Maximum.PackInto( 16, packer );

                Average.PackInto( 16, packer );

                Minimum.PackInto( 16, packer );

                StandardDeviation.PackInto( 16, packer );

                FailureCount.PackInto( 16, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 16 )
            {
                // Fail - message too small!
                return false;
            }

            Diagnostic.UnpackFrom( unpacker );

            Reading.UnpackFrom( 16, unpacker );

            Count.UnpackFrom( 16, unpacker );

            Maximum.UnpackFrom( 16, unpacker );

            Average.UnpackFrom( 16, unpacker );

            Minimum.UnpackFrom( 16, unpacker );

            StandardDeviation.UnpackFrom( 16, unpacker );

            FailureCount.UnpackFrom( 16, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Diagnostic):
                    value = this.Diagnostic;
                    break;
                case nameof(this.Reading):
                    value = this.Reading;
                    break;
                case nameof(this.Count):
                    value = this.Count;
                    break;
                case nameof(this.Maximum):
                    value = this.Maximum;
                    break;
                case nameof(this.Average):
                    value = this.Average;
                    break;
                case nameof(this.Minimum):
                    value = this.Minimum;
                    break;
                case nameof(this.StandardDeviation):
                    value = this.StandardDeviation;
                    break;
                case nameof(this.FailureCount):
                    value = this.FailureCount;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Diagnostic = (HamJet.Types.HJTypes.DiagnosticCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Reading = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Count = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Maximum = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Average = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.Minimum = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.StandardDeviation = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.FailureCount = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A Diagnostic that reports a null terminated UTF-8 string.: 0x1ffd2
    //////////////////////////////////////////////////////////////////////////////
    public class TextDiagnostic : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.DiagnosticCode Diagnostic = new HamJet.Types.HJTypes.DiagnosticCode();
        public HamJet.Types.HJTypes.FailureCode Failure = new HamJet.Types.HJTypes.FailureCode();
        public HamJet.Data.Utilities.Blob Text = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds
        public const uint TextCapacity = 221;

        
        // Field Metadata
        public static FieldMetadata DiagnosticMetadata = new FieldMetadata(nameof(Diagnostic), 1, 1, 16, typeof(HamJet.Types.HJTypes.DiagnosticCode));
        public static FieldMetadata FailureMetadata = new FieldMetadata(nameof(Failure), 2, 1, 4, typeof(HamJet.Types.HJTypes.FailureCode));
        public static FieldMetadata TextMetadata = new FieldMetadata(nameof(Text), 3, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DiagnosticMetadata,
            FailureMetadata,
            TextMetadata,
        };


        /// Create a new, unfilled parameter group
        public TextDiagnostic()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public TextDiagnostic(HamJet.Types.HJTypes.DiagnosticCode diagnostic, HamJet.Types.HJTypes.FailureCode failure, HamJet.Data.Utilities.Blob text)
        {
            
            this.Diagnostic = diagnostic;
            this.Failure = failure;
            this.Text = text;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Diagnostic=" + Diagnostic.ToString()
                     + " " +
                    "Failure=" + Failure.ToString()
                     + " " +
                    "Text=" + HamJet.Data.Utilities.DataHelpers.DataToString(Text.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNTextDiagnostic; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (3 + Text.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Diagnostic.PackInto( packer );

                Failure.PackInto( packer );

                for (uint i = 0; i < Text.Count(); i++)
                {
                    packer.Add(Text.Byte(i), 8);
                }

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 3 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Text.Allocate( blobSize );

            Diagnostic.UnpackFrom( unpacker );

            Failure.UnpackFrom( unpacker );

            for (uint i = 0; i < Text.Count(); i++)
            {
                Text.SetByte(i, (byte)unpacker.Get(8));
            }

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Diagnostic):
                    value = this.Diagnostic;
                    break;
                case nameof(this.Failure):
                    value = this.Failure;
                    break;
                case nameof(this.Text):
                    value = this.Text;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Diagnostic = (HamJet.Types.HJTypes.DiagnosticCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Failure = (HamJet.Types.HJTypes.FailureCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    // setFieldValue for blobs (Text) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A label that contains a null terminated Text string as a blob of bytes: 0x1fff0
    //////////////////////////////////////////////////////////////////////////////
    public class Label : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.LabelType LabelType = new HamJet.Types.HJTypes.LabelType();
        public HamJet.Data.Utilities.Blob Text = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds
        public const uint TextCapacity = 222;

        
        // Field Metadata
        public static FieldMetadata LabelTypeMetadata = new FieldMetadata(nameof(LabelType), 1, 1, 8, typeof(HamJet.Types.HJTypes.LabelType));
        public static FieldMetadata TextMetadata = new FieldMetadata(nameof(Text), 2, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LabelTypeMetadata,
            TextMetadata,
        };


        /// Create a new, unfilled parameter group
        public Label()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public Label(HamJet.Types.HJTypes.LabelType labeltype, HamJet.Data.Utilities.Blob text)
        {
            
            this.LabelType = labeltype;
            this.Text = text;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "LabelType=" + LabelType.ToString()
                     + " " +
                    "Text=" + HamJet.Data.Utilities.DataHelpers.DataToString(Text.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNLabel; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1 + Text.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                LabelType.PackInto( packer );

                for (uint i = 0; i < Text.Count(); i++)
                {
                    packer.Add(Text.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 1 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Text.Allocate( blobSize );

            LabelType.UnpackFrom( unpacker );

            for (uint i = 0; i < Text.Count(); i++)
            {
                Text.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.LabelType):
                    value = this.LabelType;
                    break;
                case nameof(this.Text):
                    value = this.Text;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.LabelType = (HamJet.Types.HJTypes.LabelType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    // setFieldValue for blobs (Text) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Provides read file access to a nodes NV file system.
    //  Only used with Request so always addressed to a specific Node on a Network: 0x1fff1
    //////////////////////////////////////////////////////////////////////////////
    public class NVFile : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.DirectoryID Directory = new HamJet.Types.HJTypes.DirectoryID();
        public bool ReadNextFile = new bool();
        public HamJet.Types.HJTypes.FileID File = new HamJet.Types.HJTypes.FileID();
        public HamJet.Data.Utilities.Blob Content = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DirectoryMetadata = new FieldMetadata(nameof(Directory), 1, 1, 4, typeof(HamJet.Types.HJTypes.DirectoryID));
        public static FieldMetadata ReadNextFileMetadata = new FieldMetadata(nameof(ReadNextFile), 5, 1, 1, typeof(bool));
        public static FieldMetadata FileMetadata = new FieldMetadata(nameof(File), 3, 1, 32, typeof(HamJet.Types.HJTypes.FileID));
        public static FieldMetadata ContentMetadata = new FieldMetadata(nameof(Content), 4, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DirectoryMetadata,
            ReadNextFileMetadata,
            FileMetadata,
            ContentMetadata,
        };


        /// Create a new, unfilled parameter group
        public NVFile()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public NVFile(HamJet.Types.HJTypes.DirectoryID directory, bool readnextfile, HamJet.Types.HJTypes.FileID file, HamJet.Data.Utilities.Blob content)
        {
            
            this.Directory = directory;
            this.ReadNextFile = readnextfile;
            this.File = file;
            this.Content = content;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Directory=" + Directory.ToString()
                     + " " +
                    "ReadNextFile=" + ReadNextFile.ToString()
                     + " " +
                    "File=" + File.ToString()
                     + " " +
                    "Content=" + HamJet.Data.Utilities.DataHelpers.DataToString(Content.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNNVFile; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (5 + Content.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Directory.PackInto( packer );

                ReadNextFile.PackInto( 1, packer );

                // 3 bit fill
                packer.Add( 0xFFFFFFFFu, 3 );

                File.PackInto( packer );

                for (uint i = 0; i < Content.Count(); i++)
                {
                    packer.Add(Content.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 5 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Content.Allocate( blobSize );

            Directory.UnpackFrom( unpacker );

            ReadNextFile.UnpackFrom( 1, unpacker );

            // 3 bit fill
            unpacker.Skip(3);

            File.UnpackFrom( unpacker );

            for (uint i = 0; i < Content.Count(); i++)
            {
                Content.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Directory):
                    value = this.Directory;
                    break;
                case nameof(this.ReadNextFile):
                    value = this.ReadNextFile;
                    break;
                case nameof(this.File):
                    value = this.File;
                    break;
                case nameof(this.Content):
                    value = this.Content;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Directory = (HamJet.Types.HJTypes.DirectoryID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ReadNextFile = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.File = (HamJet.Types.HJTypes.FileID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    // setFieldValue for blobs (Content) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Fast-Packet implementation of HWV Command Block @ 65532 [0xFFFC] (PGN = 0x1FFFC): 0x1fffc
    //////////////////////////////////////////////////////////////////////////////
    public class HWVCommand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Data.Utilities.Blob Text = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds
        public const uint TextCapacity = 223;

        
        // Field Metadata
        public static FieldMetadata TextMetadata = new FieldMetadata(nameof(Text), 1, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TextMetadata,
        };


        /// Create a new, unfilled parameter group
        public HWVCommand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HWVCommand(HamJet.Data.Utilities.Blob text)
        {
            
            this.Text = text;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Text=" + HamJet.Data.Utilities.DataHelpers.DataToString(Text.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHWVCommand; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (0 + Text.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                for (uint i = 0; i < Text.Count(); i++)
                {
                    packer.Add(Text.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Text.Allocate( blobSize );

            for (uint i = 0; i < Text.Count(); i++)
            {
                Text.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Text):
                    value = this.Text;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    // setFieldValue for blobs (Text) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Fast-Packet implementation of HWV Data Block @ 65533 [0xFFFD] (PGN = 0x1FFFD): 0x1fffd
    //////////////////////////////////////////////////////////////////////////////
    public class HWVData : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Data.Utilities.Blob Text = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds
        public const uint TextCapacity = 223;

        
        // Field Metadata
        public static FieldMetadata TextMetadata = new FieldMetadata(nameof(Text), 1, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TextMetadata,
        };


        /// Create a new, unfilled parameter group
        public HWVData()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HWVData(HamJet.Data.Utilities.Blob text)
        {
            
            this.Text = text;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Text=" + HamJet.Data.Utilities.DataHelpers.DataToString(Text.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHWVData; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (0 + Text.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                for (uint i = 0; i < Text.Count(); i++)
                {
                    packer.Add(Text.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Text.Allocate( blobSize );

            for (uint i = 0; i < Text.Count(); i++)
            {
                Text.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Text):
                    value = this.Text;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    // setFieldValue for blobs (Text) not implemented
                    break;
                default:
                    break;
            }
        }
    };



    public class HJProtocolMap
    {
        private static List<(string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _lookup = new List<(string, PGNumber, Type, FieldMetadata[])>()
        {
                ( "ValueDiagnostic", PGNumber.PGNValueDiagnostic, typeof(ValueDiagnostic),  ValueDiagnostic.FieldMetadata ),
                ( "LevelDiagnostic", PGNumber.PGNLevelDiagnostic, typeof(LevelDiagnostic),  LevelDiagnostic.FieldMetadata ),
                ( "ValueDiagnosticRange", PGNumber.PGNValueDiagnosticRange, typeof(ValueDiagnosticRange),  ValueDiagnosticRange.FieldMetadata ),
                ( "LevelDiagnosticRange", PGNumber.PGNLevelDiagnosticRange, typeof(LevelDiagnosticRange),  LevelDiagnosticRange.FieldMetadata ),
                ( "TextDiagnostic", PGNumber.PGNTextDiagnostic, typeof(TextDiagnostic),  TextDiagnostic.FieldMetadata ),
                ( "ApplicationVersion", PGNumber.PGNApplicationVersion, typeof(ApplicationVersion),  ApplicationVersion.FieldMetadata ),
                ( "BootloaderVersion", PGNumber.PGNBootloaderVersion, typeof(BootloaderVersion),  BootloaderVersion.FieldMetadata ),
                ( "PackageVersion", PGNumber.PGNPackageVersion, typeof(PackageVersion),  PackageVersion.FieldMetadata ),
                ( "PoolCounters", PGNumber.PGNPoolCounters, typeof(PoolCounters),  PoolCounters.FieldMetadata ),
                ( "PortCounters", PGNumber.PGNPortCounters, typeof(PortCounters),  PortCounters.FieldMetadata ),
                ( "ApplicationVersionExtended", PGNumber.PGNApplicationVersionExtended, typeof(ApplicationVersionExtended),  ApplicationVersionExtended.FieldMetadata ),
                ( "BootloaderVersionExtended", PGNumber.PGNBootloaderVersionExtended, typeof(BootloaderVersionExtended),  BootloaderVersionExtended.FieldMetadata ),
                ( "PackageVersionExtended", PGNumber.PGNPackageVersionExtended, typeof(PackageVersionExtended),  PackageVersionExtended.FieldMetadata ),
                ( "CANTermination", PGNumber.PGNCANTermination, typeof(CANTermination),  CANTermination.FieldMetadata ),
                ( "ReformatNVFileSystem", PGNumber.PGNReformatNVFileSystem, typeof(ReformatNVFileSystem),  ReformatNVFileSystem.FieldMetadata ),
                ( "NVEraseDirectory", PGNumber.PGNNVEraseDirectory, typeof(NVEraseDirectory),  NVEraseDirectory.FieldMetadata ),
                ( "HWVCommandBlock", PGNumber.PGNHWVCommandBlock, typeof(HWVCommandBlock),  HWVCommandBlock.FieldMetadata ),
                ( "HWVDataBlock", PGNumber.PGNHWVDataBlock, typeof(HWVDataBlock),  HWVDataBlock.FieldMetadata ),
                ( "BootMessage", PGNumber.PGNBootMessage, typeof(BootMessage),  BootMessage.FieldMetadata ),
                ( "Label", PGNumber.PGNLabel, typeof(Label),  Label.FieldMetadata ),
                ( "NVFile", PGNumber.PGNNVFile, typeof(NVFile),  NVFile.FieldMetadata ),
                ( "HWVCommand", PGNumber.PGNHWVCommand, typeof(HWVCommand),  HWVCommand.FieldMetadata ),
                ( "HWVData", PGNumber.PGNHWVData, typeof(HWVData),  HWVData.FieldMetadata ),
        };

        private static Dictionary<string, (string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _dictionaryPGName = _lookup.ToDictionary( e => e.PGName, e => e, StringComparer.OrdinalIgnoreCase );

        private static Dictionary<PGNumber, (string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _dictionaryPGN = _lookup.ToDictionary( e => e.PGN, e => e);

        // pgName is expected to have spaces removed.
        // The lookup is also case insensitive.
        public static FieldMetadata[] GetFieldMetaData( string pgName )
        {
            if ( _dictionaryPGName.TryGetValue( pgName, out var result ) )
            {
                return result.FieldMetadata;
            }
            return null;
        }

        public static PGNumber? GetPGN( string pgName )
        {
            if ( _dictionaryPGName.TryGetValue( pgName, out var result ) )
            {
                return result.PGN;
            }
            return null;
        }

        public static FieldMetadata[] GetFieldMetaData( PGNumber pgn )
        {
            if ( _dictionaryPGN.TryGetValue(pgn, out var result) )
            {
                return result.FieldMetadata;
            }
            return null;
        }

        public static string GetPGName( PGNumber pgn )
        {
            if ( _dictionaryPGN.TryGetValue( pgn, out var result ) )
            {
                return result.PGName;
            }
            return null;
        }

        public static (PGNumber PGN, uint FieldNo) GetPGAndFieldNo( string pgName, string fieldName )
        {
            if ( _dictionaryPGName.TryGetValue( pgName, out var result ) )
            {
                var field = result.FieldMetadata.FirstOrDefault( f => string.Equals( f.Name, fieldName, StringComparison.OrdinalIgnoreCase ) );

                if ( field.Name != null )
                {
                    return (result.PGN, field.FieldNo);
                }
            }

            // Failed
            return default;
        }

        public static (Type PGType, FieldMetadata[] FieldMetadata) GetPGAndFieldMetadata( PGNumber pgn )
        {
            if ( _dictionaryPGN.TryGetValue( pgn, out var result ) )
            {
                return (result.PGType, result.FieldMetadata);
            }
            return default;
        }
    }
}
// namespace HamJet.Protocols.HJProtocol











































