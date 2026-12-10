/// The ViewModel for the Wifi Passcode Screen
///

#pragma once

#include "ViewModel.h"
#include <QObject>

namespace AVX3
{
    class PasscodeViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QList<int> digit READ digit NOTIFY digitChanged )
        Q_PROPERTY( int cursor READ cursor NOTIFY cursorChanged )
        Q_PROPERTY( bool showPrompt READ showPrompt NOTIFY showPromptChanged )
        Q_PROPERTY( int digitCount READ digitCount CONSTANT )
        Q_PROPERTY( QString title READ title CONSTANT )
        Q_PROPERTY( QString promptText READ promptText CONSTANT )

    public:
        PasscodeViewModel( const char* pname, int32_t digitCount, const char* title, const char* promptText );

        QList<int> digit() { return _digit; }

        int cursor() { return _cursor; }

        bool showPrompt() { return _prompt; }

        int digitCount() { return _DigitCount; }

        QString title() { return QString::fromStdString( _Title ); }

        QString promptText() { return QString::fromStdString( _PromptText ); }

    signals:
        void digitChanged();

        void cursorChanged();

        void showPromptChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char* argv[] );

    private:
        static const int32_t _BlankDigitValue = 10;

        int32_t _cursor;
        int32_t _prompt;
        const int32_t _DigitCount;
        const char* _Title;
        const char* _PromptText;

        QList<int> _digit;
    };
}
