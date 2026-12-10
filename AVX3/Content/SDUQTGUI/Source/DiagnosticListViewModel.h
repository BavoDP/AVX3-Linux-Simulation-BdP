/// The ViewModel for DiagnosticList
///

#pragma once

#include "CollectionViewModel.h"
#include "Types.h"
#include <QString>

namespace AVX3
{
    class DiagnosticListViewModel : public CollectionViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QString title READ title NOTIFY titleChanged )
        Q_PROPERTY( QList<QString> labelList READ labelList NOTIFY labelListChanged )
        Q_PROPERTY( QList<QString> valueList READ valueList NOTIFY valueListChanged )
        Q_PROPERTY( int currentPageIndex READ currentPageIndex NOTIFY currentPageIndexChanged )
        Q_PROPERTY( int pageCount READ pageCount NOTIFY pageCountChanged )

    public:
        DiagnosticListViewModel();

        QString title() { return _title; }
        QList<QString> labelList() { return _labelList; }
        QList<QString> valueList() { return _valueList; }
        int currentPageIndex() { return _currentPageIndex; }
        int pageCount() { return _pageCount; }

    signals:

        void titleChanged();
        void labelListChanged();
        void valueListChanged();
        void currentPageIndexChanged();
        void pageCountChanged();

    protected:
        /// @see ViewModel::Populate
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        //  This should be kept align with the MaximumDiagnosticItemsCount in DiagnosticsModel::DiagnosticList
        static const int _MaxItems = 6;

        QString _title;
        QList<QString> _labelList;
        QList<QString> _valueList;
        int _currentPageIndex;
        int _pageCount;
    };

}
