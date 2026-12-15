/// A helper class for uP Internal Flash Layout.
///

// Includes
#include "HJHAL/uPInternalFlashLayout.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

// Functions
bool uPInternalFlashLayout::FlashStartAddress( uPType type, uint32_t& flashStartAddress )
{
    bool success = true;
    switch ( type )
    {
        case HamJet::Types::HJTypes::uPType::STM32F3xx:
            flashStartAddress = STM32F3xxFlashStartAddress;
            break;
        case HamJet::Types::HJTypes::uPType::STM32F4xx:
            flashStartAddress = STM32F4xxFlashStartAddress;
            break;
        case HamJet::Types::HJTypes::uPType::Invalid:
        case HamJet::Types::HJTypes::uPType::STM32F10x:;
        case HamJet::Types::HJTypes::uPType::STM32F2xx:
        case HamJet::Types::HJTypes::uPType::OMAP3:
        case HamJet::Types::HJTypes::uPType::imx6:
        case HamJet::Types::HJTypes::uPType::Unknown:
        default:
            // Not implemented!
            _DEBUG_ASSERT_(false);
            flashStartAddress = UINT32_MAX;
            success = false;
    }

    return success;
}

bool uPInternalFlashLayout::CalculateOffset( uPType type, uint32_t address, uint32_t& offset )
{
    bool success = true;
    switch ( type )
    {
        case HamJet::Types::HJTypes::uPType::STM32F3xx:
            address -= STM32F3xxFlashStartAddress;
            if ( address <= STM32F3xxFlashCapacity )
            {
                offset = address % STM32F3xxPageSize;
            }
            else
            {
                success = false;
            }
            break;
        case HamJet::Types::HJTypes::uPType::STM32F4xx:
            address -= STM32F4xxFlashStartAddress;
            if ( address <= STM32F4xxFlashCapacity )
            {
                if ( address < STM32F4xxSectors2Start )
                {
                    offset = address % STM32F4xxSectorType1Size;
                }
                else if ( address < STM32F4xxSectors3Start )
                {
                    address -= STM32F4xxSectors2Start;
                    offset = address % STM32F4xxSectorType2Size;
                }
                else
                {
                    address -= STM32F4xxSectors3Start;
                    offset = address % STM32F4xxSectorType3Size;
                }
            }
            else
            {
                success = false;
            }
            break;
        case HamJet::Types::HJTypes::uPType::Invalid:
        case HamJet::Types::HJTypes::uPType::STM32F10x:
        case HamJet::Types::HJTypes::uPType::STM32F2xx:
        case HamJet::Types::HJTypes::uPType::OMAP3:
        case HamJet::Types::HJTypes::uPType::imx6:
        case HamJet::Types::HJTypes::uPType::Unknown:
        default:
            // Not supported ATM.
            _DEBUG_ASSERT_( false );
            success = false;
            break;
    }
    return success;
}


bool uPInternalFlashLayout::CalculatePage( uPType type, uint32_t address, uint32_t& page)
{
    bool success = true;
    switch (type)
    {
        case HamJet::Types::HJTypes::uPType::STM32F3xx:
            if ( address >= STM32F3xxFlashStartAddress )
            {
                address -= STM32F3xxFlashStartAddress;
                if ( address < STM32F3xxFlashCapacity )
                {
                    page = address / STM32F3xxPageSize;
                }
                else
                {
                    success = false;
                }
            }
            else
            {
                success = false;
            }
            break;
        case HamJet::Types::HJTypes::uPType::STM32F4xx:
            if ( address >= STM32F4xxFlashStartAddress )
            {
                address -= STM32F4xxFlashStartAddress;
                if ( address < STM32F4xxFlashCapacity )
                {
                    if ( address < STM32F4xxSectors2Start )
                    {
                        page = address / STM32F4xxSectorType1Size;
                    }
                    else if ( address < STM32F4xxSectors3Start )
                    {
                        address -= STM32F4xxSectors2Start;
                        page = ( STM32F4xxSectors2Start / STM32F4xxSectorType1Size ) +
                               ( address / STM32F4xxSectorType2Size );
                    }
                    else
                    {
                        address -= STM32F4xxSectors3Start;
                        page = ( STM32F4xxSectors2Start / STM32F4xxSectorType1Size ) +
                               ( ( STM32F4xxSectors3Start - STM32F4xxSectors2Start ) / STM32F4xxSectorType2Size ) +
                               ( address / STM32F4xxSectorType3Size );
                    }
                }
                else
                {
                    success = false;
                }
            }
            else
            {
                success = false;
            }
            break;
        case HamJet::Types::HJTypes::uPType::Invalid:
        case HamJet::Types::HJTypes::uPType::STM32F10x:
        case HamJet::Types::HJTypes::uPType::STM32F2xx:
        case HamJet::Types::HJTypes::uPType::OMAP3:
        case HamJet::Types::HJTypes::uPType::imx6:
        case HamJet::Types::HJTypes::uPType::Unknown:
        default:
            // Not supported ATM.
            _DEBUG_ASSERT_(false);
            success = false;
            break;
    }
    return success;
}
