/// The ViewModel for submenus in the System Menu
/// Just like a TextList (and is identical over the wire)
/// but with an extra Icon and Adjustment classification for display purposes.
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class SubmenuViewModel : public TextListViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QUrl icon READ icon CONSTANT )
        Q_PROPERTY( bool isAdjustment READ isAdjustment CONSTANT )

    public:
        SubmenuViewModel( const char *pname, SDUGUITypes::MenuBackground backgroundColour, QString title,
                          const QUrl icon, bool isAdjustment ) :
            TextListViewModel( pname, backgroundColour, title ),
            _Icon( icon ),
            _IsAdjustment( isAdjustment )
        {
        }

        QUrl icon() { return _Icon; }

        bool isAdjustment() { return _IsAdjustment; }

    private:
        const QUrl _Icon;
        const bool _IsAdjustment;
    };
}