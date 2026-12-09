/// Analog Devices AD5623R DAC Driver.
///
/// SPI controlled dual channel, 12-bit voltage digital-to-analog converter.
///
/// Note: This could quite easily be extended to a AD56x3RDACDriver which
///       could handle 12/14/16-bit resolutions.
///
/// @file   AD5623RDACDriver.h
/// @date   31/05/2016
///

// Includes
#include <stdint.h>

#include "HJHAL/AD5623RDACDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataUtilities/BitArithmetic.h"

// Defines

/********************  Bit definition for common commands  ********************/
#define COMMAND                              ((uint32_t)0x00380000)        /*!< Command definition */
#define COMMAND_0                            ((uint32_t)0x00080000)        /*!< Command bit 0 */
#define COMMAND_1                            ((uint32_t)0x00100000)        /*!< Command bit 1 */
#define COMMAND_2                            ((uint32_t)0x00200000)        /*!< Command bit 2 */
#define ADDRESS                              ((uint32_t)0x00070000)        /*!< Address command */
#define ADDRESS_0                            ((uint32_t)0x00010000)        /*!< Address bit 0 */
#define ADDRESS_1                            ((uint32_t)0x00020000)        /*!< Address bit 1 */
#define ADDRESS_2                            ((uint32_t)0x00040000)        /*!< Address bit 2 */

/********************  Bit definition for input command  ********************/
#define INPUT_DATA                           ((uint32_t)0x0000FFF0)        /*!< Data word */
#define INPUT_DATA_0                         ((uint32_t)0x00000010)        /*!< Data bit 0 */
#define INPUT_DATA_1                         ((uint32_t)0x00000020)        /*!< Data bit 1 */
#define INPUT_DATA_2                         ((uint32_t)0x00000040)        /*!< Data bit 2 */
#define INPUT_DATA_3                         ((uint32_t)0x00000080)        /*!< Data bit 3 */
#define INPUT_DATA_4                         ((uint32_t)0x00000100)        /*!< Data bit 4 */
#define INPUT_DATA_5                         ((uint32_t)0x00000200)        /*!< Data bit 5 */
#define INPUT_DATA_6                         ((uint32_t)0x00000400)        /*!< Data bit 6 */
#define INPUT_DATA_7                         ((uint32_t)0x00000800)        /*!< Data bit 7 */
#define INPUT_DATA_8                         ((uint32_t)0x00001000)        /*!< Data bit 8 */
#define INPUT_DATA_9                         ((uint32_t)0x00002000)        /*!< Data bit 9 */
#define INPUT_DATA_10                        ((uint32_t)0x00004000)        /*!< Data bit 10 */
#define INPUT_DATA_11                        ((uint32_t)0x00008000)        /*!< Data bit 11 */

/********************  Bit definition for reset command  ********************/
#define RESET_MODE                           ((uint32_t)0x00000001)        /*!< Software reset mode */

/********************  Bit definition for power command  ********************/
#define POWER_CHANNEL                        ((uint32_t)0x00000003)        /*!< Channel selection */
#define POWER_CHANNEL_DAC_A                  ((uint32_t)0x00000001)        /*!< DAC A channel selection */
#define POWER_CHANNEL_DAC_B                  ((uint32_t)0x00000002)        /*!< DAC B channel selection */
#define POWER_MODE                           ((uint32_t)0x00000030)        /*!< Power down mode */
#define POWER_MODE_0                         ((uint32_t)0x00000010)        /*!< Power down mode bit 0 */
#define POWER_MODE_1                         ((uint32_t)0x00000020)        /*!< Power down mode bit 1 */


/********************  Bit definition for LDAC setup command  ********************/
#define LDAC_SETUP_CHANNEL_MODE              ((uint32_t)0x00000003)        /*!< Channel mode */
#define LDAC_SETUP_CHANNEL_MODE_DAC_A        ((uint32_t)0x00000001)        /*!< DAC A channel mode */
#define LDAC_SETUP_CHANNEL_MODE_DAC_B        ((uint32_t)0x00000002)        /*!< DAC B channel mode */

/********************  Bit definition for internal reference setup command  ********************/
#define INTERNAL_REF_SETUP_MODE              ((uint32_t)0x00000001)        /*!< Internal reference mode */
#define INTERNAL_REF_SETUP_MODE_OFF          ((uint32_t)0x00000000)        /*!< Internal reference off */
#define INTERNAL_REF_SETUP_MODE_ON           ((uint32_t)0x00000001)        /*!< Internal reference on */

// Types

