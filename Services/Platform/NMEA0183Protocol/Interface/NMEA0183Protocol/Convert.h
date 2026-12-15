/// Converters used in Protocol
///
/// All data being convert is valid( for enum type ) and in range( for numeric type )
/// The valid/in range checking is done in Protocol
///

#pragma once

// Include required Types
#include "BaseProtocol/NMEA0183Frame.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJTypes/Types.h"
#include "NMEA0183Types/Types.h"

#include "HJDataUtilities/Convert.h"


namespace HamJet {
namespace Protocols {
namespace NMEA0183Protocol{
namespace Convert
{
    // Valid State conversion
    uint32_t ValidStateToString( char (&buffer)[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength],
                                 HamJet::Types::NMEA0183Types::ValidState data );
    bool StringToValidState( const char* pdata, HamJet::Types::NMEA0183Types::ValidState& validState );

    // RPM Valid State conversion
    uint32_t RPMValidStateToString( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength],
        HamJet::Types::NMEA0183Types::RPMValidState data );
    bool StringToRPMValidState( const char* pdata, HamJet::Types::NMEA0183Types::RPMValidState& rpmValidState );

    // Percentage State conversion
    uint32_t PercentageValidStateToString( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength],
        HamJet::Types::NMEA0183Types::PercentageValidState data );
    bool StringToPercentageValidState( const char* pdata, HamJet::Types::NMEA0183Types::PercentageValidState& percentageValidState );

    // Cardinal Direction conversion
    uint32_t CardinalDirectionToString( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::CardinalDirection data );
    bool StringToCardinalDirection( const char* pdata, HamJet::Types::NMEA0183Types::CardinalDirection& cardinalDirection );

