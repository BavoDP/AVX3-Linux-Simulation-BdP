/// Unit tests for CHIMUMicroVRUDriver
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockUSARTDriver.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "HJHAL/CHIMUMicroVRUDriver.h"
#include "HamRTime/Macros.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestCHIMUMicroVRUDriver : public testing::Test
{
};

TEST_F( TestCHIMUMicroVRUDriver, TestInitialState )
{
    /// Test that before anything is done the initial state is that of a missing device
    /// Test that all functions in the public interface (except for SoftwareVersion)
    /// have the correct behaviour for a missing device.
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 100, 0x01 );

    // Check for the config message (UART Settings) in the TXBuffer of the USART
    //                            | Header  | Len | dev | ID  | Rate| Mask      | Reserved  | Mode| CHK |
    uint8_t expectedMessage[] = { 0xAE, 0xAE, 0x06, 0x01, 0x10, 0x06, 0x00, 0x00, 0x00, 0x00, 0x01, 0x6E };
    const uint32_t expectedMessageCount = NUM_ELEMS( expectedMessage );
    uint32_t txCount = uart.TxData.Count();
    ASSERT_EQ( txCount, expectedMessageCount );
    for ( uint8_t i = 0; i < txCount; i++ )
    {
        uint8_t* pdata = uart.TxData.Tail();
        ASSERT_NE( pdata, nullptr );
        if ( pdata != nullptr )
        {
            ASSERT_EQ( *pdata, expectedMessage[i] );
        }
        uart.TxData.Dequeue();
    }

    ASSERT_EQ( vru.Status(), ErrorAgain );

    // Pick random initial values and check that they're not modified at all
    IMUDriver::EulerAngles displacement = { 100000.0f, 0.002f, 0.1f, true };
    bool success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( displacement.Roll, 100000.0f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 0.002f );
    ASSERT_FLOAT_EQ( displacement.Yaw, 0.1f );
    ASSERT_EQ( displacement.Singularity, true );

    IMUDriver::EulerAngles velocity = { 10.0f, 5.2f, 0.09f, false };
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( velocity.Roll, 10.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 5.2f );
    ASSERT_FLOAT_EQ( velocity.Yaw, 0.09f );
    ASSERT_EQ( velocity.Singularity, false );

    IMUDriver::VesselAxes acceleration = { -0.05f, 0.92f, -9.81f };
    success = vru.ReadAcceleration( acceleration );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( acceleration.X, -0.05f );
    ASSERT_FLOAT_EQ( acceleration.Y, 0.92f );
    ASSERT_FLOAT_EQ( acceleration.Z, -9.81f );
}

TEST_F( TestCHIMUMicroVRUDriver, TestRateConfig )
{
    /// Test that construction with different rates results in the correct config message.
    /// Test that when the rate is between two supported rates it results in the rate being
    /// rounded down.
    ///
    MockUSARTDriver uart;
    // Matching arrays of the rates (in Hz) and the config bytes and checksums to match
    // From the CHIMU-JX User Manual:
    //  0 = 1 Hz
    //  1 = 5 Hz
    //  2 = 10 Hz
    //  3 = 20 Hz
    //  4 = 25 Hz
    //  5 = 50 Hz
    //  6 = 100Hz
    const uint32_t testCount = 19;
    uint8_t rates[testCount] = { 0, 1, 3, 5, 7, 9, 10, 12, 15, 19, 20, 21, 25, 49, 50, 70, 99, 100, 110 };
    uint8_t config[testCount] = { 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x05, 0x06, 0x06 };
    uint8_t checks[testCount] = { 0x73, 0x73, 0x73, 0xD6, 0xD6, 0xD6, 0x78, 0x78, 0x78, 0x78, 0xDD, 0xDD, 0x65, 0x65, 0xC0, 0xC0, 0xC0, 0x6E, 0x6E };
    const uint8_t messageRateIndex = 5;
    const uint8_t messageCheckIndex = 11;
    // Check for the config message (UART Settings) in the TXBuffer of the USART
    //                            | Header  | Len | dev | ID  | Rate| Mask      | Reserved  | Mode| CHK |
    uint8_t expectedMessage[] = { 0xAE, 0xAE, 0x06, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 };
    const uint32_t expectedMessageCount = NUM_ELEMS( expectedMessage );

    for ( uint32_t i = 0; i < testCount; i++ )
    {
        expectedMessage[messageRateIndex] = config[i];
        expectedMessage[messageCheckIndex] = checks[i];
        CHIMUMicroVRUDriver vru( &uart, rates[i], 0x01 );
        uint32_t txCount = uart.TxData.Count();
        ASSERT_EQ( txCount, expectedMessageCount );
        for ( uint8_t i = 0; i < txCount; i++ )
        {
            uint8_t* pdata = uart.TxData.Tail();
            ASSERT_NE( pdata, nullptr );
            if ( pdata != nullptr )
            {
                ASSERT_EQ( *pdata, expectedMessage[i] );
            }
            uart.TxData.Dequeue();
        }
    }
}

