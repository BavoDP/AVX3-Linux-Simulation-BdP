/// Converters used in Protocol
///
/// All data being convert is valid( for enum type ) and in range( for numeric type )
/// The valid/in range checking is done in Protocol
///


#include "NMEA0183Protocol/Convert.h"
#include "HJDataUtilities/ByteRepresentation.h"


using namespace HamJet::Protocols::NMEA0183Protocol;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Types::NMEA0183Types;
using namespace HamJet::RTE::Utilities;

using HamJet::Data::Utilities::ByteRepresentation;

uint32_t Convert::ValidStateToString( char (&buffer)[NMEA0183Frame::MaximumDataLength], ValidState data )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%s", ToString( data, true ) );
}

bool Convert::StringToValidState( const char* pdata, ValidState& validState )
{
    validState = HamJet::Types::NMEA0183Types::StringTo( ( char* )pdata, ValidState::Unknown );
    // Conversion is deemed to be successful for all data including null.
    return true;
}

uint32_t Convert::RPMValidStateToString( char( &buffer )[NMEA0183Frame::MaximumDataLength], RPMValidState data )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%s", ToString( data, true ) );
}

bool Convert::StringToRPMValidState( const char* pdata, RPMValidState& rpmValidState )
{
    rpmValidState = HamJet::Types::NMEA0183Types::StringTo( ( char* )pdata, RPMValidState::Unknown );
    // Conversion is deemed to be successful for all data including null.
    return true;
}

uint32_t Convert::PercentageValidStateToString( char( &buffer )[NMEA0183Frame::MaximumDataLength], PercentageValidState data )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%s", ToString( data, true ) );
}

bool Convert::StringToPercentageValidState( const char* pdata, PercentageValidState& percentageValidState )
{
    percentageValidState = HamJet::Types::NMEA0183Types::StringTo( ( char* )pdata, PercentageValidState::Unknown );
    // Conversion is deemed to be successful for all data including null.
    return true;
}

uint32_t Convert::CardinalDirectionToString( char( &buffer )[NMEA0183Frame::MaximumDataLength], CardinalDirection data )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%s", ToString( data, true ) );
}

bool Convert::StringToCardinalDirection( const char* pdata, CardinalDirection& cardinalDirection )
{
    cardinalDirection = HamJet::Types::NMEA0183Types::StringTo( ( char* )pdata, CardinalDirection::Unknown );
    // Conversion is deemed to be successful for all data including null.
    return true;
}

uint32_t Convert::ControlStationNameToString( char (&buffer)[NMEA0183Frame::MaximumDataLength], HamJet::Types::HJTypes::ControlStationName data )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%s",
                                 HamJet::Types::HJTypes::ToString( data, true ) );
}

bool Convert::StringToControlStationName( const char* pdata, HamJet::Types::HJTypes::ControlStationName& controlStationName )
{
     controlStationName = HamJet::Types::HJTypes::StringTo( ( char* )pdata, HamJet::Types::HJTypes::ControlStationName::Unknown );
    // Conversion is deemed to be successful for all data including null.
    return true;
}

