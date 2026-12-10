/// Static class for scanning and loading the images for programming
///

#pragma once

// Includes
#include "ImageLoaderConfiguration.h"

#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Collections/List.h"
#include "HJHAL/uPInternalFlashLayout.h"
#include "HJIdentity/CodeBlockHeader.h"
#include <cstdio>

// Types
namespace AVX3
{
    class ImageLoader
    {
    public:
        enum class ScanningState
        {
            Inactive,
            ScanningImages,
            Ready,
            Error
        };

        static constexpr uint_fast8_t MaxImageFileNameLength = 60;
        struct ImageInfo
        {
            char FileName[MaxImageFileNameLength] = {'\0'};
            HamJet::Types::AVX3Types::AppType AppType = HamJet::Types::AVX3Types::AppType::Unknown;
            HamJet::Types::AVX3Types::EnvironmentDescriptor EnvironmentCompatibility[MAX_APP_COMPATIBILITY_ENTRIES]
                                                                = { HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid };
        };

        /// Return the process of image scanning
        ///
        static HamJet::Types::HJTypes::PercentageShort ScanningProgress();

        /// Scan the CodeBlockHeader for all images available.
        ///
        static void ScanImages();

        // A struct that encapsulates everything we need to start programming.
        struct ImageData
        {
            uint32_t StartAddress = 0x00000000u;
            uint8_t* pData = nullptr;
            uint32_t DataCount = 0u;
        };

        /// Open the image file
        /// Return true if success
        ///
        static bool OpenImageFile( std::FILE** pimageFile, const char* pimageFileName );

        /// Find the matching image and decode the image into ImageData
        /// Return true if successful
        ///
        static bool FindAndPrepareMatchingImage( HamJet::Types::HJTypes::uPType nodeuPType,
                                                 HamJet::Types::AVX3Types::AppType nodeAppType,
                                                 HamJet::Types::AVX3Types::EnvironmentDescriptor nodeEnvironmentDescriptor,
                                                 ImageData& imageData );

    private:
        static constexpr char _ImageFileExtension[] = ".hex";
        static constexpr uint_fast8_t _MaximumFullImagePath = 250;

        // Unknown is the last NodeType. The number of image types is the number of NodeType take away Invalid, Unknown and FieldSupport.
        static constexpr uint_fast8_t _ImageTypeCapacity = ( uint_fast8_t )HamJet::Types::AVX3Types::NodeType::Unknown - 1 - 1 - 1;
        using ImageLookupTable = HamJet::RTE::Collections::FixedSizeList<ImageInfo, _ImageTypeCapacity>;
        static ImageLookupTable _imageTable;

        // ImageLoader currently only targets images that can be programmed into STM32F3/4. Of these, the F4 is larger.
        static_assert( HamJet::Drivers::uPInternalFlashLayout::STM32F3xxFlashCapacity <
                       HamJet::Drivers::uPInternalFlashLayout::STM32F4xxFlashCapacity, "F4 should have the largest Flash Capacity" );
        static constexpr uint32_t _InternalFlashDataCapacity = HamJet::Drivers::uPInternalFlashLayout::STM32F4xxFlashCapacity;

        static uint8_t _internalFlashData[_InternalFlashDataCapacity];

        // Image Locader scanning state
        static ScanningState _scanningState;

        /// Prepare the image into ImageData
        ///
        static bool PrepareImage( const char* pimageFileName, HamJet::Types::HJTypes::uPType nodeuPType, ImageData& imageData );

        /// Predicate for finding the matching image info
        ///
        static bool MatchByNodeAppTypeAndEnvironmentDescriptor( const ImageInfo& item,
                                                                const HamJet::Types::AVX3Types::AppType& targetAppType,
                                                                const HamJet::Types::AVX3Types::EnvironmentDescriptor& targetDescriptor );
    };
}
