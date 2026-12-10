/// Abstract base class for Inputs
/// May be user input ie a button, or may be something internal to the system
///
/// The important thing is that an Input only has InputState states.
///
/// @file   Input.h
/// @date   20/05/16
///

#ifndef __INPUT_H__
#define __INPUT_H__

// Includes

// Defines

// Types
namespace AVX3
{
enum class InputState
{
        Inactive = 0,
        Active,
        Invalid,
        Unknown
};

class Input
{
public:
    virtual InputState Get() = 0;
};
} // namespace AVX3


// Global data

// Macros

// Functions

#endif // __INPUT_H__