uint32_t Convert::FaultFlagsLongToHex( char (&buffer)[NMEA0183Frame::MaximumDataLength], FaultFlagsLong data )
{
    const auto flags = ByteRepresentation{ { data.First32Flags, data.Second32Flags } }.Cast<uint64_t>();
    const auto extendedFlags = ByteRepresentation{ { data.First32ExtendedFlags, data.Second32ExtendedFlags } }.Cast<uint64_t>();

    return ( static_cast<uint64_t>( extendedFlags ) == 0 ?
             StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%llX", flags ) :
             StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%llX%llX", extendedFlags, flags ) );
}

bool Convert::HexToFaultFlagsLong( const char* pdata, HamJet::Types::NMEA0183Types::FaultFlagsLong& faultFlagsLong )
{
    bool convertOK = false;
    uint32_t digitCount = StringHelper::Length( pdata );
    if ( digitCount > 32 )
    {
        // convertOK default to false
    }
    else if ( digitCount <= 16 )
    {
        uint64_t parsedValue = 0;
        convertOK = StringHelper::ConvertToIntegerFromHexLong( ( const char* )pdata, parsedValue );
        const ByteRepresentation flags{ parsedValue };

        faultFlagsLong.First32Flags = FaultFlags{ flags.Slice<4>( 0 ).Cast<uint32_t>() };
        faultFlagsLong.Second32Flags = FaultFlags{ flags.Slice<4>( 4 ).Cast<uint32_t>() };
        faultFlagsLong.First32ExtendedFlags = FaultFlags{ 0 };
        faultFlagsLong.Second32ExtendedFlags = FaultFlags{ 0 };
    }
    // >16 && <= 32
    else
    {
        uint64_t parsedValue = 0;
        if ( StringHelper::ConvertToIntegerFromHexLong( ( const char* )( pdata + digitCount - 16 ), parsedValue ) )
        {
            {
                const ByteRepresentation flags{ parsedValue };
                faultFlagsLong.First32Flags = FaultFlags{ flags.Slice<4>( 0 ).Cast<uint32_t>() };
                faultFlagsLong.Second32Flags = FaultFlags{ flags.Slice<4>( 4 ).Cast<uint32_t>() };
            }
            {
                char extendedFaultFlags[16 + 1];
                StringHelper::Copy( extendedFaultFlags, 16, pdata );

                uint64_t parsedExtendedValue = 0;
                convertOK = StringHelper::ConvertToIntegerFromHexLong( extendedFaultFlags, parsedExtendedValue );

                const ByteRepresentation extendedFlags{ parsedExtendedValue };
                faultFlagsLong.First32ExtendedFlags = FaultFlags{ extendedFlags.Slice<4>( 0 ).Cast<uint32_t>() };
                faultFlagsLong.Second32ExtendedFlags = FaultFlags{ extendedFlags.Slice<4>( 4 ).Cast<uint32_t>() };
            }
        }
        else
        {
            // convertOK default to false
        }
    }

    return convertOK;
}

uint32_t Convert::SystemTypeToString( char (&buffer)[NMEA0183Frame::MaximumDataLength], SystemType data )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%s", ToString( data ) );
}

bool Convert::StringToSystemType( const char* pdata, HamJet::Types::NMEA0183Types::SystemType& systemType )
{
    systemType = HamJet::Types::NMEA0183Types::StringTo( ( char* )pdata, SystemType::Unknown );
    return ( systemType != HamJet::Types::NMEA0183Types::SystemType::Unknown );
}

uint32_t Convert::ShaftSpeedSourceToString( char (&buffer)[NMEA0183Frame::MaximumDataLength], ShaftSpeedSource data )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%s",
        ToString( data, true ) );
}

bool Convert::StringToShaftSpeedSource( const char* pdata, ShaftSpeedSource& shaftSpeedSource )
{
    shaftSpeedSource = HamJet::Types::NMEA0183Types::StringTo( (char*)pdata, ShaftSpeedSource::NotFitted );
    return ( shaftSpeedSource != HamJet::Types::NMEA0183Types::ShaftSpeedSource::NotFitted );
}

uint32_t Convert::HeadingModeToString( char( &buffer )[NMEA0183Frame::MaximumDataLength], HeadingMode data )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, "%s",
        ToString( data, true ) );
}

bool Convert::StringToHeadingMode( const char* pdata, HeadingMode& headingMode )
{
    headingMode = HamJet::Types::NMEA0183Types::StringTo( ( char* )pdata, HeadingMode::Invalid );
    return ( headingMode != HamJet::Types::NMEA0183Types::HeadingMode::Invalid );
}

float Convert::PressureShortToBar( PressureShort data )
{
    // Convert kPa to Bar
    return HamJet::Data::Utilities::Convert::ToFloat( data ) / 100.0f;
}

bool Convert::BarToPressureShort( const char* pdata, PressureShort& pressure )
{
    bool convertOK = false;
    float pressureInBar;
    if ( StringHelper::ConvertToFloat( ( char* )pdata, pressureInBar ) )
    {
        pressure = HamJet::Data::Utilities::Convert::FloatTo<PressureShort>( pressureInBar * 100.0f );
        convertOK = true;
    }
    return convertOK;
}

uint32_t Convert::ControlStationIDToAbbreNMEA0183StationName( char (&buffer)[NMEA0183Frame::MaximumDataLength], ControlStationID index )
{
    ControlStationName nmea0183ControlStationName( ( ControlStationName )( uint8_t ) index );
    return StringHelper::Format(buffer, 2, "%s", ToString( nmea0183ControlStationName, true ) );
}