TEST_F( TestCHIMUMicroVRUDriver, TestSetOrientation )
{
    /// Test that calling the SetOrientation function results in the correct message
    /// being sent to the CHIMU
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    Quaternion orientation = { 0.707f, 0.8f, -0.4f, 0.1f };
    vru.SetOrientation( orientation );

    // Check for the orientation message (UART Settings) in the TXBuffer of the USART
    // Note EXT is the extra undocumented byte!
    //                            | Header  | Len | dev | ID  | Mode|
    uint8_t expectedMessage[] = { 0xAE, 0xAE, 0x12, 0x01, 0x17, 0x01,
        //                            Q0 (0.707)            | Q1 (0.8)              |
                                      0xf4, 0xfd, 0x34, 0x3f, 0xcd, 0xcc, 0x4c, 0x3f,
        //                            Q2 (-0.4)             | Q3 (0.1)              |
                                      0xcd, 0xcc, 0xcc, 0xbe, 0xcd, 0xcc, 0xcc, 0x3d,
        //                            EXT | CHK |
                                      0x00, 0xE9
    };
    const uint32_t expectedMessageCount = NUM_ELEMS( expectedMessage );
    uint32_t txCount = uart.TxData.Count();
    ASSERT_EQ( txCount, expectedMessageCount );
    for ( uint8_t i = 0; i < txCount; i++ )
    {
        uint8_t* pdata = uart.TxData.Tail();
        ASSERT_NE( pdata, nullptr );
        if ( pdata != nullptr )
        {
            ASSERT_EQ( *pdata, expectedMessage[i] );
        }
        uart.TxData.Dequeue();
    }
}

TEST_F( TestCHIMUMicroVRUDriver, TestSoftwareVersion )
{
    /// Test that upon first request of the Software Version, that it returns false
    /// and sends a ping request out on the USART.
    /// Test that upon the second request, after the USART buffer has been populated with a
    /// response, that it reports success and the correct software version
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    bool success = vru.UpdateSoftwareVersion();
    ASSERT_EQ( success, false );
    ASSERT_EQ( vru.SoftwareVersion().Major, UINT8_MAX );
    ASSERT_EQ( vru.SoftwareVersion().Minor, UINT8_MAX );
    ASSERT_EQ( vru.SoftwareVersion().Revision, UINT8_MAX );
    ASSERT_EQ( vru.SoftwareVersion().BuildNumber, UINT32_MAX );
    ASSERT_EQ( vru.SoftwareVersion().SvnRevision, UINT32_MAX );

    // Check for the Ping message request in the TXBuffer of the USART
    //                            | Header  | Len | dev | ID  | Data| CHK |
    uint8_t expectedMessage[] = { 0xAE, 0xAE, 0x01, 0x01, 0x00, 0x00, 0x67 };
    const uint32_t expectedMessageCount = NUM_ELEMS( expectedMessage );
    uint32_t txCount = uart.TxData.Count();
    ASSERT_EQ( txCount, expectedMessageCount );
    for ( uint8_t i = 0; i < txCount; i++ )
    {
        uint8_t* pdata = uart.TxData.Tail();
        ASSERT_NE( pdata, nullptr );
        if ( pdata != nullptr )
        {
            ASSERT_EQ( *pdata, expectedMessage[i] );
        }
        uart.TxData.Dequeue();
    }

    // Use the mock USARTDriver to fake the response
    // The CHIMU will send a Ping and a BIT message
    //                         | Header  | Len | dev | ID  | !   | Maj | Min | Serial    | CHK |
    uint8_t pingResponse[] = { 0xAE, 0xAE, 0x05, 0x01, 0x00, 0x23, 0x03, 0x02, 0x99, 0x99, 0xA2 };
    const uint32_t pingCount = NUM_ELEMS( pingResponse );
    //                        | Header  | Len | dev | ID  | Mode| BIT | CHK |
    uint8_t bitResponse[] = { 0xAE, 0xAE, 0x02, 0x01, 0x05, 0x01, 0x00, 0x83 };
    const uint32_t bitCount = NUM_ELEMS( bitResponse );

    uart.RxData.Add( pingResponse, pingCount );
    uart.RxData.Add( bitResponse, bitCount );

    success = vru.UpdateSoftwareVersion();
    ASSERT_EQ( success, true );
    ASSERT_EQ( vru.SoftwareVersion().Major, 3 );
    ASSERT_EQ( vru.SoftwareVersion().Minor, 2 );
    ASSERT_EQ( vru.SoftwareVersion().Revision, UINT8_MAX );
    ASSERT_EQ( vru.SoftwareVersion().BuildNumber, UINT32_MAX );
    ASSERT_EQ( vru.SoftwareVersion().SvnRevision, UINT32_MAX );
}

