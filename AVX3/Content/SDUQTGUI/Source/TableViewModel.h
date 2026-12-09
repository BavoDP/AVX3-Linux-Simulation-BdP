/// The ViewModel for a Table.
///

#pragma once

#include "CollectionViewModel.h"
#include "Types.h"
#include <QList>
#include <QString>

namespace AVX3
{
    class TableViewModel : public CollectionViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QList<QString> row0 READ row0 NOTIFY row0Changed )
        Q_PROPERTY( QList<QString> row1 READ row1 NOTIFY row1Changed )

    public:
        TableViewModel( const char *pname );

        QList<QString> row0() { return _row0; }

        QList<QString> row1() { return _row1; }

    signals:
        void row0Changed();
        void row1Changed();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        static constexpr int _MaximumColumnCount = 150;
        static constexpr int _rowCount = 2;

        // Note: Each index represents the same row on a different item.
        // PENDING: Currently hardcoded to two rows per item. Unsure how QML handles QList<QList<QString>>.
        QList<QString> _row0;
        QList<QString> _row1;
    };
}