bool Convert::AbbreNMEA0183StationNameToControlStationID( const char* pdata, HamJet::Types::NMEA0183Types::ControlStationID& stationID )
{
    HamJet::Types::NMEA0183Types::ControlStationName controlStation =
                            HamJet::Types::NMEA0183Types::StringTo( ( char* )pdata, HamJet::Types::NMEA0183Types::ControlStationName::None );
    stationID = ( HamJet::Types::NMEA0183Types::ControlStationID )( uint8_t )controlStation;

    // Conversion is deemed to be successful for all data including null.
    return true;
}

uint32_t Convert::TimeInDayToHHMMSSDotSS( char (&buffer)[NMEA0183Frame::MaximumDataLength], TimeInDay utcTimeInDay )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength,
                          "%02d%02d%02d.%02d",
                          HamJet::Data::Utilities::Convert::ToInteger<uint8_t>(utcTimeInDay.Hour),
                          HamJet::Data::Utilities::Convert::ToInteger<uint8_t>(utcTimeInDay.Minute),
                          HamJet::Data::Utilities::Convert::ToInteger<uint8_t>(utcTimeInDay.Second),
                          HamJet::Data::Utilities::Convert::ToInteger<uint8_t>(utcTimeInDay.CentiSeconds, 100) );
}

bool Convert::HHMMSSDotSSToTimeInDay( const char* pdata, TimeInDay& timeInDay )
{
    const char* pread = pdata;
    uint32_t temp;
    bool convertOK = false;
    if ( StringHelper::ParseDigits( pread, temp, 0, 23, 2 ) )
    {
        timeInDay.Hour = ( uint8_t )temp;
        pread += 2;
        if ( StringHelper::ParseDigits( pread, temp, 0, 59, 2 ) )
        {
            timeInDay.Minute = ( uint8_t )temp;
            pread += 2;
            if ( StringHelper::ParseDigits( pread, temp, 0, 59, 2 ) )
            {
                timeInDay.Second = ( uint8_t )temp;
                pread += 2;
                // Check the dot! and parse the fraction of seconds
                if ( ( ( *pread != '\0' ) && ( *pread++ == '.' ) ) &&
                     StringHelper::ParseDigits( pread, temp ) )
                {
                    timeInDay.CentiSeconds = ( uint8_t )( temp * 10 );
                    pread += 1;
                    // Now check hundredths-of-a-second
                    if ( ( *pread != '\0' ) && StringHelper::ParseDigits( pread, temp ) )
                    {
                        timeInDay.CentiSeconds = timeInDay.CentiSeconds + ( uint8_t )temp;
                        convertOK = true;
                    }
                }
            }
        }
    }

    return convertOK;
}

// This function solely exists to workaround the vShip $GPRMC sentence which incorrectly formats the
// UTC time. This function will be removed when an update from vShip is rolled out to the regional offices.
uint32_t Convert::TimeInDayToHHMMSS( char( &buffer )[NMEA0183Frame::MaximumDataLength], TimeInDay utcTimeInDay )
{
    return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength,
                                 "%02d%02d%02d",
                                 HamJet::Data::Utilities::Convert::ToInteger<uint8_t>( utcTimeInDay.Hour ),
                                 HamJet::Data::Utilities::Convert::ToInteger<uint8_t>( utcTimeInDay.Minute ),
                                 HamJet::Data::Utilities::Convert::ToInteger<uint8_t>( utcTimeInDay.Second ) );
}

// This function solely exists to workaround the vShip $GPRMC sentence which incorrectly formats the
// UTC time. This function will be removed when an update from vShip is rolled out to the regional offices.
bool Convert::HHMMSSToTimeInDay( const char* pdata, TimeInDay& timeInDay )
{
    const char* pread = pdata;
    uint32_t temp;
    bool convertOK = false;
    if ( StringHelper::ParseDigits( pread, temp, 0, 23, 2 ) )
    {
        timeInDay.Hour = (uint8_t)temp;
        pread += 2;
        if ( StringHelper::ParseDigits( pread, temp, 0, 59, 2 ) )
        {
            timeInDay.Minute = (uint8_t)temp;
            pread += 2;
            if ( StringHelper::ParseDigits( pread, temp, 0, 59, 2 ) )
            {
                timeInDay.Second = (uint8_t)temp;
                pread += 2;

                convertOK = true;
                timeInDay.CentiSeconds = 0;
            }
        }
    }

    return convertOK;
}

