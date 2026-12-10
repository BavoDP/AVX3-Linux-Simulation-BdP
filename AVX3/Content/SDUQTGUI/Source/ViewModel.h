/// A ViewModel is a QObject that is Populated from IPC message strings.
///

#pragma once

#include "Protocol.h"
#include <stdint.h>
#include <QObject>

namespace AVX3
{
    class ViewModel : public QObject
    {
    public:
        /// Populate a named value contained within the ViewModel with arguments from an IPC Message.
        ///
        virtual HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) = 0;

    protected:
        /// Convert an integer formatted char* argument into an integer variable.
        /// "changed" will have its value set based on whether the value of out changed.
        /// If there is an error, the value referenced by "changed" will be set to false
        ///
        HamJet::Protocols::GUIProtocol::IPCResult PopulateBool( bool& out, char* pstring, bool& changed );

        /// Convert an integer formatted char* argument into an integer variable.
        /// "changed" will have its value set based on whether the value of out changed.
        /// If there is an error, the value referenced by "changed" will be set to false
        ///
        HamJet::Protocols::GUIProtocol::IPCResult PopulateInt( int32_t& out, char *pstring, bool& changed );

        ///
        ///
        HamJet::Protocols::GUIProtocol::IPCResult PopulateQReal( qreal& out, char *pstring, bool& changed );

        /// Convert a char* argument into a QString variable.
        /// "changed" will have its value set based on whether the value of out changed.
        /// If there is an error, the value referenced by "changed" will be set to false
        ///
        HamJet::Protocols::GUIProtocol::IPCResult PopulateQString( QString& out, char *pstring, bool& changed );

        /// Convert an integer to a QString
        /// @param value - the integer
        /// @param pformat - Qt format string to convert the integer, e.g. "%1 kW"
        /// @param pinvalid - String to use if value is outside the valid range, e.g. "-"
        /// @param minimum - Minimum value which is considered valid
        /// @param maximum - Maximum value which is considered valid
        ///
        QString ToQString( int value, const char* pformat, const char* pinvalid, int minimum, int maximum );

        /// Convert an integer formatted char* argument into an enum variable, with a maximum count provided.
        /// If the integer is equal to or exceeds count, it will fail and return BadInteger.
        /// "changed" will have its value set based on whether the value of out changed.
        /// If there is an error, the value referenced by "changed" will be set to false
        ///
        template <typename T>
        HamJet::Protocols::GUIProtocol::IPCResult PopulateEnum( T& out, char *pstring, T count, bool& changed )
        {
            HamJet::Protocols::GUIProtocol::IPCResult result = HamJet::Protocols::GUIProtocol::IPCResult::Unknown;
            int32_t temp = static_cast<int32_t>( out );
            bool unused;
            result = PopulateInt( temp, pstring, unused );
            if ( temp >= static_cast<int32_t>( count ) )
            {
                result = HamJet::Protocols::GUIProtocol::IPCResult::BadInteger;
                changed = false;
            }
            else
            {
                changed = ( static_cast<T>( temp ) != out );
                out = static_cast<T>( temp );
            }
            return result;
        }
    };

}
