/// Packing, unpacking and initialisation of structs for HJ Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cpp.tmpl -o ./Source/Generated/Protocol.cpp -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///

// Includes

#include <stdint.h>
#include <cstring>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/BitConverter.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "HJDataUtilities/BitArithmetic.h"

#include "HJProtocol/ProtocolDefinitions.h"
#include "HJProtocol/Protocol.h"


// Defines & Macros

// Types

// Local functions

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Data::Utilities;

bool HamJet::Protocols::HJProtocol::IsFastPacketPGN( PGNumber PGN )
{
    // We could use a switch here but we need multiple PGNs in the PGNumber enum with the same value:
    if (PGN == PGNValueDiagnostic)
    {
        return false;
    }
    if (PGN == PGNLevelDiagnostic)
    {
        return false;
    }
    if (PGN == PGNValueDiagnosticRange)
    {
        return true;
    }
    if (PGN == PGNLevelDiagnosticRange)
    {
        return true;
    }
    if (PGN == PGNTextDiagnostic)
    {
        return true;
    }
    if (PGN == PGNApplicationVersion)
    {
        return false;
    }
    if (PGN == PGNBootloaderVersion)
    {
        return false;
    }
    if (PGN == PGNPackageVersion)
    {
        return false;
    }
    if (PGN == PGNPoolCounters)
    {
        return false;
    }
    if (PGN == PGNPortCounters)
    {
        return false;
    }
    if (PGN == PGNApplicationVersionExtended)
    {
        return false;
    }
    if (PGN == PGNBootloaderVersionExtended)
    {
        return false;
    }
    if (PGN == PGNPackageVersionExtended)
    {
        return false;
    }
    if (PGN == PGNCANTermination)
    {
        return false;
    }
    if (PGN == PGNReformatNVFileSystem)
    {
        return false;
    }
    if (PGN == PGNNVEraseDirectory)
    {
        return false;
    }
    if (PGN == PGNHWVCommandBlock)
    {
        return false;
    }
    if (PGN == PGNHWVDataBlock)
    {
        return false;
    }
    if (PGN == PGNBootMessage)
    {
        return false;
    }
    if (PGN == PGNLabel)
    {
        return true;
    }
    if (PGN == PGNNVFile)
    {
        return true;
    }
    if (PGN == PGNHWVCommand)
    {
        return true;
    }
    if (PGN == PGNHWVData)
    {
        return true;
    }
    // default:
    return false;
}

//////////////////////////////////////////////////////////////////////////////
//  A simple Diagnostic that only reports the immediate value and it's status.
//  NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd0
//////////////////////////////////////////////////////////////////////////////

HJProtocol::ValueDiagnostic::ValueDiagnostic(HamJet::Types::HJTypes::DiagnosticCode diagnostic, uint32_t reading, HamJet::Types::HJTypes::FailureCode failure, HamJet::Types::HJTypes::DiagnosticInstance instance)
{
    Diagnostic = diagnostic;
    Reading = reading;
    Failure = failure;
    Instance = instance;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::ValueDiagnostic::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Diagnostic, packer );
        HamJet::Types::PackInto<uint32_t, 32>( Reading, packer );
        HamJet::Types::PackInto( Failure, packer );
        //
        // Extension. 2022-EHXGlassBridge extension
        HamJet::Types::PackInto( Instance, packer );
        static_assert( ( 56 % 8 ) == 0, "ValueDiagnostic: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::ValueDiagnostic::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 7 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Diagnostic = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DiagnosticCode>( unpacker );
    Reading = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Failure = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::FailureCode>( unpacker );
    if ( bufferLength < 7 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. 2022-EHXGlassBridge extension
    //
    Instance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DiagnosticInstance>( unpacker );
    return true;
}
///
/// ParameterPairs for ValueDiagnostic Complex Requests and/or Commands
///
void HJProtocol::ValueDiagnosticParameterPairs::ApplyRelevantFieldsToParameterGroup( ValueDiagnostic& parameterGroup ) const
{
    if ( Diagnostic.IsRelevant() )
    {
        parameterGroup.Diagnostic = Diagnostic.GetValue();
    }
    if ( Instance.IsRelevant() )
    {
        parameterGroup.Instance = Instance.GetValue();
    }
}

void HJProtocol::ValueDiagnosticParameterPairs::Clear()
{
    Diagnostic = {};
    Instance = {};
}

HamJet::RTE::Collections::Blob* HJProtocol::ValueDiagnosticParameterPairs::Pack()
{
    _number = 0;
    Packer packer( _data, sizeof(_data) );
    if ( Diagnostic.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Diagnostic )::FieldNumber, packer );
        HamJet::Types::PackInto( Diagnostic, packer );
        packer.SkipToBoundary();
        _number++;
    }
    if ( Instance.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Instance )::FieldNumber, packer );
        HamJet::Types::PackInto( Instance, packer );
        packer.SkipToBoundary();
        _number++;
    }
    _blob.Set( _data, packer.Size() );
    return &_blob;
}

void HJProtocol::ValueDiagnosticParameterPairs::Unpack( uint32_t numParamPairs )
{
    Unpacker unpacker( _blob.Data(), _blob.Count() );
    _number = 0;
    for (uint32_t i = 0; ( ( i < numParamPairs )  && ( unpacker.Remaining() > 0 ) ); i++)
    {
        const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
        switch ( fieldNumber )
        {
            case decltype( Diagnostic )::FieldNumber:
                Diagnostic = HamJet::Types::UnpackFrom<decltype( Diagnostic )>( unpacker );
                break;
            case decltype( Instance )::FieldNumber:
                Instance = HamJet::Types::UnpackFrom<decltype( Instance )>( unpacker );
                break;
            default:
                // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                i = numParamPairs;
                break;
        }
        unpacker.SkipToBoundary();
        _number++;
    }
}


bool HJProtocol::ValueDiagnostic::operator==( const HJProtocol::ValueDiagnostic& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Diagnostic == other.Diagnostic);
    isEqual = isEqual && (this->Reading == other.Reading);
    isEqual = isEqual && (this->Failure == other.Failure);
    isEqual = isEqual && (this->Instance == other.Instance);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A Diagnostic that reports a measured value and it's status.
//  NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffd1
//////////////////////////////////////////////////////////////////////////////