static bool NMEA0183LatLongConverter( const char* platLong, double& valueOut )
{
    // vShip has a non-standard representation for lat and long
    // NMEA0182 specifies a fixed number of digits for Lat and Long, but vShip removes leading zero

    // This helper method extracts degrees from a NMEA field of the format
    // dddmm.mmmmm, where ddd is variable length degrees, and mm.mmmmm is minutes

    // AX: formats are ddmm.mmm or dddmm.mmm!!!

    if ( platLong == nullptr )
    {
        return false;
    }

    // Seperate degrees and minutes fields by finding the decimal point
    // The minutes field has 2 integer digits, so lookahead 2
    char degrees[5];
    char* pdegrees = degrees;
    const char* pminutes = platLong;
    while ( *( pminutes + 2 ) != '.' && *( pminutes + 2 ) != 0 && *pminutes != 0 )
    {
        *pdegrees++ = *pminutes++;
        if ( pdegrees > &degrees[sizeof( degrees ) - 1] )
        {
            // Yikes! Badly formatted field, valid will be set to false
            --pdegrees;
            break;
        }
    }
    *pdegrees++ = 0;
    bool valid = *( pminutes + 2 ) == '.';

    // Convert minutes portion
    double minutes;
    if ( valid )
    {
        valid = StringHelper::ConvertToDouble( pminutes, minutes );
    }

    // Convert degrees portion
    if ( valid )
    {
        valid = StringHelper::ConvertToDouble( degrees, valueOut );
    }

    if ( valid )
    {
        valueOut += minutes / 60.0f;
    }

    return valid;
}

static uint32_t AngleDegreesLongToString( char( &buffer )[NMEA0183Frame::MaximumDataLength],
                                          AngleDegreesLong angleDegreesLong,
                                          bool threeDigitsDegree,
                                          int decimalPlaces )
{
    double valueInDouble = HamJet::Data::Utilities::Convert::ToDouble( angleDegreesLong );
    if ( valueInDouble <= ( threeDigitsDegree ? 1000.0 : 100.0 ) )
    {
        // Expect "%0Nd%06.Nf" = 10 characters, plus room for NULL-termination
        char doubleFormat[12];
        StringHelper::Format( doubleFormat, sizeof( doubleFormat ), "%%0%dd%%06.%df", threeDigitsDegree ? 3 : 2, decimalPlaces );

        return StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength, doubleFormat,
                                     ( uint32_t )valueInDouble,
                                     ( valueInDouble - ( uint32_t )valueInDouble ) * 60 );
    }

    return 0;
}

static bool StringToAngleDegreesLong( const char* pdata, AngleDegreesLong& angleDegreesLong )
{
    bool convertOK = false;
    double valueInDouble = 0;
    if ( NMEA0183LatLongConverter( pdata, valueInDouble ) )
    {
        angleDegreesLong = HamJet::Data::Utilities::Convert::DoubleTo<AngleDegreesLong>( valueInDouble );
        if ( angleDegreesLong != AngleDegreesLong::Error )
        {
            convertOK = true;
        }
    }

    return convertOK;
}

uint32_t Convert::AngleDegreesLongToDDMMDotMMM( char( &buffer )[NMEA0183Frame::MaximumDataLength], AngleDegreesLong angleDegreesLong )
{
    int decimalPlaces = 3;
    return AngleDegreesLongToString( buffer, angleDegreesLong, false, decimalPlaces );
}

bool Convert::DDMMDotMMMToAngleDegreesLong( const char* pdata, AngleDegreesLong& angleDegreesLong )
{
    return StringToAngleDegreesLong( pdata, angleDegreesLong );
}

uint32_t Convert::AngleDegreesLongToDDDMMDotMMM( char( &buffer )[NMEA0183Frame::MaximumDataLength], AngleDegreesLong angleDegreesLong )
{
    int decimalPlaces = 3;
    return AngleDegreesLongToString( buffer, angleDegreesLong, true, decimalPlaces );
}

bool Convert::DDDMMDotMMMToAngleDegreesLong( const char* pdata, AngleDegreesLong& angleDegreesLong )
{
    return StringToAngleDegreesLong( pdata, angleDegreesLong );
}

uint32_t Convert::AngleDegreesLongToDDMMDotMMMMMMM( char( &buffer )[NMEA0183Frame::MaximumDataLength], AngleDegreesLong angleDegreesLong )
{
    int decimalPlaces = 7;
    return AngleDegreesLongToString( buffer, angleDegreesLong, false, decimalPlaces );
}

bool Convert::DDMMDotMMMMMMMToAngleDegreesLong( const char* pdata, AngleDegreesLong& angleDegreesLong )
{
    return StringToAngleDegreesLong( pdata, angleDegreesLong );
}

