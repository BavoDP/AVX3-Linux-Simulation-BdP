/// The ViewModel for a Collection.
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include <QList>
#include <QString>

namespace AVX3
{
    class CollectionViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int count READ count NOTIFY countChanged )
        Q_PROPERTY( int cursor READ cursor NOTIFY cursorChanged )

    public:
        CollectionViewModel( const char *pname );

        int count() { return _count; }

        int cursor() { return _cursor; }

    signals:
        void countChanged();
        void cursorChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        int _count;
        int _cursor;
    };
}
