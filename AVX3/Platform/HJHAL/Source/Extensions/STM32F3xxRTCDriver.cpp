/// STM32F3xx implementation of RTC Driver.
///
/// PENDING: Only supports HSE as the clock source
///
/// WARNING: Y2K100 bug! The STM32 F4 RTC only knows counts years as tens and units,
/// so we don't know what century it is.
/// We assume it is the 21st century, so after 2099 the year will wrap to 2000.
/// Furthermore, the RTC accounts for leap years, but will incorrectly think 2100
/// is a leap year and count the non-existent 29th February 2100.
/// The original developers will be dead by then. Good luck to the next generation!
//
/// PENDING: It should be actually reasonably straight-forward to work around this in code
/// as our intended use case is to synchronise regularly with a trusted
/// time server, so we do actually know which century we're in and then can manually
/// correct for 2100 not being a leap year. This has not been implemented
/// yet as we have more pressing concerns.

// Includes
#include "HJHAL/Extensions/STM32F3xxRTCDriver.h"
#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Timing/TimeConverters.h"
#include "HJDataUtilities/BitArithmetic.h"

#include "HJ_STM32F3xx.h"


using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Timing;


STM32F3xxRTCDriver::STM32F3xxRTCDriver(uint32_t hseFrequency)
{
    // In theory the RTC can keep going over a Reset if the backup domain
    // power stays up. However if the RTC_CLK source is HSE (which is all
    // that this driver supports) the RTC state is not guaranteed
    // as the HSE clock is not in the backup domain, so even if the time
    // is set we can't trust it. In Addition, we now reset the backup
    //  domain during configuration (see below comment)

    // PENDING - this driver currently ONLY supports using HSE as the RTC clock
    // and ONLY supports HSE frequencies that are a multiple of 4 KHz
    // If you need support for any other type of clock, write it
    // yourself!
    if ( ( hseFrequency < STM32F3xxuPClockDriver::MinHSEFreq ) ||
         ( hseFrequency > STM32F3xxuPClockDriver::MaxHSEFreq ) ||
         ( (hseFrequency % (_RTCCLKPrescale * (_PredivAsync+1))) != 0 ) )
    {
         // Invalid HSE frequency! Refuse to configure the RTC
         return;
    }

    // First enable the power interface clock
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    // Then set the DBP bit to enable write access to the
    // relevant RTC and RCC registers
    PWR->CR |= PWR_CR_DBP;

    // Reset the Backup Domain.
    // See http://hamctl/trac/ticket/8127 - the PC13 (BnotA) pin configuration is carried
    // in the backup-domain and is not reset by the normal processor reset. There has
    // been a number of instances where we read 0 from the BnotA pin, even though it is
    // connected to 3v3. This reset is defensive, to prevent any corrupt backup-domain
    // configuration taking hold (although we have not proven this was the cause)
    RCC->BDCR |= RCC_BDCR_BDRST;
    RCC->BDCR &= ~RCC_BDCR_BDRST;

    // Select HSE/32 as the RTC clock.
    RCC->BDCR = WRITE_BITS_SHIFT(RCC->BDCR, RCC_BDCR_RTCSEL, 0x3);

    // Now enable the RTC
    RCC->BDCR |= RCC_BDCR_RTCEN;

    // Write key into RTC_WPR to enable setting the calendar
    // -> write 0xCA then 0x53
    // If we were concerned about tampering we could write garbage to these
    // registers after setting the calendar to write protect it, but I
    // don't think there is any need.
    RTC->WPR = WRITE_BITS( RTC->WPR, RTC_WPR_KEY, 0xCA);
    RTC->WPR = WRITE_BITS( RTC->WPR, RTC_WPR_KEY, 0x53);

    if ( !EnterInit() )
    {
        // Didn't get into RTC Init
        _status = ErrorDevice;
    }
    else
    {
        // Calculate PREDIV_S required to give f(CK_SPRE) = 1 Hz.
        _predivSync = ( hseFrequency / ( _RTCCLKPrescale * (_PredivAsync+1) ) ) - 1;

        // Program the synchronous prescaler factor in RTC_PRER, then the asynchronous prescaler factor
        // Although these could be written in one write access, the manual specifies that
        // there must be *two* write accesses to RTC_PRER.
        RTC->PRER = WRITE_BITS_SHIFT(RTC->PRER, RTC_PRER_PREDIV_S, _predivSync);
        RTC->PRER = WRITE_BITS_SHIFT(RTC->PRER, RTC_PRER_PREDIV_A, _PredivAsync);

        // Clear the INIT bit
        RTC->ISR &= ~RTC_ISR_INIT;

        // Don't know the actual time right now so we can't complete initialisation.
        // Leave Status as ErrorNotInitialised until SetTime is called
    }

}