uint32_t Convert::AngleDegreesLongToDDDMMDotMMMMMMM( char( &buffer )[NMEA0183Frame::MaximumDataLength], AngleDegreesLong angleDegreesLong )
{
    int decimalPlaces = 7;
    return AngleDegreesLongToString( buffer, angleDegreesLong, true, decimalPlaces );
}

bool Convert::DDDMMDotMMMMMMMToAngleDegreesLong( const char* pdata, AngleDegreesLong& angleDegreesLong )
{
    return StringToAngleDegreesLong( pdata, angleDegreesLong );
}

static uint32_t DateToString( char( &buffer )[NMEA0183Frame::MaximumDataLength], Date date,
                              bool fourDigitsYear, bool slashSeparator )
{
    const char* pformat = nullptr;

    if ( !fourDigitsYear && !slashSeparator )
    {
        pformat = "%02d%02d%02d";
    }
    else if ( fourDigitsYear && !slashSeparator )
    {
        pformat = "%02d%02d%04d";
    }
    else if ( fourDigitsYear && slashSeparator )
    {
        pformat = "%02d/%02d/%04d";
    }
    else
    {
        // !fourDigitsYear && slashSeparator
        // There is no example can be found on using this date format from all the messages we support as at 6th April 2020.
        // However, StringToDate can decode this format and we should be able to encode to the same format as well.
        pformat = "%02d%02d%02d";
    }

    uint32_t written = 0;
    if ( pformat != nullptr )
    {
        written = StringHelper::Format( buffer, NMEA0183Frame::MaximumDataLength,
                                        pformat,
                                        HamJet::Data::Utilities::Convert::ToInteger<uint8_t>( date.Day ),
                                        HamJet::Data::Utilities::Convert::ToInteger<uint8_t>( date.Month ),
                                        fourDigitsYear ? HamJet::Data::Utilities::Convert::ToInteger<uint16_t>( date.Year )
                                                       : HamJet::Data::Utilities::Convert::ToInteger<uint16_t>( date.Year ) % 100 );
    }
    return written;
}

uint32_t Convert::DateToDDMMYY( char( &buffer )[NMEA0183Frame::MaximumDataLength], Date date )
{
    return DateToString( buffer, date, false, false );
}

static bool StringToDate( const char* pdata, Date& date, bool fourDigitsYear, bool slashSeparator )
{
    const char* pread = pdata;
    uint32_t temp;
    bool convertOK = false;
    if ( StringHelper::ParseDigits( pread, temp, 1, 31, 2 ) )
    {
        date.Day = ( uint8_t )temp;
        pread += 2;
        if ( !slashSeparator || ( *( pread ) == '/' ) )
        {
            pread += slashSeparator ? 1 : 0;
            if ( StringHelper::ParseDigits( pread, temp, 1, 12, 2 ) )
            {
                date.Month = ( uint8_t )temp;
                pread += 2;
                if ( !slashSeparator || ( *( pread ) == '/' ) )
                {
                    pread += slashSeparator ? 1 : 0;
                    if ( fourDigitsYear )
                    {
                        if ( StringHelper::ParseDigits( pread, temp, 0, 9999, 4 ) )
                        {
                            date.Year = ( uint16_t )( temp );
                            pread += 4;
                            convertOK = true;
                        }
                    }
                    else
                    {
                        if ( StringHelper::ParseDigits( pread, temp, 0, 99, 2 ) )
                        {
                            date.Year = ( uint16_t )( temp + 2000 );
                            pread += 2;
                            convertOK = true;
                        }
                    }
                }
            }
        }
    }
    return convertOK;
}

bool Convert::DDMMYYToDate( const char* pdata, Date& date )
{
    return StringToDate( pdata, date, false, false );
}

uint32_t Convert::DateToDDMMYYYY( char( &buffer )[NMEA0183Frame::MaximumDataLength], Date date )
{
    return DateToString( buffer, date, true, false );
}

bool Convert::DDMMYYYYToDate( const char* pdata, Date& date )
{
    return StringToDate( pdata, date, true, false );
}

uint32_t Convert::DateToDDSlashMMSlashYYYY( char( &buffer )[NMEA0183Frame::MaximumDataLength], Date date )
{
    return DateToString( buffer, date, true, true );
}

bool Convert::DDSlashMMSlashYYYYToDate( const char* pdata, Date& date )
{
    return StringToDate( pdata, date, true, true );
}