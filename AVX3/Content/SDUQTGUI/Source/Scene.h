/// The Scene, containing all ViewModels for this GUI
///

#pragma once

#include "MainViewModel.h"
#include "MainAreaViewModel.h"
#include "IndicatorAreaViewModel.h"
#include "SoftkeyAreaViewModel.h"

#include <QQmlContext>


namespace AVX3
{
    class Scene
    {
    public:
        Scene( bool frameless, QString splashScreenImagePath, bool enableFPSCounter );

        void SetContexts( QQmlContext* pcontext );

    private:
        MainViewModel _main;
        MainAreaViewModel _mainArea;
        IndicatorAreaViewModel _indicatorArea;
        SoftkeyAreaViewModel _softkeyArea;
    };
}