TEST_F( TestCHIMUMicroVRUDriver, TestAttitude )
{
    /// Test that a mocked Attitude message is handled properly.
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    // Use the mock USARTDriver to fake the Attitude Message
    // Quaternion bits are all zero as we don't read them!
    // Status bits are set for the usual config of the CHIMU, with no errors set
    //
    //                            | Header  | Len | dev | ID  |
    uint8_t attitudeMessage[] = { 0xAE, 0xAE, 0x3B, 0x01, 0x03,
        //                            PHI (3.14)            | THE (1.57)            |
                                      0xc3, 0xf5, 0x48, 0x40, 0xc3, 0xf5, 0xc8, 0x3f,
        //                            PSI (-1.047)          | dPHI  (1.0)           |
                                      0x19, 0x04, 0x86, 0xbf, 0x00, 0x00, 0x80, 0x3f,
        //                            dTHE (0.5)            | dPSI (-1.0)           |
                                      0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0xbf,
        //                            Q0                    | Q1                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            Q2                    | Q3                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ0                   | dQ1                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ2                   | dQ3                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            CAL | BIT | CONF| CHK |
                                      0x0B, 0x00, 0x91, 0xB0
    };
    const uint32_t attitudeMessageCount = NUM_ELEMS( attitudeMessage );

    uart.RxData.Add( attitudeMessage, attitudeMessageCount );

    IMUDriver::EulerAngles displacement;
    bool success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, true );
    ASSERT_FLOAT_EQ( displacement.Roll, 3.14f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 1.57f );
    ASSERT_FLOAT_EQ( displacement.Yaw, -1.047f );
    ASSERT_EQ( displacement.Singularity, false );

    IMUDriver::EulerAngles velocity;
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, true );
    ASSERT_FLOAT_EQ( velocity.Roll, 1.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 0.5f );
    ASSERT_FLOAT_EQ( velocity.Yaw, -1.0f );
    ASSERT_EQ( velocity.Singularity, false );

}

