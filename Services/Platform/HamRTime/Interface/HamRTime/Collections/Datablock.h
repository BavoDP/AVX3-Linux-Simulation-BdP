///
/// A Datablock object template
///

#pragma once

// Includes

// Defines & Macros

namespace HamJet {
namespace RTE {
namespace Collections
{
    // Types

    /// Non-templated interface so that IDatablockBuffer can have
    /// a pointer to a generic datablock
    ///
    struct IDatablock
    {
        /// @return  The capacity of the datablock in bytes.
        ///
        virtual uint32_t Capacity() const = 0;

        /// @return  The array of bytes provided as storage by the datablock.
        ///
        virtual uint8_t* Data() = 0;

    };

    /// A block of data of size C.
    ///
    template<uint32_t C>
    struct Datablock : IDatablock
    {
        /// @return  The capacity of the datablock in bytes.
        ///
        uint32_t Capacity() const override { return sizeof( _data ); }

        /// @return  The array of bytes provided as storage by the datablock.
        ///
        uint8_t* Data() override { return _data; }

    private:
        uint8_t _data[C];
    };

    // Global data

    // Macros

    // Functions

}
}
}
