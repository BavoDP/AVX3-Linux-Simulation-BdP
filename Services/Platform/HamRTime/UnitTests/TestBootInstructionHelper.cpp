/// Test the Boot Instruction Helper class.
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Utilities/BootInstructionHelper.h"

#define NUM_ENTRIES(x)  (sizeof(x)/sizeof(x[0]))

using namespace HamJet::RTE::Utilities::BootInstructionHelper;

class TestBootInstructionHelper : public testing::Test
{
public:
    void SetUp()
    {
    };

    void TearDown()
    {
    };

protected:
    // Boot Instruction format is:
    //  bootInstruction[0] = Instruction Code + Check as [IIII ~(IIII)]
    //  bootInstruction[1] = Instruction Qualifier
    //  bootInstruction[2] = Optional 4-bits of Data + Extra Data Length as [dddd LLLL]
    //      ... optional Extra Data bytes ...
    //  bootInstruction[3 + Extra Data Length] = ~(bootInstruction[2])
    uint8_t _validBootInstruction1[4] = { 0b11110000, 0b10101111, 0b11000000, 0b00111111 };
    uint8_t _validBootInstruction2[6] = { 0b00001111, 0b01111100, 0b10010010, 0b11111111, 0b00000000, 0b01101101 };
    uint8_t _validBootInstruction3[4] = { 0b00111100, 0b01001100, 0b00000000, 0b11111111 };

    // Instruction Code + Check is INVALID
    uint8_t _invalidBootInstruction1[4] = { 0b10110000, 0b10101111, 0b11000000, 0b00111111 };
    // End Data + Check is at the wrong place! Not at the end.
    uint8_t _invalidBootInstruction2[6] = { 0b00001111, 0b01111100, 0b10010010, 0b01101101, 0b11111111, 0b00000000 };
    // End Data + Check is INVALID
    uint8_t _invalidBootInstruction3[4] = { 0b00111100, 0b01001100, 0b00000000, 0b11000011 };
};

TEST_F( TestBootInstructionHelper, TestCountBootInstructionsLength )
{
    // WHEN1: Construct a valid instruction set then count the length.
    // THEN1: Return the correct length
    // WHEN2: Append an INVALID instruction
    // THEN2: Return the length ending on the last valid instruction
    // WHEN3: Append a valid instruction
    // THEN3: Return the length ending on the last valid instruction
    // WHEN4: The End Of Instructions is pointing to the middle of the last valid instruction
    // THEN4: Return the length ending on the last valid instruction before End Of Instructions
    // WHEN5: Start and End of instrutions are nullptr
    // THEN5: Return 0

    uint_fast8_t instruction1Length = NUM_ENTRIES( _validBootInstruction1 );
    uint_fast8_t instruction2Length = NUM_ENTRIES( _validBootInstruction2 );
    uint_fast8_t instruction3Length = NUM_ENTRIES( _validBootInstruction3 );
    // WHEN1
    // Chill! It is in a unit test!
    uint8_t* pbootInstructions = new uint8_t[instruction1Length +
                                            instruction2Length +
                                            instruction3Length];
    memcpy( pbootInstructions, _validBootInstruction1, instruction1Length );
    memcpy( pbootInstructions + instruction1Length, _validBootInstruction2, instruction2Length );
    memcpy( pbootInstructions + instruction1Length + instruction2Length, _validBootInstruction3, instruction3Length );

    uint_fast8_t bootInstructionsLength = instruction1Length + instruction2Length + instruction3Length;
    EXPECT_EQ( CountBootInstructionsLength( pbootInstructions, pbootInstructions + bootInstructionsLength - 1 ),
               bootInstructionsLength );

    // WHEN2
    uint_fast8_t instruction4Length = NUM_ENTRIES( _invalidBootInstruction1 );
    bootInstructionsLength += instruction4Length;
    pbootInstructions = ( uint8_t* )realloc( pbootInstructions, bootInstructionsLength );
    memcpy( pbootInstructions + bootInstructionsLength - instruction4Length, _invalidBootInstruction1, instruction4Length );

    EXPECT_EQ( CountBootInstructionsLength( pbootInstructions, pbootInstructions + bootInstructionsLength - 1 ),
               bootInstructionsLength - instruction4Length );

    // WHEN3
    uint_fast8_t instruction5Length = NUM_ENTRIES( _validBootInstruction3 );
    bootInstructionsLength += instruction5Length;
    pbootInstructions = (uint8_t*)realloc( pbootInstructions, bootInstructionsLength );
    memcpy( pbootInstructions + bootInstructionsLength - instruction5Length, _validBootInstruction3, instruction5Length );

    EXPECT_EQ( CountBootInstructionsLength( pbootInstructions, pbootInstructions + bootInstructionsLength - 1 ),
               bootInstructionsLength - instruction4Length - instruction5Length );

    // WHEN4
    uint8_t* pinTheMiddleOfTheThirdInstruction = pbootInstructions + instruction1Length + instruction2Length + 1;
    EXPECT_EQ( CountBootInstructionsLength( pbootInstructions, pinTheMiddleOfTheThirdInstruction ),
               bootInstructionsLength - instruction4Length - instruction5Length - instruction3Length );

    // WHEN5
    EXPECT_EQ( CountBootInstructionsLength( nullptr, nullptr ), 0 );
}

