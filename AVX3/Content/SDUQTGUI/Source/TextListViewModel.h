/// The ViewModel for pages with text on them.
///
/// @file TextListViewModel.h
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include <QUrl>
#include <QList>
#include <QString>

namespace AVX3
{
    class TextListViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::MenuBackground background READ background CONSTANT )
        Q_PROPERTY( int itemsPerPage READ itemsPerPage CONSTANT )
        Q_PROPERTY( QString title READ title NOTIFY titleChanged )
        Q_PROPERTY( QList<QString> textList READ textList NOTIFY textListChanged )
        Q_PROPERTY( int textListCount READ textListCount NOTIFY textListCountChanged )
        Q_PROPERTY( int cursor READ cursor NOTIFY cursorChanged )

    public:
        TextListViewModel( const char *pname, SDUGUITypes::MenuBackground backgroundColour, QString title);

        SDUGUITypes::MenuBackground background() { return _BackgroundColour; }

        int itemsPerPage() { return _ItemsPerPage; }

        QString title() { return _title; }

        QList<QString> textList() { return _textList; }

        int textListCount() { return _textListCount; }

        int cursor() { return _cursor; }

    signals:
        void titleChanged();

        void textListChanged();

        void textListCountChanged();

        void cursorChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

        /// Set the title of this Text Page
        ///
        void SetTitle( QString& title );

        /// Set the text item at an index
        ///
        void SetTextItem( int32_t index, const QString& text );

        /// Set the item count
        ///
        void SetItemCount( int32_t count );

        static const int _MaxTextItems = 200;

    private:
        static const int _ItemsPerPage = 5;

        const SDUGUITypes::MenuBackground _BackgroundColour;

        QString _title;

        QList<QString> _textList;

        int32_t _textListCount;
        int32_t _cursor;
        int32_t _offset;
    };
}
