using System.Collections.Generic;

namespace HamJet.MVVM
{
    /// <summary>
    ///  A service to supress anoying items that are undesireably always drown on top
    ///  of other elements, for example ViewModels bound to Windows Forms based controls
    ///  ( see https://docs.microsoft.com/en-us/dotnet/framework/wpf/advanced/layout-considerations-for-the-windowsformshost-element#z-order ).
    ///
    ///  Items that are always on top must be registered with this class, and must
    ///  implement ISupressable. It is assumed that the implementation of IsSupressed
    ///  is such that setting it to true will cause the item to not be shown.
    ///
    ///  Items such as dialogues that are intended to be "on top" over the normal view elements
    ///  should call "RequestSupression" when they open, and "CancelSupressionRequest" when they close.
    /// </summary>
    public static class AlwaysOnTopSupressionService

    {
        private static List<ISupressable> _alwaysOnTopItems = new List<ISupressable>();
        private static int _supressionRequestCount = 0;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static void RegisterAlwaysOnTopItem( ISupressable item )
        {
            lock ( _alwaysOnTopItems )
            {
                _alwaysOnTopItems.Add( item );
            }
        }

        public static void RequestSupression()
        {
            lock ( _alwaysOnTopItems )
            {
                if ( _supressionRequestCount == 0 )
                {
                    AlwaysOnTopSupressionService.Supress();
                }
                _supressionRequestCount++;
            }
        }

        public static void CancelSupressionRequest()
        {
            lock ( _alwaysOnTopItems )
            {
                if ( _supressionRequestCount > 0 )
                {
                    _supressionRequestCount--;
                }
                if ( _supressionRequestCount == 0 )
                {
                    AlwaysOnTopSupressionService.UnSupress();
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static void Supress()
        {
            foreach ( var item in _alwaysOnTopItems )
            {
                item.IsSupressed = true;
            }
        }

        private static void UnSupress()
        {
            foreach ( var item in _alwaysOnTopItems )
            {
                item.IsSupressed = false;
            }
        }
    }
}