TEST_F( TestCHIMUMicroVRUDriver, TestIMUFP )
{
    /// Test that a mocked IMUFP message is handled properly.
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    // Use the mock USARTDriver to fake the IMUFP Message
    // CPU Temp, Raw Angular Velocity, Magnetic field and Time
    // are not populated as we don't read them!
    //
    //                         | Header  | Len | dev | ID  | CPU Temp              |
    uint8_t imuFPMessage[] = { 0xAE, 0xAE, 0x30, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00,
        //                         d2X (-9.81)           | d2Y (4.72)            |
                                   0xc3, 0xf5, 0x1c, 0xc1, 0x3d, 0x0a, 0x97, 0x40,
        //                         d2Z (9.81)            | dPHI                  |
                                   0xc3, 0xf5, 0x1c, 0x41, 0x00, 0x00, 0x80, 0x00,
        //                         dTHE                  | dPSI                  |
                                   0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x80, 0x00,
        //                         BX                    | BY                    |
                                   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                         BZ                    | SPARE                 |
                                   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                         Time                  | CHK |
                                   0x0B, 0x00, 0x91, 0xB0, 0x6B
    };
    const uint32_t imuFPMessageCount = NUM_ELEMS( imuFPMessage );

    uart.RxData.Add( imuFPMessage, imuFPMessageCount );

    IMUDriver::VesselAxes acceleration;
    bool success = vru.ReadAcceleration( acceleration );
    ASSERT_EQ( success, true );
    ASSERT_FLOAT_EQ( acceleration.X, -9.81f );
    ASSERT_FLOAT_EQ( acceleration.Y, 4.72f );
    ASSERT_FLOAT_EQ( acceleration.Z, 9.81f );

}

TEST_F( TestCHIMUMicroVRUDriver, TestResync )
{
    /// Test that a message padded with junk on either side is still processed fine
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    // Use the mock USARTDriver to fake the Attitude Message
    // Quaternion bits are all zero as we don't read them!
    // Status bits are set for the usual config of the CHIMU, with no errors set
    //
    //                            | Header  | Len | dev | ID  |
    uint8_t attitudeMessage[] = { 0xAE, 0xAE, 0x3B, 0x01, 0x03,
        //                            PHI (3.14)            | THE (1.57)            |
                                      0xc3, 0xf5, 0x48, 0x40, 0xc3, 0xf5, 0xc8, 0x3f,
        //                            PSI (-1.047)          | dPHI  (1.0)           |
                                      0x19, 0x04, 0x86, 0xbf, 0x00, 0x00, 0x80, 0x3f,
        //                            dTHE (0.5)            | dPSI (-1.0)           |
                                      0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0xbf,
        //                            Q0                    | Q1                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            Q2                    | Q3                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ0                   | dQ1                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ2                   | dQ3                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            CAL | BIT | CONF| CHK |
                                      0x0B, 0x00, 0x91, 0xB0
    };
    const uint32_t attitudeMessageCount = NUM_ELEMS( attitudeMessage );

    // Add some junk
    for ( uint8_t i = 0; i < 50; i++ )
    {
        uint8_t junk = i*i & 0xFF;
        uart.RxData.Add( &junk, 1 );
    }
    // Add the message
    uart.RxData.Add( attitudeMessage, attitudeMessageCount );
    // Add some more junk
    for ( uint8_t i = 0; i < 50; i++ )
    {
        uint8_t junk = i*i & 0xFF;
        uart.RxData.Add( &junk, 1 );
    }

    IMUDriver::EulerAngles displacement;
    bool success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, true );
    ASSERT_FLOAT_EQ( displacement.Roll, 3.14f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 1.57f );
    ASSERT_FLOAT_EQ( displacement.Yaw, -1.047f );
    ASSERT_EQ( displacement.Singularity, false );

    IMUDriver::EulerAngles velocity;
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, true );
    ASSERT_FLOAT_EQ( velocity.Roll, 1.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 0.5f );
    ASSERT_FLOAT_EQ( velocity.Yaw, -1.0f );
    ASSERT_EQ( velocity.Singularity, false );
}