namespace HamJet {
namespace Drivers
{
    enum AD5623RCommand : uint8_t
    {
        AD5623RCommandWriteInput = 0,
        AD5623RCommandUpdateDAC,
        AD5623RCommandWriteInputAndUpdateAll,
        AD5623RCommandWriteAndUpdateDACChannel,
        AD5623RCommandPowerDownDAC,
        AD5623RCommandReset,
        AD5623RCommandSetupLDACn,
        AD5623RCommandSetupInternalReference
    };

    enum AD5623RAddress : uint8_t
    {
        AD5623RAddressDACA = 0,
        AD5623RAddressDACB,
        AD5623RAddressAll = 7
    };

    enum AD5623RResetMode : uint8_t
    {
        AD5623RResetModeDACandInput = 0,
        AD5623RResetModeAll,
        AD5623RResetModePowerOn = AD5623RResetModeAll
    };

    enum AD5623ROperationMode : uint8_t
    {
        AD5623ROperationModeNormal = 0,
        AD5623ROperationModePowerDown1kOhm,
        AD5623ROperationModePowerDown100kOhm,
        AD5623ROperationModePowerDownTriState
    };

}   // namespace Drivers
}   // namespace HamJet

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

// Class Implementation
using namespace HamJet::Drivers;

/// AD5623RDACDriver Constructor
///
AD5623RDACDriver::AD5623RDACDriver(enum Config config, SPIMasterDriver* pspi, GPIODriver* pcsPort, uint32_t csPin)
    : _config(config), _pspi(pspi), _pcsPort(pcsPort), _csPin(csPin), _disabledChannels(0)
{
    // Driver currently only supports synchronous mode.
    _DEBUG_ASSERT_((_config & Mode) == SynchronousMode);

    _DEBUG_ASSERT_(_pspi != nullptr);
    _DEBUG_ASSERT_(_pcsPort != nullptr);

    Initialise();

    _status = ErrorOK;
}

void AD5623RDACDriver::Enable(uint16_t channel, bool enable)
{
    _DEBUG_ASSERT_(channel < ChannelCapacity);

    if (enable)
    {
        _disabledChannels &= ~(1 << channel);
    }
    else
    {
        _disabledChannels |= (1 << channel);

        // Disabling is just a state in this driver, not in the chip.
        // Turn the output down to 0 upon disabling.
        Initialise();
        SendCommand(((AD5623RCommandWriteAndUpdateDACChannel << BIT_POSN(COMMAND)) & COMMAND) |
                    ((channel << BIT_POSN(ADDRESS)) & ADDRESS));
    }
}

void AD5623RDACDriver::Set(uint16_t channel, uint16_t value)
{
    _DEBUG_ASSERT_(channel < ChannelCapacity);

    if ((_disabledChannels & (1 << channel)) == 0)
    {
        Initialise();
        SendCommand(((AD5623RCommandWriteAndUpdateDACChannel << BIT_POSN(COMMAND)) & COMMAND) |
                    ((channel << BIT_POSN(ADDRESS)) & ADDRESS) |
                    (((value >> 4) << BIT_POSN(INPUT_DATA)) & INPUT_DATA));
    }
    else
    {
        // Do nothing, channel is disabled.
    }
}

void AD5623RDACDriver::Flush()
{
    // Driver currently doesn't need flushing, commands are
    // sent when set.
}

void AD5623RDACDriver::SendCommand(uint32_t command)
{
    // Yes the datasheet indicates each command doesn't need a toggle of the
    // SYNCn line, but experience is proving otherwise.

    // Select the chip (/SYNC = Low)
    if (_pcsPort->Write(_csPin, false))
    {
        // Send out the 24-bit register 8 bits at a time.
        for (uint32_t mask = 0x00FF0000; mask != 0; mask >>= 8)
        {
            _pspi->Tx((command & mask) >> BIT_POSN(mask));
        }
    }
    // Deselect the chip (/SYNC = High)
    (void)_pcsPort->Write(_csPin, true);
}

void AD5623RDACDriver::Initialise()
{
    // Don't perform a reset as that will glitch the DAC output until the channel is set.

    // Reference voltage
    SendCommand(((AD5623RCommandSetupInternalReference << BIT_POSN(COMMAND)) & COMMAND) |
                ((((_config & Reference) == InternalReference) << BIT_POSN(INTERNAL_REF_SETUP_MODE)) & INTERNAL_REF_SETUP_MODE));

    // LDAC setup: Run both channels in synchronous mode
    SendCommand(((AD5623RCommandSetupLDACn << BIT_POSN(COMMAND)) & COMMAND) |
                LDAC_SETUP_CHANNEL_MODE_DAC_A |
                LDAC_SETUP_CHANNEL_MODE_DAC_B);
}