HJProtocol::LevelDiagnostic::LevelDiagnostic(HamJet::Types::HJTypes::DiagnosticCode diagnostic, uint16_t reading, uint16_t average, HamJet::Types::HJTypes::FailureCode failure, HamJet::Types::HJTypes::DiagnosticInstance instance)
{
    Diagnostic = diagnostic;
    Reading = reading;
    Average = average;
    Failure = failure;
    Instance = instance;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::LevelDiagnostic::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Diagnostic, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Reading, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Average, packer );
        HamJet::Types::PackInto( Failure, packer );
        //
        // Extension. 2022-EHXGlassBridge extension
        HamJet::Types::PackInto( Instance, packer );
        static_assert( ( 56 % 8 ) == 0, "LevelDiagnostic: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::LevelDiagnostic::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 7 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Diagnostic = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DiagnosticCode>( unpacker );
    Reading = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Average = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Failure = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::FailureCode>( unpacker );
    if ( bufferLength < 7 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. 2022-EHXGlassBridge extension
    //
    Instance = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DiagnosticInstance>( unpacker );
    return true;
}
///
/// ParameterPairs for LevelDiagnostic Complex Requests and/or Commands
///
void HJProtocol::LevelDiagnosticParameterPairs::ApplyRelevantFieldsToParameterGroup( LevelDiagnostic& parameterGroup ) const
{
    if ( Diagnostic.IsRelevant() )
    {
        parameterGroup.Diagnostic = Diagnostic.GetValue();
    }
    if ( Instance.IsRelevant() )
    {
        parameterGroup.Instance = Instance.GetValue();
    }
}

void HJProtocol::LevelDiagnosticParameterPairs::Clear()
{
    Diagnostic = {};
    Instance = {};
}

HamJet::RTE::Collections::Blob* HJProtocol::LevelDiagnosticParameterPairs::Pack()
{
    _number = 0;
    Packer packer( _data, sizeof(_data) );
    if ( Diagnostic.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Diagnostic )::FieldNumber, packer );
        HamJet::Types::PackInto( Diagnostic, packer );
        packer.SkipToBoundary();
        _number++;
    }
    if ( Instance.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Instance )::FieldNumber, packer );
        HamJet::Types::PackInto( Instance, packer );
        packer.SkipToBoundary();
        _number++;
    }
    _blob.Set( _data, packer.Size() );
    return &_blob;
}

void HJProtocol::LevelDiagnosticParameterPairs::Unpack( uint32_t numParamPairs )
{
    Unpacker unpacker( _blob.Data(), _blob.Count() );
    _number = 0;
    for (uint32_t i = 0; ( ( i < numParamPairs )  && ( unpacker.Remaining() > 0 ) ); i++)
    {
        const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
        switch ( fieldNumber )
        {
            case decltype( Diagnostic )::FieldNumber:
                Diagnostic = HamJet::Types::UnpackFrom<decltype( Diagnostic )>( unpacker );
                break;
            case decltype( Instance )::FieldNumber:
                Instance = HamJet::Types::UnpackFrom<decltype( Instance )>( unpacker );
                break;
            default:
                // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                i = numParamPairs;
                break;
        }
        unpacker.SkipToBoundary();
        _number++;
    }
}


bool HJProtocol::LevelDiagnostic::operator==( const HJProtocol::LevelDiagnostic& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Diagnostic == other.Diagnostic);
    isEqual = isEqual && (this->Reading == other.Reading);
    isEqual = isEqual && (this->Average == other.Average);
    isEqual = isEqual && (this->Failure == other.Failure);
    isEqual = isEqual && (this->Instance == other.Instance);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A Diagnostic that reports the range of a simple value.: 0x1ffd0
//////////////////////////////////////////////////////////////////////////////

HJProtocol::ValueDiagnosticRange::ValueDiagnosticRange(HamJet::Types::HJTypes::DiagnosticCode diagnostic, uint32_t reading, uint16_t count, uint32_t maximum, uint32_t average, uint32_t minimum, uint32_t standarddeviation, uint16_t failurecount)
{
    Diagnostic = diagnostic;
    Reading = reading;
    Count = count;
    Maximum = maximum;
    Average = average;
    Minimum = minimum;
    StandardDeviation = standarddeviation;
    FailureCount = failurecount;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::ValueDiagnosticRange::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Diagnostic, packer );
        HamJet::Types::PackInto<uint32_t, 32>( Reading, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Count, packer );
        HamJet::Types::PackInto<uint32_t, 32>( Maximum, packer );
        HamJet::Types::PackInto<uint32_t, 32>( Average, packer );
        HamJet::Types::PackInto<uint32_t, 32>( Minimum, packer );
        HamJet::Types::PackInto<uint32_t, 32>( StandardDeviation, packer );
        HamJet::Types::PackInto<uint16_t, 16>( FailureCount, packer );
        static_assert( ( 208 % 8 ) == 0, "ValueDiagnosticRange: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::ValueDiagnosticRange::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 26 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Diagnostic = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DiagnosticCode>( unpacker );
    Reading = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Count = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Maximum = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Average = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    Minimum = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    StandardDeviation = HamJet::Types::UnpackFrom<uint32_t, 32>( unpacker );
    FailureCount = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}
///
/// ParameterPairs for ValueDiagnosticRange Complex Requests and/or Commands
///
void HJProtocol::ValueDiagnosticRangeParameterPairs::ApplyRelevantFieldsToParameterGroup( ValueDiagnosticRange& parameterGroup ) const
{
    if ( Diagnostic.IsRelevant() )
    {
        parameterGroup.Diagnostic = Diagnostic.GetValue();
    }
}

void HJProtocol::ValueDiagnosticRangeParameterPairs::Clear()
{
    Diagnostic = {};
}

HamJet::RTE::Collections::Blob* HJProtocol::ValueDiagnosticRangeParameterPairs::Pack()
{
    _number = 0;
    Packer packer( _data, sizeof(_data) );
    if ( Diagnostic.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Diagnostic )::FieldNumber, packer );
        HamJet::Types::PackInto( Diagnostic, packer );
        packer.SkipToBoundary();
        _number++;
    }
    _blob.Set( _data, packer.Size() );
    return &_blob;
}

void HJProtocol::ValueDiagnosticRangeParameterPairs::Unpack( uint32_t numParamPairs )
{
    Unpacker unpacker( _blob.Data(), _blob.Count() );
    _number = 0;
    for (uint32_t i = 0; ( ( i < numParamPairs )  && ( unpacker.Remaining() > 0 ) ); i++)
    {
        const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
        switch ( fieldNumber )
        {
            case decltype( Diagnostic )::FieldNumber:
                Diagnostic = HamJet::Types::UnpackFrom<decltype( Diagnostic )>( unpacker );
                break;
            default:
                // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                i = numParamPairs;
                break;
        }
        unpacker.SkipToBoundary();
        _number++;
    }
}