bool STM32F3xxRTCDriver::SetTime( UnixTime time,  HamJet::Types::HJTypes::CentiSeconds centiSeconds )
{
    if ( !IsValid(time) || !IsValid(centiSeconds) )
    {
        return false;
    }
    if ( !(( _status == ErrorNotInitialised ) || ( _status == ErrorOK ) ) ||
         !EnterInit() )
    {
        return false;
    }

    DateTime dateTime;
    TimeConverters::UnixTimeToUTC( time, dateTime );

    // Load initial time and date values in the shadow registers RTC_TR, RTC_DR
    // and configure time format through FMT in RTC_CR
    RTC->TR = ( SHIFT_AND_MASK(0, RTC_TR_PM) |
                SHIFT_AND_MASK((dateTime.Hour / 10), RTC_TR_HT) |
                SHIFT_AND_MASK((dateTime.Hour % 10), RTC_TR_HU) |
                SHIFT_AND_MASK((dateTime.Minute / 10), RTC_TR_MNT) |
                SHIFT_AND_MASK((dateTime.Minute % 10), RTC_TR_MNU) |
                SHIFT_AND_MASK((dateTime.Second / 10), RTC_TR_ST) |
                SHIFT_AND_MASK((dateTime.Second % 10), RTC_TR_SU) );

    RTC->DR = ( SHIFT_AND_MASK(((dateTime.Year % 100) / 10), RTC_DR_YT) |
                SHIFT_AND_MASK((dateTime.Year % 10), RTC_DR_YU) |
                SHIFT_AND_MASK((dateTime.DayOfWeek % 10), RTC_DR_WDU) |
                SHIFT_AND_MASK((dateTime.Month / 10), RTC_DR_MT) |
                SHIFT_AND_MASK((dateTime.Month % 10), RTC_DR_MU) |
                SHIFT_AND_MASK((dateTime.Day / 10), RTC_DR_DT) |
                SHIFT_AND_MASK((dateTime.Day % 10), RTC_DR_DU) );

    RTC->CR = WRITE_BITS_SHIFT( RTC->CR, RTC_CR_FMT, 0 );

    // Clear the INIT bit
    RTC->ISR &= ~RTC_ISR_INIT;

    // Check the calendar initialised OK
    if ( BIT_IS_SET(RTC->ISR, RTC_ISR_INITS) )
    {
        // Clear the RSF bit
        RTC->ISR &= ~RTC_ISR_RSF;
        // Good to go!
        _status = ErrorOK;
    }
    if ( _status != ErrorOK )
    {
        // Not initialised or synchronised for some reason.
        // This is probably a problem with the device
        _status = ErrorDevice;
    }
    return ( _status == ErrorOK );
}

bool STM32F3xxRTCDriver::Time( UnixTime& currentTime,  HamJet::Types::HJTypes::CentiSeconds& currentCentiSeconds ) const
{
    if (_status != ErrorOK)
    {
        return false;
    }

    // Check for synchronisation
    if ( !BIT_IS_SET(RTC->ISR, RTC_ISR_RSF) )
    {
        return false;
    }

    // Need to read either SSR or TR first as that locks
    // all the calendar registers until DR is read
    uint32_t tr = RTC->TR;
    uint32_t ssr = RTC->SSR;
    uint32_t dr = RTC->DR;

    DateTime now;

    now.Hour = READ_REGISTER(tr, RTC_TR_HT)*10 + READ_REGISTER(tr, RTC_TR_HU);
    now.Minute = READ_REGISTER(tr, RTC_TR_MNT)*10 + READ_REGISTER(tr, RTC_TR_MNU);
    now.Second = READ_REGISTER(tr, RTC_TR_ST)*10 + READ_REGISTER(tr, RTC_TR_SU);

    // This code will only work till 2100. Thanks ST...
    now.Year = 2000 +  READ_REGISTER(dr, RTC_DR_YT)*10 + READ_REGISTER(dr, RTC_DR_YU);
    now.Month = READ_REGISTER(dr, RTC_DR_MT)*10 + READ_REGISTER(dr, RTC_DR_MU);
    now.Day = READ_REGISTER(dr, RTC_DR_DT)*10 + READ_REGISTER(dr, RTC_DR_DU);
    now.DayOfWeek = READ_REGISTER(dr, RTC_DR_WDU);

    uint32_t ss = READ_REGISTER(ssr, RTC_SSR_SS);

    // Clear RSF
    RTC->ISR &= ~RTC_ISR_RSF;

    uint32_t unixTime;
    if ( !TimeConverters::UTCToUnixTime( now, unixTime ) )
    {
        return false;
    }
    currentCentiSeconds = ( ( _predivSync - ss ) * 100u ) / ( _predivSync + 1 );
    currentTime = unixTime;
    return true;
}

bool STM32F3xxRTCDriver::EnterInit() const
{
    // Set INIT bit to 1 in RTC_ISR
    RTC->ISR |= RTC_ISR_INIT;

    // Poll INITF bit in RTC_RSR until INITF is 1
    uint32_t countdown = 10000;
    while ( !BIT_IS_SET(RTC->ISR, RTC_ISR_INITF) &&
            ( countdown-- > 0 ) )
    {
    }
    return ( countdown != 0 );
}
