/// The Support Operation to scan all program images for their code block headers
///

// Includes
#include "ScanProgramImages.h"
#include "ImageLoader.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;

// Class Implementation
ScanProgramImages::ScanProgramImages()
{
    Trace::WriteLine( __FUNCTION__ );
    ImageLoader::ScanImages();
}

ScanProgramImages::~ScanProgramImages()
{
    Trace::WriteLine( __FUNCTION__ );
}

PercentageShort ScanProgramImages::Poll()
{
    return ImageLoader::ScanningProgress();
}