bool HJProtocol::ValueDiagnosticRange::operator==( const HJProtocol::ValueDiagnosticRange& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Diagnostic == other.Diagnostic);
    isEqual = isEqual && (this->Reading == other.Reading);
    isEqual = isEqual && (this->Count == other.Count);
    isEqual = isEqual && (this->Maximum == other.Maximum);
    isEqual = isEqual && (this->Average == other.Average);
    isEqual = isEqual && (this->Minimum == other.Minimum);
    isEqual = isEqual && (this->StandardDeviation == other.StandardDeviation);
    isEqual = isEqual && (this->FailureCount == other.FailureCount);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A Diagnostic that reports the range of a measured value.: 0x1ffd1
//////////////////////////////////////////////////////////////////////////////

HJProtocol::LevelDiagnosticRange::LevelDiagnosticRange(HamJet::Types::HJTypes::DiagnosticCode diagnostic, uint16_t reading, uint16_t count, uint16_t maximum, uint16_t average, uint16_t minimum, uint16_t standarddeviation, uint16_t failurecount)
{
    Diagnostic = diagnostic;
    Reading = reading;
    Count = count;
    Maximum = maximum;
    Average = average;
    Minimum = minimum;
    StandardDeviation = standarddeviation;
    FailureCount = failurecount;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::LevelDiagnosticRange::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Diagnostic, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Reading, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Count, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Maximum, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Average, packer );
        HamJet::Types::PackInto<uint16_t, 16>( Minimum, packer );
        HamJet::Types::PackInto<uint16_t, 16>( StandardDeviation, packer );
        HamJet::Types::PackInto<uint16_t, 16>( FailureCount, packer );
        static_assert( ( 128 % 8 ) == 0, "LevelDiagnosticRange: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::LevelDiagnosticRange::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 16 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Diagnostic = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DiagnosticCode>( unpacker );
    Reading = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Count = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Maximum = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Average = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Minimum = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    StandardDeviation = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    FailureCount = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    return true;
}
///
/// ParameterPairs for LevelDiagnosticRange Complex Requests and/or Commands
///
void HJProtocol::LevelDiagnosticRangeParameterPairs::ApplyRelevantFieldsToParameterGroup( LevelDiagnosticRange& parameterGroup ) const
{
    if ( Diagnostic.IsRelevant() )
    {
        parameterGroup.Diagnostic = Diagnostic.GetValue();
    }
}

void HJProtocol::LevelDiagnosticRangeParameterPairs::Clear()
{
    Diagnostic = {};
}

HamJet::RTE::Collections::Blob* HJProtocol::LevelDiagnosticRangeParameterPairs::Pack()
{
    _number = 0;
    Packer packer( _data, sizeof(_data) );
    if ( Diagnostic.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Diagnostic )::FieldNumber, packer );
        HamJet::Types::PackInto( Diagnostic, packer );
        packer.SkipToBoundary();
        _number++;
    }
    _blob.Set( _data, packer.Size() );
    return &_blob;
}

void HJProtocol::LevelDiagnosticRangeParameterPairs::Unpack( uint32_t numParamPairs )
{
    Unpacker unpacker( _blob.Data(), _blob.Count() );
    _number = 0;
    for (uint32_t i = 0; ( ( i < numParamPairs )  && ( unpacker.Remaining() > 0 ) ); i++)
    {
        const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
        switch ( fieldNumber )
        {
            case decltype( Diagnostic )::FieldNumber:
                Diagnostic = HamJet::Types::UnpackFrom<decltype( Diagnostic )>( unpacker );
                break;
            default:
                // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                i = numParamPairs;
                break;
        }
        unpacker.SkipToBoundary();
        _number++;
    }
}


bool HJProtocol::LevelDiagnosticRange::operator==( const HJProtocol::LevelDiagnosticRange& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Diagnostic == other.Diagnostic);
    isEqual = isEqual && (this->Reading == other.Reading);
    isEqual = isEqual && (this->Count == other.Count);
    isEqual = isEqual && (this->Maximum == other.Maximum);
    isEqual = isEqual && (this->Average == other.Average);
    isEqual = isEqual && (this->Minimum == other.Minimum);
    isEqual = isEqual && (this->StandardDeviation == other.StandardDeviation);
    isEqual = isEqual && (this->FailureCount == other.FailureCount);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A Diagnostic that reports a null terminated UTF-8 string.: 0x1ffd2
//////////////////////////////////////////////////////////////////////////////

