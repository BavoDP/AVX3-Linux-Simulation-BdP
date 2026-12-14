/// Template class for attributes of GUI widgets
///
/// @file   GUIAttribute.h
/// @date   15/08/16
///

#pragma once

// Includes
#include <stdint.h>
#include <stdio.h>
#include <type_traits>
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Timing/SystemTick.h"

#include "GUIManager.h"

// Defines

// Types

namespace AVX3 {

// Format takes a C++ type as a template parameter, and will return the string formatter for that type
// Example usage: StringHelper::Format( pinto, _MaxSize, Format::Get<uint32_t>(), value);
// PENDING: Potentially move into StringHelpers?
template<typename T>
constexpr const char* Format();

template<>
inline constexpr const char* Format<bool>()
{
    return ( "%d" );
}

template<>
inline constexpr const char* Format<char*>()
{
    return ( "\"%s\"" );
};

template<>
inline constexpr const char* Format<const char*>()
{
    return ( "\"%s\"" );
};

template<>
inline constexpr const char* Format<uint8_t>()
{
    return ( "%u" );
};

template<>
inline constexpr const char* Format<int8_t>()
{
    return ( "%d" );
};

template<>
inline constexpr const char* Format<uint32_t>()
{
    return ( "%u" );
};

template<>
inline constexpr const char* Format<int32_t>()
{
    return ( "%d" );
};

template<>
inline constexpr const char* Format<double>()
{
    return ( "%lf" );
};

class BaseGUIAttribute
{
public:
    /// Set the driver for all GUI Pipes
    ///
    static void Init( HamJet::Drivers::PipeDriver& guiPipe );

    BaseGUIAttribute( const char* pparentName, const char* pattributeName );

    /// Return the last time this attribute was changed.
    ///
    uint32_t LastChanged();

    /// Sends the current value to the GUI process
    /// May be overriden by inheriting classes.
    ///
    /// @return     Whether the GUI process acknowledged the change
    ///
    virtual bool NotifyChanged();

protected:
    /// Insert the value string for the given index into the commandBuffer at the initial offset
    /// Not all implementations use the index.
    /// Returns the number of characters inserted
    ///
    virtual uint32_t InsertValueString( uint8_t initialOffset, uint32_t index=0 ) = 0;

    uint32_t _commandLength;
    uint32_t _lastChanged;

    // 187 characters is the maximum string literal + 33 for protocol
    static constexpr uint32_t _MaxCommandLength = 220;
    char _commandBuffer[_MaxCommandLength];

    // One instance for ALL GUI Attributes, set on Init
    static HamJet::Drivers::PipeDriver* _pdriver;
};

template <typename T>
class GUIAttribute : public BaseGUIAttribute
{
public:
    GUIAttribute<T>( const char* parentName, const char* attrName, T initial ) :
        BaseGUIAttribute( parentName, attrName ),
        _value( initial )
    {}

    /// Get the current value of the attribute
    ///
    T Value() const { return _value; }

    /// Set the value of the attribute. The value will not be pushed to the GUI until NotifyChanged is called.
    ///
    /// @return     Whether the Set resulted in a change
    ///
    bool SetValue( T value )
    {
        T prior = _value;
        _value = value;
        if (_value != prior)
        {
            _lastChanged = HamJet::RTE::Timing::SystemTick::GetTickCount();
            // We could return NotifyChanged() here to maximise responsiveness, however with many attributes
            // this causes the pipe to be a bottleneck, resulting in the opposite effect
            return true;
        }
        else
        {
            return false;
        }
    }

private:
    uint32_t InsertValueString( uint8_t initialOffset, uint32_t index=0 ) override
    {
        // Only one value
        (void)index;
        if constexpr ( std::is_enum_v<T> )
        {
            // Enums go on the wire as if they are their underlying type.
            using U = std::underlying_type_t<T>;
            return HamJet::RTE::Utilities::StringHelper::Format( ( _commandBuffer + initialOffset ),
                                                                 ( _MaxCommandLength - initialOffset ),
                                                                 Format<U>(),
                                                                 static_cast<U>( _value ) );
        }
        else
        {
            return HamJet::RTE::Utilities::StringHelper::Format( ( _commandBuffer + initialOffset ),
                                                                 ( _MaxCommandLength - initialOffset ),
                                                                 Format<T>(),
                                                                 _value );
        }
    }