TEST_F( TestCHIMUMicroVRUDriver, TestBadChecksum )
{
    /// Test that a message with a bad checksum isn't processed
    /// The "TestGoodChecksum" test is implicit in most other tests.
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    // Use the mock USARTDriver to fake the Attitude Message
    // Quaternion bits are all zero as we don't read them!
    // Status bits are set for the usual config of the CHIMU, with no errors set
    //
    // This time set a bad Checksum!
    //
    //                            | Header  | Len | dev | ID  |
    uint8_t attitudeMessage[] = { 0xAE, 0xAE, 0x3B, 0x01, 0x03,
        //                            PHI (3.14)            | THE (1.57)            |
                                      0xc3, 0xf5, 0x48, 0x40, 0xc3, 0xf5, 0xc8, 0x3f,
        //                            PSI (-1.047)          | dPHI  (1.0)           |
                                      0x19, 0x04, 0x86, 0xbf, 0x00, 0x00, 0x80, 0x3f,
        //                            dTHE (0.5)            | dPSI (-1.0)           |
                                      0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0xbf,
        //                            Q0                    | Q1                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            Q2                    | Q3                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ0                   | dQ1                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ2                   | dQ3                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            CAL | BIT | CONF| CHK |
                                      0x0B, 0x00, 0x91, 0xFF
    };
    const uint32_t attitudeMessageCount = NUM_ELEMS( attitudeMessage );

    // Add the message
    uart.RxData.Add( attitudeMessage, attitudeMessageCount );

    // Pick random initial values and check that they're not modified at all
    IMUDriver::EulerAngles displacement = { 100000.0f, 0.002f, 0.1f, true };
    bool success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( displacement.Roll, 100000.0f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 0.002f );
    ASSERT_FLOAT_EQ( displacement.Yaw, 0.1f );
    ASSERT_EQ( displacement.Singularity, true );

    IMUDriver::EulerAngles velocity = { 10.0f, 5.2f, 0.09f, false };
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( velocity.Roll, 10.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 5.2f );
    ASSERT_FLOAT_EQ( velocity.Yaw, 0.09f );
    ASSERT_EQ( velocity.Singularity, false );
}

TEST_F( TestCHIMUMicroVRUDriver, TestBadHeader )
{
    /// Test that a message with a bad header isn't processed
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    // Use the mock USARTDriver to fake the Attitude Message
    // Quaternion bits are all zero as we don't read them!
    // Status bits are set for the usual config of the CHIMU, with no errors set
    //
    // This time set a bad Header (0xAE 0xEA instead of the correct 0xAE 0xAE)
    //
    //                            | Header  | Len | dev | ID  |
    uint8_t attitudeMessage[] = { 0xAE, 0xEA, 0x3B, 0x01, 0x03,
        //                            PHI (3.14)            | THE (1.57)            |
                                      0xc3, 0xf5, 0x48, 0x40, 0xc3, 0xf5, 0xc8, 0x3f,
        //                            PSI (-1.047)          | dPHI  (1.0)           |
                                      0x19, 0x04, 0x86, 0xbf, 0x00, 0x00, 0x80, 0x3f,
        //                            dTHE (0.5)            | dPSI (-1.0)           |
                                      0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0xbf,
        //                            Q0                    | Q1                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            Q2                    | Q3                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ0                   | dQ1                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ2                   | dQ3                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            CAL | BIT | CONF| CHK |
                                      0x0B, 0x00, 0x91, 0xB0
    };
    const uint32_t attitudeMessageCount = NUM_ELEMS( attitudeMessage );

    // Add the message
    uart.RxData.Add( attitudeMessage, attitudeMessageCount );

    // Pick random initial values and check that they're not modified at all
    IMUDriver::EulerAngles displacement = { 100000.0f, 0.002f, 0.1f, true };
    bool success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( displacement.Roll, 100000.0f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 0.002f );
    ASSERT_FLOAT_EQ( displacement.Yaw, 0.1f );
    ASSERT_EQ( displacement.Singularity, true );

    IMUDriver::EulerAngles velocity = { 10.0f, 5.2f, 0.09f, false };
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( velocity.Roll, 10.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 5.2f );
    ASSERT_FLOAT_EQ( velocity.Yaw, 0.09f );
    ASSERT_EQ( velocity.Singularity, false );
}