TEST_F( TestBootInstructionHelper, TestFindBootInstruction )
{
    // WHEN1: Build an instruction set with {valid, valid, valid, invalid, valid} instructions.
    //        Find the first instruction using its code and qualifier.
    // THEN1: Return the location at the start of the first instruction.
    // WHEN2: Find the third instruction using its code and qualifier.
    // THEN2: Return the location at the start of the third instruction.
    // WHEN3: Find using new code and qualifier.
    // THEN3: Return the location at the beginnig of the first invalid instruction.
    // WHEN4: Find using new code and qualifier within the first 3 instructions.
    // THEN4: Return the location at the end of the third instruction.
    // WHEN4: Find the same instruction in WHEN4 with nullptr strat and end.
    // THEN4: Return false and location is left unmodified.

    uint_fast8_t instruction1Length = NUM_ENTRIES( _validBootInstruction1 );
    uint_fast8_t instruction2Length = NUM_ENTRIES( _validBootInstruction2 );
    uint_fast8_t instruction3Length = NUM_ENTRIES( _validBootInstruction3 );
    uint_fast8_t instruction4Length = NUM_ENTRIES( _invalidBootInstruction2 );
    uint_fast8_t instruction5Length = NUM_ENTRIES( _validBootInstruction3 );
    // WHEN1
    // Chill! It is in a unit test!
    uint8_t* pbootInstructions = new uint8_t[instruction1Length +
                                             instruction2Length +
                                             instruction3Length +
                                             instruction4Length +
                                             instruction5Length];
    memcpy( pbootInstructions, _validBootInstruction1, instruction1Length );
    memcpy( pbootInstructions + instruction1Length, _validBootInstruction2, instruction2Length );
    memcpy( pbootInstructions + instruction1Length + instruction2Length, _validBootInstruction3, instruction3Length );
    memcpy( pbootInstructions + instruction1Length + instruction2Length + +instruction3Length,
            _invalidBootInstruction2, instruction4Length );
    memcpy( pbootInstructions + instruction1Length + instruction2Length + instruction3Length + instruction4Length,
            _validBootInstruction3, instruction5Length );

    uint_fast8_t bootInstructionsLength = instruction1Length + instruction2Length + instruction3Length +
                                          instruction4Length + instruction5Length;

    uint8_t* plocation = nullptr;
    EXPECT_TRUE( FindBootInstruction( _validBootInstruction1[0], _validBootInstruction1[1], plocation,
                                                pbootInstructions, pbootInstructions + bootInstructionsLength - 1 ) );

    EXPECT_EQ( plocation, pbootInstructions );

    // WHEN2
    plocation = nullptr;
    EXPECT_TRUE( FindBootInstruction( _validBootInstruction3[0], _validBootInstruction3[1], plocation,
                                                pbootInstructions, pbootInstructions + bootInstructionsLength - 1 ) );
    EXPECT_EQ( plocation, pbootInstructions + instruction1Length + instruction2Length );

    // WHEN3
    plocation = nullptr;
    EXPECT_FALSE( FindBootInstruction( 0b10101011, 0b11001110, plocation,
                                                pbootInstructions, pbootInstructions + bootInstructionsLength - 1 ) );
    EXPECT_EQ( plocation, pbootInstructions + bootInstructionsLength - instruction5Length - instruction4Length );

    // WHEN4
    plocation = nullptr;
    uint8_t* pendOfTheThirdInstruction = pbootInstructions + instruction1Length + instruction2Length + instruction3Length - 1;
    EXPECT_FALSE( FindBootInstruction( 0b10101011, 0b11001110, plocation,
                                                pbootInstructions, pendOfTheThirdInstruction ) );
    EXPECT_EQ( plocation, pendOfTheThirdInstruction );

    // WHEN5
    plocation = nullptr;
    EXPECT_FALSE( FindBootInstruction( 0b10101011, 0b11001110, plocation,
                                                              nullptr, nullptr ) );
    EXPECT_EQ( plocation, nullptr );
}