    // Print nullable TransducerSwitchState to pbuffer
    // 0 is Off, 1 is On
    // @return see StringHelper::Format @return
    //
    uint32_t TransducerSwitchStateToString( char (&buffer)[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::TransducerSwitchState data );
    bool StringToTransducerSwitchState( const char* pdata, HamJet::Types::NMEA0183Types::TransducerSwitchState& transducerSwitchState );

    // Print the abbrivated control station name to pbuffer
    // @return see StringHelper::Format @return
    //
    uint32_t ControlStationNameToString( char (&buffer)[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::HJTypes::ControlStationName data );
    bool StringToControlStationName( const char* pdata, HamJet::Types::HJTypes::ControlStationName& controlStationName );

    // Print fault flags long in 128-bit hex format
    // @return see StringHelper::Format @return
    //
    uint32_t FaultFlagsLongToHex(char (&buffer)[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::FaultFlagsLong data);
    bool HexToFaultFlagsLong( const char* pdata, HamJet::Types::NMEA0183Types::FaultFlagsLong& faultFlagsLong );

    // Print system type string to pbuffer
    // @return see StringHelper::Format @return
    //
    uint32_t SystemTypeToString( char (&buffer)[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::SystemType data );
    bool StringToSystemType( const char* pdata, HamJet::Types::NMEA0183Types::SystemType& systemType );

    // Print shaft speed source string to pbuffer
    // @return see StringHelper::Format @return
    //
    uint32_t ShaftSpeedSourceToString( char (&buffer)[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::ShaftSpeedSource data );
    bool StringToShaftSpeedSource( const char* pdata, HamJet::Types::NMEA0183Types::ShaftSpeedSource& shaftSpeedSource );

    // Print shaft speed source string to pbuffer
    // @return see StringHelper::Format @return
    //
    uint32_t HeadingModeToString( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::HeadingMode data );
    bool StringToHeadingMode( const char* pdata, HamJet::Types::NMEA0183Types::HeadingMode& headingMode );

    // Wrapper for HamJet::Data::Utilities::Convert::ToFloat
    //
    template<typename T>
    float ToFloat( T data ) { return HamJet::Data::Utilities::Convert::ToFloat<T>( data ); }

    // Convert float from string to Type T.
    //
    template<typename T>
    bool FloatTo( const char* pdata, T& dataInType )
    {
        float dataInFloat;
        bool toFloat = HamJet::RTE::Utilities::StringHelper::ConvertToFloat( ( const char* )pdata, dataInFloat );
        dataInType = toFloat ?
                     HamJet::Data::Utilities::Convert::FloatTo<T>( dataInFloat ) :
                     T::Error;

        return ( dataInType != T::Error );
    }

    // Convert Pressure kPa to Bar
    //
    float PressureShortToBar( HamJet::Types::NMEA0183Types::PressureShort data );
    bool BarToPressureShort( const char* pdata, HamJet::Types::NMEA0183Types::PressureShort& pressure );

    // Convert control Station Index to abbrivated NMEA0183 Staion Name
    // @return see StringHelper::Format @return
    //
    uint32_t ControlStationIDToAbbreNMEA0183StationName( char (&buffer)[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::ControlStationID index );
    bool AbbreNMEA0183StationNameToControlStationID( const char* pdata, HamJet::Types::NMEA0183Types::ControlStationID& stationID );

    // Print TimeInDay in HHMMSS.SS format
    // @return see StringHelper::Format @return
    //
    uint32_t TimeInDayToHHMMSSDotSS( char (&buffer)[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::TimeInDay utcTimeInDay );
    bool HHMMSSDotSSToTimeInDay( const char* pdata, HamJet::Types::NMEA0183Types::TimeInDay& timeInDay );

    // Print TimeInDay in HHMMSS format
    // @return see StringHelper::Format @return
    //
    uint32_t TimeInDayToHHMMSS( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::TimeInDay utcTimeInDay );
    bool HHMMSSToTimeInDay( const char* pdata, HamJet::Types::NMEA0183Types::TimeInDay& timeInDay );

    // Print AngleDegreesLong in DDMM.MMM format
    // @return see StringHelper::Format @return
    //
    uint32_t AngleDegreesLongToDDMMDotMMM( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::AngleDegreesLong angleDegreesLong );
    bool DDMMDotMMMToAngleDegreesLong( const char* pdata, HamJet::Types::NMEA0183Types::AngleDegreesLong& angleDegreesLong );

    // Print AngleDegreesLong in DDDMM.MMM format
    // @return see StringHelper::Format @return
    //
    uint32_t AngleDegreesLongToDDDMMDotMMM( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::AngleDegreesLong angleDegreesLong );
    bool DDDMMDotMMMToAngleDegreesLong( const char* pdata, HamJet::Types::NMEA0183Types::AngleDegreesLong& angleDegreesLong );

    // Print AngleDegreesLong in DDMM.MMMMMMM format
    // @return see StringHelper::Format @return
    //
    uint32_t AngleDegreesLongToDDMMDotMMMMMMM( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::AngleDegreesLong angleDegreesLong );
    bool DDMMDotMMMMMMMToAngleDegreesLong( const char* pdata, HamJet::Types::NMEA0183Types::AngleDegreesLong& angleDegreesLong );

    // Print AngleDegreesLong in DDDMM.MMMMMMM format
    // @return see StringHelper::Format @return
    //
    uint32_t AngleDegreesLongToDDDMMDotMMMMMMM( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::AngleDegreesLong angleDegreesLong );
    bool DDDMMDotMMMMMMMToAngleDegreesLong( const char* pdata, HamJet::Types::NMEA0183Types::AngleDegreesLong& angleDegreesLong );
    
    // Print Date in DDMMYY format
    // @return see StringHelper::Format @return
    //
    uint32_t DateToDDMMYY( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::Date date );
    bool DDMMYYToDate( const char* pdata, HamJet::Types::NMEA0183Types::Date& date );

    // Print Date in DDMMYYYY format
    // @return see StringHelper::Format @return
    //
    uint32_t DateToDDMMYYYY( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::Date date );
    bool DDMMYYYYToDate( const char* pdata, HamJet::Types::NMEA0183Types::Date& date );

    // Print Date in DDSlashMMSlashYYYY format
    // @return see StringHelper::Format @return
    //
    uint32_t DateToDDSlashMMSlashYYYY( char( &buffer )[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumDataLength], HamJet::Types::NMEA0183Types::Date date );
    bool DDSlashMMSlashYYYYToDate( const char* pdata, HamJet::Types::NMEA0183Types::Date& date );
}
}
}
}
