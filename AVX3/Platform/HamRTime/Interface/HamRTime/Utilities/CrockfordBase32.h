/// A Base32 codec implemented using the Crockford standard.
/// https://www.crockford.com/base32.html
///
/// Base 32 is a textual 32-symbol notation for expressing numbers in a form that can be conveniently and accurately transmitted between
/// humans and computer systems. It can be used for out of band communication of public keys.
/// The encoding scheme is required to
/// Be human readable and machine readable.
/// Be compact. Humans have difficulty in manipulating long strings of arbitrary symbols.
/// Be error resistant. Entering the symbols must not require keyboarding gymnastics.
/// Be pronounceable. Humans should be able to accurately transmit the symbols to other humans using a telephone.
///
/// We chose this standard instead of rfc4648 as this may be customer facing and avoids the possibility of certain obscenities
/// containing the letter 'U' from appearing.
/// It also contains provisions for a check character which is convenient.
///

#pragma once

#include "stdint.h"

namespace HamJet {
namespace RTE {
namespace Utilities {
namespace CrockfordBase32
{
    /// A 32 bit number in base 32 encoding requires 7 symbols (5 bits per symbol).
    constexpr uint32_t SymbolCount = 7;
    /// +1 for the check symbol, and +1 for the null terminator
    constexpr uint32_t BufferSize = SymbolCount + 2;
    // We always expect to be given a buffer of exactly the correct size.
    using Buffer = char[BufferSize];

    /// Encode the 32 bit value into the provided output buffer.
    /// Note that this will automatically include the checksum and null terminator.
    /// It will always completely fill the buffer.
    ///
    void Encode( uint32_t input, Buffer& output );

    /// Decode the given buffer.
    /// Note that it will also correctly handle expected substitution errors, such as
    /// 0/O, i/I/l/1, and is case insensitive.
    ///
    /// Will decode the entire buffer, so an entire buffer must be supplied (with leading 0s if required).
    /// Will return false if the checksum fails, if the data given is incomplete (early null terminator),
    /// if extra data is given (no null terminator), or if there are invalid characters in the data.
    /// In this case the output will be set to 0.
    ///
    bool Decode( const Buffer& input, uint32_t& output );
}

}
}

}
