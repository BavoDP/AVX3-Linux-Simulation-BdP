/// The Registration Data that can be stored and confirmed.
/// Contains the Registration Code and the Package Version.
/// Confirmed by a Registration Confirmation Code.
///

#include "AVX3NodeDataStore/RegistrationData.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::Types::HJTypes;
using HamJet::RTE::Utilities::CRC32STM;
using namespace HamJet::RTE::Diagnostics;


RegistrationData::RegistrationData() :
    _unitGUIDDigest( Key32::None )
{}

RegistrationData::RegistrationData( Key32 unitGUIDDigest, PackageVersion packageVersion ) :
    _unitGUIDDigest( unitGUIDDigest ),
    _packageVersion( packageVersion )
{}

bool RegistrationData::Confirm( FiveDigitPIN registrationCode ) const
{
    // Take the hash of the Unit GUID Digest and each part of the Package Version.
    // This needs to be replicatable by the Field Support Tool, so each field is added as a uint32_t,
    // rather than relying on memory layout.
    CRC32STM crc;
    crc.Add( static_cast<uint32_t>( _unitGUIDDigest ) );
    crc.Add( static_cast<uint32_t>( _packageVersion.Set ) );
    // Ignore Build
    crc.Add( static_cast<uint32_t>( _packageVersion.Patch ) );
    // Ignore Stage

    // The Registration Code should be the last 5 digits of this CRC.
    uint32_t lastFiveDigits = crc.Hash() % ( FiveDigitPIN::Maximum + 1 );
    Trace::WriteLine("%s: Got %05u - Expected %05u : %s", __FUNCTION__, registrationCode, lastFiveDigits,
                                                        ( lastFiveDigits == registrationCode ) ? "Confirmed! :-)"
                                                                                               : "NOT Confirmed :-(" );
    return ( lastFiveDigits == registrationCode );
}

void RegistrationData::Update( PackageVersion packageVersion )
{
    _packageVersion = packageVersion;
}