HJProtocol::TextDiagnostic::TextDiagnostic(HamJet::Types::HJTypes::DiagnosticCode diagnostic, HamJet::Types::HJTypes::FailureCode failure, HamJet::RTE::Collections::Blob* text)
{
    Diagnostic = diagnostic;
    Failure = failure;
    if ( text != nullptr )
    {
        Text.Set( text->WritableData(), text->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::TextDiagnostic::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Diagnostic, packer );
        HamJet::Types::PackInto( Failure, packer );
        if ( !Text.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Text.Count(); i++ )
            {
                packer.Add( Text.Byte(i), 8 );
            }
        }
        // 4 bit fill
        packer.Add( 0xFFFFFFFFuL, 4 );
        static_assert( ( 24 % 8 ) == 0, "TextDiagnostic: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::TextDiagnostic::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 3 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Diagnostic = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DiagnosticCode>( unpacker );
    Failure = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::FailureCode>( unpacker );
    if ( !Text.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Text.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Text.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Text.Truncate( count );
    }
    else
    {
        Text.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
///
/// ParameterPairs for TextDiagnostic Complex Requests and/or Commands
///
void HJProtocol::TextDiagnosticParameterPairs::ApplyRelevantFieldsToParameterGroup( TextDiagnostic& parameterGroup ) const
{
    if ( Diagnostic.IsRelevant() )
    {
        parameterGroup.Diagnostic = Diagnostic.GetValue();
    }
}

void HJProtocol::TextDiagnosticParameterPairs::Clear()
{
    Diagnostic = {};
}

HamJet::RTE::Collections::Blob* HJProtocol::TextDiagnosticParameterPairs::Pack()
{
    _number = 0;
    Packer packer( _data, sizeof(_data) );
    if ( Diagnostic.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Diagnostic )::FieldNumber, packer );
        HamJet::Types::PackInto( Diagnostic, packer );
        packer.SkipToBoundary();
        _number++;
    }
    _blob.Set( _data, packer.Size() );
    return &_blob;
}

void HJProtocol::TextDiagnosticParameterPairs::Unpack( uint32_t numParamPairs )
{
    Unpacker unpacker( _blob.Data(), _blob.Count() );
    _number = 0;
    for (uint32_t i = 0; ( ( i < numParamPairs )  && ( unpacker.Remaining() > 0 ) ); i++)
    {
        const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
        switch ( fieldNumber )
        {
            case decltype( Diagnostic )::FieldNumber:
                Diagnostic = HamJet::Types::UnpackFrom<decltype( Diagnostic )>( unpacker );
                break;
            default:
                // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                i = numParamPairs;
                break;
        }
        unpacker.SkipToBoundary();
        _number++;
    }
}


bool HJProtocol::TextDiagnostic::operator==( const HJProtocol::TextDiagnostic& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Diagnostic == other.Diagnostic);
    isEqual = isEqual && (this->Failure == other.Failure);
    isEqual = isEqual && this->Text.Count() == other.Text.Count();
    isEqual = isEqual && ( memcmp( this->Text.Data(), other.Text.Data(), this->Text.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Application Software Version information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - so that the same packing could also be
//  used in the Bootloader - tho' that would require a change to the Bootloader...
//  BUT if I had my time over, I would actually make this the same as the Bootloader.
//  I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
//  Hence, the addition of 'Application Version Extended'.: 0xfff0
//////////////////////////////////////////////////////////////////////////////

HJProtocol::ApplicationVersion::ApplicationVersion(uint8_t major, uint16_t minor, uint32_t build, HamJet::Types::HJTypes::VersionStage stage, HamJet::Types::HJTypes::PatchNumberShort patchnumber)
{
    Major = major;
    Minor = minor;
    Build = build;
    Stage = stage;
    PatchNumber = patchnumber;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::ApplicationVersion::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 4>( Major, packer );
        HamJet::Types::PackInto<uint16_t, 12>( Minor, packer );
        HamJet::Types::PackInto<uint32_t, 24>( Build, packer );
        HamJet::Types::PackInto( Stage, packer );
        HamJet::Types::PackInto( PatchNumber, packer );
        static_assert( ( 48 % 8 ) == 0, "ApplicationVersion: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::ApplicationVersion::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Major = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
    Minor = HamJet::Types::UnpackFrom<uint16_t, 12>( unpacker );
    Build = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    Stage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VersionStage>( unpacker );
    PatchNumber = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PatchNumberShort>( unpacker );
    return true;
}
bool HJProtocol::ApplicationVersion::operator==( const HJProtocol::ApplicationVersion& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Major == other.Major);
    isEqual = isEqual && (this->Minor == other.Minor);
    isEqual = isEqual && (this->Build == other.Build);
    isEqual = isEqual && (this->Stage == other.Stage);
    isEqual = isEqual && (this->PatchNumber == other.PatchNumber);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Bootloader Software Version information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - so that the same packing could also be
//  used in the Bootloader - tho' that would require a change to the Bootloader...
//  BUT if I had my time over, I would actually make this the same as the Bootloader.
//  I.E.-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
//  Hence, the addition of 'Bootloader Version Extended'.: 0xfff1
//////////////////////////////////////////////////////////////////////////////

HJProtocol::BootloaderVersion::BootloaderVersion(uint8_t major, uint16_t minor, uint32_t build, HamJet::Types::HJTypes::VersionStage stage, HamJet::Types::HJTypes::PatchNumberShort patchnumber)
{
    Major = major;
    Minor = minor;
    Build = build;
    Stage = stage;
    PatchNumber = patchnumber;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::BootloaderVersion::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 4>( Major, packer );
        HamJet::Types::PackInto<uint16_t, 12>( Minor, packer );
        HamJet::Types::PackInto<uint32_t, 24>( Build, packer );
        HamJet::Types::PackInto( Stage, packer );
        HamJet::Types::PackInto( PatchNumber, packer );
        static_assert( ( 48 % 8 ) == 0, "BootloaderVersion: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::BootloaderVersion::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Major = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
    Minor = HamJet::Types::UnpackFrom<uint16_t, 12>( unpacker );
    Build = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    Stage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VersionStage>( unpacker );
    PatchNumber = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PatchNumberShort>( unpacker );
    return true;
}
bool HJProtocol::BootloaderVersion::operator==( const HJProtocol::BootloaderVersion& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Major == other.Major);
    isEqual = isEqual && (this->Minor == other.Minor);
    isEqual = isEqual && (this->Build == other.Build);
    isEqual = isEqual && (this->Stage == other.Stage);
    isEqual = isEqual && (this->PatchNumber == other.PatchNumber);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Application Software Package information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - so that the same packing could also be used
//  in the Bootloader - tho' that would require a change to the Bootloader...
//  BUT if I had my time over, I would make this the same as the Bootloader.
//  I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
//  Hence, the addition of 'Package Version Extended'.: 0xfff2
//////////////////////////////////////////////////////////////////////////////

HJProtocol::PackageVersion::PackageVersion(uint16_t set, uint32_t build, HamJet::Types::HJTypes::VersionStage stage, HamJet::Types::HJTypes::PatchNumberShort patchnumber)
{
    Set = set;
    Build = build;
    Stage = stage;
    PatchNumber = patchnumber;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::PackageVersion::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint16_t, 16>( Set, packer );
        HamJet::Types::PackInto<uint32_t, 24>( Build, packer );
        HamJet::Types::PackInto( Stage, packer );
        HamJet::Types::PackInto( PatchNumber, packer );
        static_assert( ( 48 % 8 ) == 0, "PackageVersion: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::PackageVersion::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Set = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Build = HamJet::Types::UnpackFrom<uint32_t, 24>( unpacker );
    Stage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VersionStage>( unpacker );
    PatchNumber = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PatchNumberShort>( unpacker );
    return true;
}
bool HJProtocol::PackageVersion::operator==( const HJProtocol::PackageVersion& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Set == other.Set);
    isEqual = isEqual && (this->Build == other.Build);
    isEqual = isEqual && (this->Stage == other.Stage);
    isEqual = isEqual && (this->PatchNumber == other.PatchNumber);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xfff3
//////////////////////////////////////////////////////////////////////////////

HJProtocol::PoolCounters::PoolCounters(uint8_t rxcanframepoolmaxclaimed, uint16_t rxcanframepoolrejectedclaims, uint8_t txcanframepoolmaxclaimed, uint16_t txcanframepoolrejectedclaims, uint8_t pdupoolmaxclaimed, uint16_t pdupoolrejectedclaims)
{
    RXCANFramePoolMaxClaimed = rxcanframepoolmaxclaimed;
    RXCANFramePoolRejectedClaims = rxcanframepoolrejectedclaims;
    TXCANFramePoolMaxClaimed = txcanframepoolmaxclaimed;
    TXCANFramePoolRejectedClaims = txcanframepoolrejectedclaims;
    PDUPoolMaxClaimed = pdupoolmaxclaimed;
    PDUPoolRejectedClaims = pdupoolrejectedclaims;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::PoolCounters::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 5>( RXCANFramePoolMaxClaimed, packer );
        HamJet::Types::PackInto<uint16_t, 15>( RXCANFramePoolRejectedClaims, packer );
        HamJet::Types::PackInto<uint8_t, 5>( TXCANFramePoolMaxClaimed, packer );
        HamJet::Types::PackInto<uint16_t, 15>( TXCANFramePoolRejectedClaims, packer );
        HamJet::Types::PackInto<uint8_t, 7>( PDUPoolMaxClaimed, packer );
        HamJet::Types::PackInto<uint16_t, 16>( PDUPoolRejectedClaims, packer );
        // 1 bit fill
        packer.Add( 0xFFFFFFFFuL, 1 );
        static_assert( ( 64 % 8 ) == 0, "PoolCounters: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::PoolCounters::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    RXCANFramePoolMaxClaimed = HamJet::Types::UnpackFrom<uint8_t, 5>( unpacker );
    RXCANFramePoolRejectedClaims = HamJet::Types::UnpackFrom<uint16_t, 15>( unpacker );
    TXCANFramePoolMaxClaimed = HamJet::Types::UnpackFrom<uint8_t, 5>( unpacker );
    TXCANFramePoolRejectedClaims = HamJet::Types::UnpackFrom<uint16_t, 15>( unpacker );
    PDUPoolMaxClaimed = HamJet::Types::UnpackFrom<uint8_t, 7>( unpacker );
    PDUPoolRejectedClaims = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    return true;
}
bool HJProtocol::PoolCounters::operator==( const HJProtocol::PoolCounters& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->RXCANFramePoolMaxClaimed == other.RXCANFramePoolMaxClaimed);
    isEqual = isEqual && (this->RXCANFramePoolRejectedClaims == other.RXCANFramePoolRejectedClaims);
    isEqual = isEqual && (this->TXCANFramePoolMaxClaimed == other.TXCANFramePoolMaxClaimed);
    isEqual = isEqual && (this->TXCANFramePoolRejectedClaims == other.TXCANFramePoolRejectedClaims);
    isEqual = isEqual && (this->PDUPoolMaxClaimed == other.PDUPoolMaxClaimed);
    isEqual = isEqual && (this->PDUPoolRejectedClaims == other.PDUPoolRejectedClaims);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xfff4
//////////////////////////////////////////////////////////////////////////////

HJProtocol::PortCounters::PortCounters(uint8_t portid, uint32_t fetched, uint32_t sent, uint16_t unsent, uint16_t unfetched)
{
    PortID = portid;
    Fetched = fetched;
    Sent = sent;
    Unsent = unsent;
    Unfetched = unfetched;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::PortCounters::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 4>( PortID, packer );
        HamJet::Types::PackInto<uint32_t, 20>( Fetched, packer );
        HamJet::Types::PackInto<uint32_t, 20>( Sent, packer );
        HamJet::Types::PackInto<uint16_t, 10>( Unsent, packer );
        HamJet::Types::PackInto<uint16_t, 10>( Unfetched, packer );
        static_assert( ( 64 % 8 ) == 0, "PortCounters: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::PortCounters::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    PortID = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
    Fetched = HamJet::Types::UnpackFrom<uint32_t, 20>( unpacker );
    Sent = HamJet::Types::UnpackFrom<uint32_t, 20>( unpacker );
    Unsent = HamJet::Types::UnpackFrom<uint16_t, 10>( unpacker );
    Unfetched = HamJet::Types::UnpackFrom<uint16_t, 10>( unpacker );
    return true;
}
bool HJProtocol::PortCounters::operator==( const HJProtocol::PortCounters& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->PortID == other.PortID);
    isEqual = isEqual && (this->Fetched == other.Fetched);
    isEqual = isEqual && (this->Sent == other.Sent);
    isEqual = isEqual && (this->Unsent == other.Unsent);
    isEqual = isEqual && (this->Unfetched == other.Unfetched);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Application Software Version information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
//  Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
//  This is intended to replace 'Application Version' (which will be deprecated) and provide an extended 'Patch' range as well as
//  limits that line up with the Bootloader's Software Version message limits.: 0xfff5
//////////////////////////////////////////////////////////////////////////////

HJProtocol::ApplicationVersionExtended::ApplicationVersionExtended(uint8_t major, uint16_t minor, HamJet::Types::HJTypes::PatchNumber patch, uint32_t build, HamJet::Types::HJTypes::VersionStage stage)
{
    Major = major;
    Minor = minor;
    Patch = patch;
    Build = build;
    Stage = stage;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::ApplicationVersionExtended::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 6>( Major, packer );
        HamJet::Types::PackInto<uint16_t, 10>( Minor, packer );
        HamJet::Types::PackInto( Patch, packer );
        HamJet::Types::PackInto<uint32_t, 20>( Build, packer );
        HamJet::Types::PackInto( Stage, packer );
        static_assert( ( 48 % 8 ) == 0, "ApplicationVersionExtended: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::ApplicationVersionExtended::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Major = HamJet::Types::UnpackFrom<uint8_t, 6>( unpacker );
    Minor = HamJet::Types::UnpackFrom<uint16_t, 10>( unpacker );
    Patch = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PatchNumber>( unpacker );
    Build = HamJet::Types::UnpackFrom<uint32_t, 20>( unpacker );
    Stage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VersionStage>( unpacker );
    return true;
}
bool HJProtocol::ApplicationVersionExtended::operator==( const HJProtocol::ApplicationVersionExtended& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Major == other.Major);
    isEqual = isEqual && (this->Minor == other.Minor);
    isEqual = isEqual && (this->Patch == other.Patch);
    isEqual = isEqual && (this->Build == other.Build);
    isEqual = isEqual && (this->Stage == other.Stage);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Bootloader Software Version information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - like the Bootloader - but not exactly identical.
//  Bootloader is:-  Major :8;  Minor :8;  Patch :8;  Build :20;  Stage :4
//  This is intended to replace 'Bootloader Version' (which will be deprecated) and provide an extended 'Patch' range as well as
//  limits that line up with the Bootloader's Software Version message limits.: 0xfff6
//////////////////////////////////////////////////////////////////////////////

HJProtocol::BootloaderVersionExtended::BootloaderVersionExtended(uint8_t major, uint16_t minor, HamJet::Types::HJTypes::PatchNumber patch, uint32_t build, HamJet::Types::HJTypes::VersionStage stage)
{
    Major = major;
    Minor = minor;
    Patch = patch;
    Build = build;
    Stage = stage;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::BootloaderVersionExtended::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 6>( Major, packer );
        HamJet::Types::PackInto<uint16_t, 10>( Minor, packer );
        HamJet::Types::PackInto( Patch, packer );
        HamJet::Types::PackInto<uint32_t, 20>( Build, packer );
        HamJet::Types::PackInto( Stage, packer );
        static_assert( ( 48 % 8 ) == 0, "BootloaderVersionExtended: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::BootloaderVersionExtended::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Major = HamJet::Types::UnpackFrom<uint8_t, 6>( unpacker );
    Minor = HamJet::Types::UnpackFrom<uint16_t, 10>( unpacker );
    Patch = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PatchNumber>( unpacker );
    Build = HamJet::Types::UnpackFrom<uint32_t, 20>( unpacker );
    Stage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VersionStage>( unpacker );
    return true;
}
bool HJProtocol::BootloaderVersionExtended::operator==( const HJProtocol::BootloaderVersionExtended& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Major == other.Major);
    isEqual = isEqual && (this->Minor == other.Minor);
    isEqual = isEqual && (this->Patch == other.Patch);
    isEqual = isEqual && (this->Build == other.Build);
    isEqual = isEqual && (this->Stage == other.Stage);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Application Software Package information. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).
//  This is actually packed into 6 bytes - and exactly the same as the Bootloader.
//  I.E.-  Set :16;  Build :20;  Stage :4;  Patch :8
//  This is intended to replace 'Package Version' (which will be deprecated) and provide an extended 'Patch' range as well as
//  limits that line up with the Bootloader Package Version message limits.: 0xfff7
//////////////////////////////////////////////////////////////////////////////

HJProtocol::PackageVersionExtended::PackageVersionExtended(uint16_t set, uint32_t build, HamJet::Types::HJTypes::VersionStage stage, HamJet::Types::HJTypes::PatchNumber patch)
{
    Set = set;
    Build = build;
    Stage = stage;
    Patch = patch;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::PackageVersionExtended::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint16_t, 16>( Set, packer );
        HamJet::Types::PackInto<uint32_t, 20>( Build, packer );
        HamJet::Types::PackInto( Stage, packer );
        HamJet::Types::PackInto( Patch, packer );
        static_assert( ( 48 % 8 ) == 0, "PackageVersionExtended: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::PackageVersionExtended::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Set = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    Build = HamJet::Types::UnpackFrom<uint32_t, 20>( unpacker );
    Stage = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::VersionStage>( unpacker );
    Patch = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::PatchNumber>( unpacker );
    return true;
}
bool HJProtocol::PackageVersionExtended::operator==( const HJProtocol::PackageVersionExtended& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Set == other.Set);
    isEqual = isEqual && (this->Build == other.Build);
    isEqual = isEqual && (this->Stage == other.Stage);
    isEqual = isEqual && (this->Patch == other.Patch);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Message used to set or query CAN Termination state. This must be restricted to 7 bytes
//  as it may need to be sent to a specific address (which uses up a byte).: 0xfff8
//////////////////////////////////////////////////////////////////////////////

HJProtocol::CANTermination::CANTermination(uint16_t key, bool setstate, HamJet::Types::HJTypes::Discrete state)
{
    Key = key;
    SetState = setstate;
    State = state;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::CANTermination::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint16_t, 16>( Key, packer );
        HamJet::Types::PackInto<bool, 1>( SetState, packer );
        HamJet::Types::PackInto( State, packer );
        // 5 bit fill
        packer.Add( 0xFFFFFFFFuL, 5 );
        static_assert( ( 24 % 8 ) == 0, "CANTermination: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::CANTermination::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 3 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Key = HamJet::Types::UnpackFrom<uint16_t, 16>( unpacker );
    SetState = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    State = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::Discrete>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    return true;
}
bool HJProtocol::CANTermination::operator==( const HJProtocol::CANTermination& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Key == other.Key);
    isEqual = isEqual && (this->SetState == other.SetState);
    isEqual = isEqual && (this->State == other.State);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used by external Tools to reformat the NV File System.
//  The Node must be "Stopped", "Non-Participating", or in an equivalent application defined safe state for this to work.
//  AVX3 performs the reformat based on handling a Request, but sends an Ack rather than the requested PG.
//  Other HJ Node Apps (possibly also future versions of AVX3), perform the reformat based on handling a Command.
//  Direct transmission of this PG (not as a Request or Command) has no effect for any implementations.
//  Requests/Commands for this PG must always be addressed to a specific Node on a Network, broadcast will be ignored (not even a NACK).: 0xfff9
//////////////////////////////////////////////////////////////////////////////


/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::ReformatNVFileSystem::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        static_assert( ( 0 % 8 ) == 0, "ReformatNVFileSystem: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::ReformatNVFileSystem::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    Unpacker unpacker(pbuffer, bufferLength);

    return true;
}
///
/// ParameterPairs for ReformatNVFileSystem Complex Requests and/or Commands
///
void HJProtocol::ReformatNVFileSystemParameterPairs::ApplyRelevantFieldsToParameterGroup( ReformatNVFileSystem& parameterGroup ) const
{
}

void HJProtocol::ReformatNVFileSystemParameterPairs::Clear()
{
}

HamJet::RTE::Collections::Blob* HJProtocol::ReformatNVFileSystemParameterPairs::Pack()
{
    _number = 0;
    return &_blob;
}

void HJProtocol::ReformatNVFileSystemParameterPairs::Unpack( uint32_t numParamPairs )
{
}


bool HJProtocol::ReformatNVFileSystem::operator==( const HJProtocol::ReformatNVFileSystem& other ) const
{
    bool isEqual = true;
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Used by external Tools to erase a directory from the NV File System.
//  Only used by Command so always addressed to a specific Node on a Network,
//  and in AVX3 the Node must be 'Stopped' for this to work.: 0xfffa
//////////////////////////////////////////////////////////////////////////////

HJProtocol::NVEraseDirectory::NVEraseDirectory(HamJet::Types::HJTypes::DirectoryID directory)
{
    Directory = directory;
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::NVEraseDirectory::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Directory, packer );
        // 4 bit fill
        packer.Add( 0xFFFFFFFFuL, 4 );
        static_assert( ( 8 % 8 ) == 0, "NVEraseDirectory: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::NVEraseDirectory::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 1 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Directory = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DirectoryID>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
///
/// ParameterPairs for NVEraseDirectory Complex Requests and/or Commands
///
void HJProtocol::NVEraseDirectoryParameterPairs::ApplyRelevantFieldsToParameterGroup( NVEraseDirectory& parameterGroup ) const
{
    if ( Directory.IsRelevant() )
    {
        parameterGroup.Directory = Directory.GetValue();
    }
}

void HJProtocol::NVEraseDirectoryParameterPairs::Clear()
{
    Directory = {};
}

HamJet::RTE::Collections::Blob* HJProtocol::NVEraseDirectoryParameterPairs::Pack()
{
    _number = 0;
    Packer packer( _data, sizeof(_data) );
    if ( Directory.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Directory )::FieldNumber, packer );
        HamJet::Types::PackInto( Directory, packer );
        packer.SkipToBoundary();
        _number++;
    }
    _blob.Set( _data, packer.Size() );
    return &_blob;
}

void HJProtocol::NVEraseDirectoryParameterPairs::Unpack( uint32_t numParamPairs )
{
    Unpacker unpacker( _blob.Data(), _blob.Count() );
    _number = 0;
    for (uint32_t i = 0; ( ( i < numParamPairs )  && ( unpacker.Remaining() > 0 ) ); i++)
    {
        const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
        switch ( fieldNumber )
        {
            case decltype( Directory )::FieldNumber:
                Directory = HamJet::Types::UnpackFrom<decltype( Directory )>( unpacker );
                break;
            default:
                // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                i = numParamPairs;
                break;
        }
        unpacker.SkipToBoundary();
        _number++;
    }
}


bool HJProtocol::NVEraseDirectory::operator==( const HJProtocol::NVEraseDirectory& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Directory == other.Directory);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xfffc
//////////////////////////////////////////////////////////////////////////////

HJProtocol::HWVCommandBlock::HWVCommandBlock(HamJet::RTE::Collections::Blob* block)
{
    if ( block != nullptr )
    {
        Block.Set( block->WritableData(), block->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::HWVCommandBlock::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        if ( !Block.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Block.Count(); i++ )
            {
                packer.Add( Block.Byte(i), 8 );
            }
        }
        static_assert( ( 0 % 8 ) == 0, "HWVCommandBlock: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::HWVCommandBlock::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    Unpacker unpacker(pbuffer, bufferLength);

    if ( !Block.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Block.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Block.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Block.Truncate( count );
    }
    else
    {
        Block.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool HJProtocol::HWVCommandBlock::operator==( const HJProtocol::HWVCommandBlock& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && this->Block.Count() == other.Block.Count();
    isEqual = isEqual && ( memcmp( this->Block.Data(), other.Block.Data(), this->Block.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xfffd
//////////////////////////////////////////////////////////////////////////////

HJProtocol::HWVDataBlock::HWVDataBlock(HamJet::RTE::Collections::Blob* block)
{
    if ( block != nullptr )
    {
        Block.Set( block->WritableData(), block->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::HWVDataBlock::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        if ( !Block.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Block.Count(); i++ )
            {
                packer.Add( Block.Byte(i), 8 );
            }
        }
        static_assert( ( 0 % 8 ) == 0, "HWVDataBlock: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::HWVDataBlock::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    Unpacker unpacker(pbuffer, bufferLength);

    if ( !Block.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Block.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Block.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Block.Truncate( count );
    }
    else
    {
        Block.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool HJProtocol::HWVDataBlock::operator==( const HJProtocol::HWVDataBlock& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && this->Block.Count() == other.Block.Count();
    isEqual = isEqual && ( memcmp( this->Block.Data(), other.Block.Data(), this->Block.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Command sent to or response sent by the Bootloader, OR Reset-to-Boot
//  commands sent to the application.
//  All Bootloader commands are encapsulated within this one PGN in a "NMEA2000 Group
//  Function" style, where the first field identifies the sub-command.
//  The "Sequence" field is used only for the Start Write and Write sub-commands.
//  Additional data (0-6 bytes) may be attached in the "Data" field.: 0xffff
//////////////////////////////////////////////////////////////////////////////

HJProtocol::BootMessage::BootMessage(HamJet::Types::HJTypes::BootMessageID messageid, uint8_t sequence, HamJet::RTE::Collections::Blob* data)
{
    MessageID = messageid;
    Sequence = sequence;
    if ( data != nullptr )
    {
        Data.Set( data->WritableData(), data->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::BootMessage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( MessageID, packer );
        HamJet::Types::PackInto<uint8_t, 8>( Sequence, packer );
        if ( !Data.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Data.Count(); i++ )
            {
                packer.Add( Data.Byte(i), 8 );
            }
        }
        static_assert( ( 16 % 8 ) == 0, "BootMessage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::BootMessage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 2 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    MessageID = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::BootMessageID>( unpacker );
    Sequence = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    if ( !Data.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Data.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Data.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Data.Truncate( count );
    }
    else
    {
        Data.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool HJProtocol::BootMessage::operator==( const HJProtocol::BootMessage& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->MessageID == other.MessageID);
    isEqual = isEqual && (this->Sequence == other.Sequence);
    isEqual = isEqual && this->Data.Count() == other.Data.Count();
    isEqual = isEqual && ( memcmp( this->Data.Data(), other.Data.Data(), this->Data.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  A label that contains a null terminated Text string as a blob of bytes: 0x1fff0
//////////////////////////////////////////////////////////////////////////////

HJProtocol::Label::Label(HamJet::Types::HJTypes::LabelType labeltype, HamJet::RTE::Collections::Blob* text)
{
    LabelType = labeltype;
    if ( text != nullptr )
    {
        Text.Set( text->WritableData(), text->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::Label::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( LabelType, packer );
        if ( !Text.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Text.Count(); i++ )
            {
                packer.Add( Text.Byte(i), 8 );
            }
        }
        static_assert( ( 8 % 8 ) == 0, "Label: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::Label::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 1 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    LabelType = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::LabelType>( unpacker );
    if ( !Text.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Text.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Text.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Text.Truncate( count );
    }
    else
    {
        Text.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
///
/// ParameterPairs for Label Complex Requests and/or Commands
///
void HJProtocol::LabelParameterPairs::ApplyRelevantFieldsToParameterGroup( Label& parameterGroup ) const
{
    if ( LabelType.IsRelevant() )
    {
        parameterGroup.LabelType = LabelType.GetValue();
    }
}

void HJProtocol::LabelParameterPairs::Clear()
{
    LabelType = {};
}

HamJet::RTE::Collections::Blob* HJProtocol::LabelParameterPairs::Pack()
{
    _number = 0;
    Packer packer( _data, sizeof(_data) );
    if ( LabelType.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( LabelType )::FieldNumber, packer );
        HamJet::Types::PackInto( LabelType, packer );
        packer.SkipToBoundary();
        _number++;
    }
    _blob.Set( _data, packer.Size() );
    return &_blob;
}

void HJProtocol::LabelParameterPairs::Unpack( uint32_t numParamPairs )
{
    Unpacker unpacker( _blob.Data(), _blob.Count() );
    _number = 0;
    for (uint32_t i = 0; ( ( i < numParamPairs )  && ( unpacker.Remaining() > 0 ) ); i++)
    {
        const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
        switch ( fieldNumber )
        {
            case decltype( LabelType )::FieldNumber:
                LabelType = HamJet::Types::UnpackFrom<decltype( LabelType )>( unpacker );
                break;
            default:
                // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                i = numParamPairs;
                break;
        }
        unpacker.SkipToBoundary();
        _number++;
    }
}


bool HJProtocol::Label::operator==( const HJProtocol::Label& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->LabelType == other.LabelType);
    isEqual = isEqual && this->Text.Count() == other.Text.Count();
    isEqual = isEqual && ( memcmp( this->Text.Data(), other.Text.Data(), this->Text.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Provides read file access to a nodes NV file system.
//  Only used with Request so always addressed to a specific Node on a Network: 0x1fff1
//////////////////////////////////////////////////////////////////////////////

HJProtocol::NVFile::NVFile(HamJet::Types::HJTypes::DirectoryID directory, bool readnextfile, HamJet::Types::HJTypes::FileID file, HamJet::RTE::Collections::Blob* content)
{
    Directory = directory;
    ReadNextFile = readnextfile;
    File = file;
    if ( content != nullptr )
    {
        Content.Set( content->WritableData(), content->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::NVFile::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Directory, packer );
        HamJet::Types::PackInto<bool, 1>( ReadNextFile, packer );
        // 3 bit fill
        packer.Add( 0xFFFFFFFFuL, 3 );
        HamJet::Types::PackInto( File, packer );
        if ( !Content.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Content.Count(); i++ )
            {
                packer.Add( Content.Byte(i), 8 );
            }
        }
        static_assert( ( 40 % 8 ) == 0, "NVFile: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::NVFile::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 5 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    Directory = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::DirectoryID>( unpacker );
    ReadNextFile = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 3 bit fill
    unpacker.Skip(3);
    File = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::FileID>( unpacker );
    if ( !Content.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Content.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Content.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Content.Truncate( count );
    }
    else
    {
        Content.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
///
/// ParameterPairs for NVFile Complex Requests and/or Commands
///
void HJProtocol::NVFileParameterPairs::ApplyRelevantFieldsToParameterGroup( NVFile& parameterGroup ) const
{
    if ( Directory.IsRelevant() )
    {
        parameterGroup.Directory = Directory.GetValue();
    }
    if ( ReadNextFile.IsRelevant() )
    {
        parameterGroup.ReadNextFile = ReadNextFile.GetValue();
    }
    if ( File.IsRelevant() )
    {
        parameterGroup.File = File.GetValue();
    }
}

void HJProtocol::NVFileParameterPairs::Clear()
{
    Directory = {};
    ReadNextFile = {};
    File = {};
}

HamJet::RTE::Collections::Blob* HJProtocol::NVFileParameterPairs::Pack()
{
    _number = 0;
    Packer packer( _data, sizeof(_data) );
    if ( Directory.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( Directory )::FieldNumber, packer );
        HamJet::Types::PackInto( Directory, packer );
        packer.SkipToBoundary();
        _number++;
    }
    if ( ReadNextFile.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( ReadNextFile )::FieldNumber, packer );
        HamJet::Types::PackInto( ReadNextFile, packer );
        packer.SkipToBoundary();
        _number++;
    }
    if ( File.IsRelevant() )
    {
        HamJet::Types::PackUsingNativeWidth( decltype( File )::FieldNumber, packer );
        HamJet::Types::PackInto( File, packer );
        packer.SkipToBoundary();
        _number++;
    }
    _blob.Set( _data, packer.Size() );
    return &_blob;
}

void HJProtocol::NVFileParameterPairs::Unpack( uint32_t numParamPairs )
{
    Unpacker unpacker( _blob.Data(), _blob.Count() );
    _number = 0;
    for (uint32_t i = 0; ( ( i < numParamPairs )  && ( unpacker.Remaining() > 0 ) ); i++)
    {
        const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
        switch ( fieldNumber )
        {
            case decltype( Directory )::FieldNumber:
                Directory = HamJet::Types::UnpackFrom<decltype( Directory )>( unpacker );
                break;
            case decltype( ReadNextFile )::FieldNumber:
                ReadNextFile = HamJet::Types::UnpackFrom<decltype( ReadNextFile )>( unpacker );
                break;
            case decltype( File )::FieldNumber:
                File = HamJet::Types::UnpackFrom<decltype( File )>( unpacker );
                break;
            default:
                // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                i = numParamPairs;
                break;
        }
        unpacker.SkipToBoundary();
        _number++;
    }
}


bool HJProtocol::NVFile::operator==( const HJProtocol::NVFile& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Directory == other.Directory);
    isEqual = isEqual && (this->ReadNextFile == other.ReadNextFile);
    isEqual = isEqual && (this->File == other.File);
    isEqual = isEqual && this->Content.Count() == other.Content.Count();
    isEqual = isEqual && ( memcmp( this->Content.Data(), other.Content.Data(), this->Content.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Fast-Packet implementation of HWV Command Block @ 65532 [0xFFFC] (PGN = 0x1FFFC): 0x1fffc
//////////////////////////////////////////////////////////////////////////////

HJProtocol::HWVCommand::HWVCommand(HamJet::RTE::Collections::Blob* text)
{
    if ( text != nullptr )
    {
        Text.Set( text->WritableData(), text->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::HWVCommand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        if ( !Text.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Text.Count(); i++ )
            {
                packer.Add( Text.Byte(i), 8 );
            }
        }
        static_assert( ( 0 % 8 ) == 0, "HWVCommand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::HWVCommand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    Unpacker unpacker(pbuffer, bufferLength);

    if ( !Text.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Text.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Text.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Text.Truncate( count );
    }
    else
    {
        Text.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool HJProtocol::HWVCommand::operator==( const HJProtocol::HWVCommand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && this->Text.Count() == other.Text.Count();
    isEqual = isEqual && ( memcmp( this->Text.Data(), other.Text.Data(), this->Text.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Fast-Packet implementation of HWV Data Block @ 65533 [0xFFFD] (PGN = 0x1FFFD): 0x1fffd
//////////////////////////////////////////////////////////////////////////////

HJProtocol::HWVData::HWVData(HamJet::RTE::Collections::Blob* text)
{
    if ( text != nullptr )
    {
        Text.Set( text->WritableData(), text->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t HJProtocol::HWVData::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        if ( !Text.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Text.Count(); i++ )
            {
                packer.Add( Text.Byte(i), 8 );
            }
        }
        static_assert( ( 0 % 8 ) == 0, "HWVData: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool HJProtocol::HWVData::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    Unpacker unpacker(pbuffer, bufferLength);

    if ( !Text.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Text.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Text.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Text.Truncate( count );
    }
    else
    {
        Text.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool HJProtocol::HWVData::operator==( const HJProtocol::HWVData& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && this->Text.Count() == other.Text.Count();
    isEqual = isEqual && ( memcmp( this->Text.Data(), other.Text.Data(), this->Text.Count() ) == 0 );
    return isEqual;
}



