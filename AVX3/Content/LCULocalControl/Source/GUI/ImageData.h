/// A set of data and metadata for images.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJDataUtilities/DataHelpers.h"


namespace AVX3::ImageData
{
    // Used for GraphicsDriver's ID in Load and Draw image
    enum class ImageID : uint8_t
    {
        AlarmIcon = 0,
        InformationIcon = 1,
        SetupIcon = 2,
        JetIcon = 3,
        JETfighterIcon = 4,
    };

    struct Metadata
    {
        ImageID ID;
        const uint32_t DataCount;
        const uint16_t Width;
        const uint16_t Height;

        // Just for convenience as the Driver takes the ID as a uint_fast8_t
        uint_fast8_t DriverID() const { return static_cast<uint_fast8_t>( ID ); }
    };

    // All of these images were Generated with img_cvt.exe -f 1, using the *.binh file.
    // This only works with the FT810GraphicsDriver.
    static constexpr uint8_t AlarmIcon[] =
    {
        #include "Images/Generated/AlarmIcon.binh"
    };
    static constexpr Metadata AlarmIconMetadata = { ImageID::AlarmIcon, NUM_ELEMS( AlarmIcon ), 30u, 28u };

    static constexpr uint8_t InformationIcon[] =
    {
        #include "Images/Generated/InformationIcon.binh"
    };
    static constexpr Metadata InformationIconMetadata = { ImageID::InformationIcon, NUM_ELEMS( InformationIcon ), 30u, 30u };

    static constexpr uint8_t SetupIcon[] =
    {
        #include "Images/Generated/SetupIcon.binh"
    };
    static constexpr Metadata SetupIconMetadata = { ImageID::SetupIcon, NUM_ELEMS( SetupIcon ), 30u, 31u };

    static constexpr uint8_t JetIcon[] =
    {
         #include "Images/Generated/JetIcon.binh"
    };
    static constexpr Metadata JetIconMetadata = { ImageID::JetIcon, NUM_ELEMS( JetIcon ), 35u, 20u };

    static constexpr uint8_t JETfighterIcon[] =
    {
         #include "Images/Generated/JETfighterIcon.binh"
    };
    static constexpr Metadata JETfighterIconMetadata = { ImageID::JETfighterIcon, NUM_ELEMS( JETfighterIcon ), 30u, 30u };

}
// namespace AVX3::ImageData
