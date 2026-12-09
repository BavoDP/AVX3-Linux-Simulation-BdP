/// The Support Operation to scan all program images for their code block headers
///

#pragma once

// Includes
#include "SupportOperation.h"

// Types
namespace AVX3
{
    class ScanProgramImages : public SupportOperation
    {
    public:
        ScanProgramImages();

        ~ScanProgramImages() override;

        HamJet::Types::HJTypes::PercentageShort Poll() override;

    private:

    };
}
