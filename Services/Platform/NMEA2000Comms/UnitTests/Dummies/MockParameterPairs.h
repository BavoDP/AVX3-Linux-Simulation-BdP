#pragma once

#include "stdint.h"
#include <optional>
#include "NMEA2000Types/Types.h"
#include "BaseProtocol/BaseParameterPairs.h"
#include "HJDataUtilities/BaseTypes.h"
#include "HJDataUtilities/Packer.h"
#include "HamRTime/Collections/Blob.h"
#include "HJDataUtilities/Unpacker.h"

namespace HamJet::Protocols::NMEA2000Protocol
{
    // We will use this mock SystemTime parameter fields for our tests as it is a PGN defined in NMEA2000Protocol
    // that is separate from what we're testing here. We don't use the actual Code-Gen SystemTimeParameterPairs,
    // because we don't currently generate it.
    // We don't use the actual ParameterPairs implementations here either: they are useful for code-gen,
    // but we're only testing that the Commander/Requestor works, and in hand-written code we can just as easily
    // implement the BaseParameterPairs interface using just optionals and hard-coded Field Numbers.
    // The Requestor and Commander tests don't need to worry about how they get their Blobs.
    class SystemTimeParameterPairs : public HamJet::Protocols::BaseProtocol::BaseParameterPairs
    {
    public:
        // Field 1, width 8
        std::optional<HamJet::Types::NMEA2000Types::SequenceID> sequenceID;
        // Field 2, width 4
        std::optional<HamJet::Types::NMEA2000Types::TimeSource> timeSource;
        // Field 3, width 16
        std::optional<HamJet::Types::NMEA2000Types::GenericDate> date;
        // Field 4, width 32
        std::optional<HamJet::Types::NMEA2000Types::GenericTimeOfDay> timeOfDay;

        /// Construct a new SystemTimeParameterPairs with no values set
        SystemTimeParameterPairs()
            : BaseParameterPairs( _data, _MaximumSize )
        {}

        void Clear() override
        {
            sequenceID.reset();
            timeSource.reset();
            date.reset();
            timeOfDay.reset();
        }

        HamJet::RTE::Collections::Blob* Pack() override
        {
            _number = 0;
            HamJet::Data::Utilities::Packer packer( _data, sizeof( _data ) );
            if ( sequenceID.has_value() )
            {
                HamJet::Types::PackUsingNativeWidth<uint8_t>( 1, packer );
                HamJet::Types::PackInto( sequenceID.value(), packer );
                packer.SkipToBoundary();
                _number++;
            }
            if ( timeSource.has_value() )
            {
                HamJet::Types::PackUsingNativeWidth<uint8_t>( 2, packer );
                HamJet::Types::PackInto( timeSource.value(), packer );
                packer.SkipToBoundary();
                _number++;
            }
            if ( date.has_value() )
            {
                HamJet::Types::PackUsingNativeWidth<uint8_t>( 3, packer );
                HamJet::Types::PackInto( date.value(), packer );
                packer.SkipToBoundary();
                _number++;
            }
            if ( timeOfDay.has_value() )
            {
                HamJet::Types::PackUsingNativeWidth<uint8_t>( 4, packer );
                HamJet::Types::PackInto( timeOfDay.value(), packer );
                packer.SkipToBoundary();
                _number++;
            }

            _blob.Set( _data, packer.Size() );
            return &_blob;
        }

        void Unpack( uint32_t numParamPairs ) override
        {
            uint8_t count = _blob.Count();
            uint8_t* localData = _blob.Clear();
            Clear();
            HamJet::Data::Utilities::Unpacker unpacker = HamJet::Data::Utilities::Unpacker( localData, count );
            for ( uint8_t i = 0; i < numParamPairs; i++ )
            {
                const auto fieldNumber = HamJet::Types::UnpackUsingNativeWidth<uint8_t>( unpacker );
                switch ( fieldNumber )
                {
                    case 1:
                        sequenceID = HamJet::Types::UnpackFrom<decltype( sequenceID )::value_type>( unpacker );
                        break;
                    case 2:
                        timeSource = HamJet::Types::UnpackFrom<decltype( timeSource )::value_type>( unpacker );
                        break;
                    case 3:
                        date = HamJet::Types::UnpackFrom<decltype( date )::value_type>( unpacker );
                        break;
                    case 4:
                        timeOfDay = HamJet::Types::UnpackFrom<decltype( timeOfDay )::value_type>( unpacker );
                        break;
                    default:
                        // We can't correctly advance the Unpacker, as we don't know about this Field (assuming it's even valid)! We must abort.
                        i = numParamPairs;
                        break;
                }
                unpacker.SkipToBoundary();
            }
        }

        uint32_t MaxNumber() const override { return 4; }

    private:
        static const uint8_t _MaximumSize = ( 1 + 1 ) + ( 1 + 1 ) + ( 1 + 2 ) + ( 1 + 4 );
        uint8_t _data[_MaximumSize];
    };
}