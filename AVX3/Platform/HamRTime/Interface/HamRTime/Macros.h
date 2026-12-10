/// Generic global macros.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Architecture.h"


// Defines & Macros

/// Computes the number of elements of an array
///
/// PENDING - This is duplicated in HJDataUtilities/DataHelpers.h.
///           This version should be removed, but that can't happen until
///           WPA2Passkey, MeanFilter & MovingAverageFilter are moved out of HamRTime
#define NUM_ELEMS(a)    ((uint32_t )(sizeof(a) / sizeof(a[0])))

/// Returns the given value aligned to the specified boundary.
/// E.g. ALIGN(3, 8) returns 8; ALIGN(15, 4) returns 16
/// ALIGN(0, boundary) always returns 0, 'boundary' cannot be '0'
///
/// PENDING - This is duplicated in HJDataUtilities/DataHelpers.h.
///           This version should be removed, but that can't happen until
///           List is moved out of HamRTime
#define ALIGN(x, boundary)      ((((x) + (boundary) - 1) / (boundary)) * (boundary))

/// Provides a means of passing arguments with commas in them to macros.
/// E.g. Foo<int, int> cannot be used in a macro as the comma gets the expansion all confused
/// This can successfully be used in a macro as COMPLEX_ARG( Foo<int, int> )
#define COMPLEX_ARG(...) __VA_ARGS__


// Types

// Global data

// Functions