    T _value;

};

template <typename T, uint32_t C>
class GUIAttributeList : public BaseGUIAttribute
{
public:
    // Note that each item will be "<attrName>i". If the actual attrName needs to be "text_0" then
    // the attrName should be "text_"
    GUIAttributeList<T, C>( const char* parentName, const char* attrName, T initial ) :
        BaseGUIAttribute( parentName, attrName ),
        _initial( initial )
    {
        for ( uint32_t i = 0; i < C; i++ )
        {
            _values[i] = _initial;
        }
    }

    /// A reimplementation of BaseGUIAttribute::NotifyChanged that sends all values
    /// Returns true if at least one attribute was sent successfully.
    ///
    bool NotifyChanged() override
    {
        bool atLeastOneSent = false;
        for ( uint32_t i = 0; i < C; i++ )
        {
            uint32_t sent = 0;
            uint32_t offset = _commandLength;
            offset += HamJet::RTE::Utilities::StringHelper::Format( _commandBuffer + offset, ( _MaxCommandLength - offset ), "%u ", i );
            offset += InsertValueString( offset, i );
            offset += HamJet::RTE::Utilities::StringHelper::Format( _commandBuffer + offset, ( _MaxCommandLength - offset ), "\n" );
            // Add the sequence number in the space at the start
            // Remove the null terminator Format will put where we want a space
            uint32_t sequence = HamJet::RTE::Utilities::StringHelper::Format( _commandBuffer, 3, "%02X", GUIManager::NextSequenceNumber() );
            _DEBUG_ASSERT_( sequence == 2 );
            _commandBuffer[2] = ' ';
            if ( _pdriver != nullptr )
            {
                sent = _pdriver->Write( (const uint8_t*)_commandBuffer, offset );
            }
            else
            {
                // Something has tried to NotifyChanged before we've been initialised
                // with a PipeDriver
                _DEBUG_ASSERT_( false );
            }
            if ( sent == offset )
            {
                GUIManager::RegisterCommand();
                atLeastOneSent = true;
            }
            else
            {
                // Do nothing
            }
        }
        return atLeastOneSent;
    }

    /// Get the current value of the attribute
    ///
    T Value(uint32_t index)
    {
        if ( index >= C )
        {
            return _initial;
        }
        else
        {
            return _values[index];
        }
    }

    /// Set the value of the attribute. The value will not be pushed to the GUI until NotifyChanged is called.
    ///
    /// @return     Whether the Set resulted in a change
    ///
    bool SetValue( uint32_t index, T value )
    {
        if ( index >= C )
        {
            return false;
        }
        else
        {
            T prior = _values[index];
            _values[index] = value;
            if ( _values[index] != prior )
            {
                _lastChanged = HamJet::RTE::Timing::SystemTick::GetTickCount();
                // We could return NotifyChanged() here to maximise responsiveness, however with many attributes
                // this causes the pipe to be a bottleneck, resulting in the opposite effect
                return true;
            }
            else
            {
                return false;
            }
        }
    }

private:
    uint32_t InsertValueString( uint8_t initialOffset, uint32_t index=0 ) override
    {
        if ( index >= C )
        {
            return 0;
        }
        if constexpr ( std::is_enum_v<T> )
        {
            // Enums go on the wire as if they are their underlying type.
            using U = std::underlying_type_t<T>;
            return HamJet::RTE::Utilities::StringHelper::Format( ( _commandBuffer + initialOffset ),
                                                                 ( _MaxCommandLength - initialOffset ),
                                                                 Format<U>(),
                                                                 static_cast<U>( _values[index] ) );
        }
        else
        {
            return HamJet::RTE::Utilities::StringHelper::Format( ( _commandBuffer + initialOffset ),
                                                                 ( _MaxCommandLength - initialOffset ),
                                                                 Format<T>(),
                                                                 _values[index] );
        }
    }
    const T _initial;
    T _values[C];
};

}