TEST_F( TestCHIMUMicroVRUDriver, TestBadMessageLength )
{
    /// Test that a message with a bad length isn't processed
    ///
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    // Use the mock USARTDriver to fake the Attitude Message
    // Quaternion bits are all zero as we don't read them!
    // Status bits are set for the usual config of the CHIMU, with no errors set
    //
    // This time set a bad Length (too long for the message buffer, 0xFF)
    //
    //                            | Header  | Len | dev | ID  |
    uint8_t attitudeMessage[] = { 0xAE, 0xAE, 0xFF, 0x01, 0x03,
        //                            PHI (3.14)            | THE (1.57)            |
                                      0xc3, 0xf5, 0x48, 0x40, 0xc3, 0xf5, 0xc8, 0x3f,
        //                            PSI (-1.047)          | dPHI  (1.0)           |
                                      0x19, 0x04, 0x86, 0xbf, 0x00, 0x00, 0x80, 0x3f,
        //                            dTHE (0.5)            | dPSI (-1.0)           |
                                      0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0xbf,
        //                            Q0                    | Q1                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            Q2                    | Q3                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ0                   | dQ1                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ2                   | dQ3                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            CAL | BIT | CONF| CHK |
                                      0x0B, 0x00, 0x91, 0xB0
    };
    const uint32_t attitudeMessageCount = NUM_ELEMS( attitudeMessage );

    // Add the message
    uart.RxData.Add( attitudeMessage, attitudeMessageCount );

    // Pick random initial values and check that they're not modified at all
    IMUDriver::EulerAngles displacement = { 100000.0f, 0.002f, 0.1f, true };
    bool success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( displacement.Roll, 100000.0f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 0.002f );
    ASSERT_FLOAT_EQ( displacement.Yaw, 0.1f );
    ASSERT_EQ( displacement.Singularity, true );

    IMUDriver::EulerAngles velocity = { 10.0f, 5.2f, 0.09f, false };
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( velocity.Roll, 10.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 5.2f );
    ASSERT_FLOAT_EQ( velocity.Yaw, 0.09f );
    ASSERT_EQ( velocity.Singularity, false );
}

TEST_F( TestCHIMUMicroVRUDriver, TestBadConfig )
{
    /// Test that a driver configured with a null USART acts as though there's no device.
    ///
    CHIMUMicroVRUDriver vru( nullptr, 10, 0x01 );

    ASSERT_EQ( vru.Status(), ErrorAgain );

    // Pick random initial values and check that they're not modified at all
    IMUDriver::EulerAngles displacement = { 100000.0f, 0.002f, 0.1f, true };
    bool success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( displacement.Roll, 100000.0f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 0.002f );
    ASSERT_FLOAT_EQ( displacement.Yaw, 0.1f );
    ASSERT_EQ( displacement.Singularity, true );

    IMUDriver::EulerAngles velocity = { 10.0f, 5.2f, 0.09f, false };
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( velocity.Roll, 10.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 5.2f );
    ASSERT_FLOAT_EQ( velocity.Yaw, 0.09f );
    ASSERT_EQ( velocity.Singularity, false );

    IMUDriver::VesselAxes acceleration = { -0.05f, 0.92f, -9.81f };
    success = vru.ReadAcceleration( acceleration );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( acceleration.X, -0.05f );
    ASSERT_FLOAT_EQ( acceleration.Y, 0.92f );
    ASSERT_FLOAT_EQ( acceleration.Z, -9.81f );
}

TEST_F( TestCHIMUMicroVRUDriver, TestMissing )
{
    /// Test that the missing timer correctly changes the missing flag, and that attempting to access
    /// the readings while a device is missing fail.
    // This is a copy and paste of the TestAttitude, TestIMUFP, followed by some ticking so the timer expires,
    // then the latter part of TestBadConfig:
    MockUSARTDriver uart;
    CHIMUMicroVRUDriver vru( &uart, 10, 0x01 );
    // Clear the USART txData, we've already checked for the initialisation behaviour above
    uart.TxData.Reset();

    // Use the mock USARTDriver to fake the Attitude Message
    // Quaternion bits are all zero as we don't read them!
    // Status bits are set for the usual config of the CHIMU, with no errors set
    //
    //                            | Header  | Len | dev | ID  |
    uint8_t attitudeMessage[] = { 0xAE, 0xAE, 0x3B, 0x01, 0x03,
        //                            PHI (3.14)            | THE (1.57)            |
                                      0xc3, 0xf5, 0x48, 0x40, 0xc3, 0xf5, 0xc8, 0x3f,
        //                            PSI (-1.047)          | dPHI  (1.0)           |
                                      0x19, 0x04, 0x86, 0xbf, 0x00, 0x00, 0x80, 0x3f,
        //                            dTHE (0.5)            | dPSI (-1.0)           |
                                      0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0xbf,
        //                            Q0                    | Q1                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            Q2                    | Q3                    |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ0                   | dQ1                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            dQ2                   | dQ3                   |
                                      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                            CAL | BIT | CONF| CHK |
                                      0x0B, 0x00, 0x91, 0xB0
    };
    const uint32_t attitudeMessageCount = NUM_ELEMS( attitudeMessage );

    uart.RxData.Add( attitudeMessage, attitudeMessageCount );

    IMUDriver::EulerAngles displacement;
    bool success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, true );
    ASSERT_FLOAT_EQ( displacement.Roll, 3.14f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 1.57f );
    ASSERT_FLOAT_EQ( displacement.Yaw, -1.047f );
    ASSERT_EQ( displacement.Singularity, false );

    IMUDriver::EulerAngles velocity;
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, true );
    ASSERT_FLOAT_EQ( velocity.Roll, 1.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 0.5f );
    ASSERT_FLOAT_EQ( velocity.Yaw, -1.0f );
    ASSERT_EQ( velocity.Singularity, false );

    // Use the mock USARTDriver to fake the IMUFP Message
    // CPU Temp, Raw Angular Velocity, Magnetic field and Time
    // are not populated as we don't read them!
    //
    //                         | Header  | Len | dev | ID  | CPU Temp              |
    uint8_t imuFPMessage[] = { 0xAE, 0xAE, 0x30, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00,
        //                         d2X (-9.81)           | d2Y (4.72)            |
                                   0xc3, 0xf5, 0x1c, 0xc1, 0x3d, 0x0a, 0x97, 0x40,
        //                         d2Z (9.81)            | dPHI                  |
                                   0xc3, 0xf5, 0x1c, 0x41, 0x00, 0x00, 0x80, 0x00,
        //                         dTHE                  | dPSI                  |
                                   0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x80, 0x00,
        //                         BX                    | BY                    |
                                   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                         BZ                    | SPARE                 |
                                   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        //                         Time                  | CHK |
                                   0x0B, 0x00, 0x91, 0xB0, 0x6B
    };
    const uint32_t imuFPMessageCount = NUM_ELEMS( imuFPMessage );

    uart.RxData.Add( imuFPMessage, imuFPMessageCount );

    IMUDriver::VesselAxes acceleration;
    success = vru.ReadAcceleration( acceleration );
    ASSERT_EQ( success, true );
    ASSERT_FLOAT_EQ( acceleration.X, -9.81f );
    ASSERT_FLOAT_EQ( acceleration.Y, 4.72f );
    ASSERT_FLOAT_EQ( acceleration.Z, 9.81f );

    const uint32_t ExpiryTicks = 3000;
    MockSystemTick::Wait( ExpiryTicks );
    vru.UpdateAll();
    // It should be missing now
    ASSERT_EQ( vru.Status(), ErrorAgain );

    // Pick random initial values and check that they're not modified at all
    displacement = { 100000.0f, 0.002f, 0.1f, true };
    success = vru.ReadAngularDisplacement( displacement );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( displacement.Roll, 100000.0f );
    ASSERT_FLOAT_EQ( displacement.Pitch, 0.002f );
    ASSERT_FLOAT_EQ( displacement.Yaw, 0.1f );
    ASSERT_EQ( displacement.Singularity, true );

    velocity = { 10.0f, 5.2f, 0.09f, false };
    success = vru.ReadAngularVelocity( velocity );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( velocity.Roll, 10.0f );
    ASSERT_FLOAT_EQ( velocity.Pitch, 5.2f );
    ASSERT_FLOAT_EQ( velocity.Yaw, 0.09f );
    ASSERT_EQ( velocity.Singularity, false );

    acceleration = { -0.05f, 0.92f, -9.81f };
    success = vru.ReadAcceleration( acceleration );
    ASSERT_EQ( success, false );
    ASSERT_FLOAT_EQ( acceleration.X, -0.05f );
    ASSERT_FLOAT_EQ( acceleration.Y, 0.92f );
    ASSERT_FLOAT_EQ( acceleration.Z, -9.81f );
}