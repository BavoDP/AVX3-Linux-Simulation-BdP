using System;
#if WINDOWS
using System.Windows.Threading;
#endif

namespace HamJet.IPC
{
    public static class EventHandlerExtensions
    {
        public static void SignalEvent<T>( this EventHandler<T> eventHandler, object sender, T eventArgs )
            where T : EventArgs
        {
            if ( eventHandler != null )
            {
                Delegate[] delegates = eventHandler.GetInvocationList();

                foreach ( EventHandler<T> eventHandlerDelegate in delegates )
                {

#if WINDOWS
                    if ( ( eventHandlerDelegate.Target is DispatcherObject dispatcherObject ) &&
                         ( dispatcherObject.CheckAccess() == false ) )
                    {
                        // Invoke eventHandler delegate in the target dispatcher's thread
                        dispatcherObject.Dispatcher.Invoke( DispatcherPriority.DataBind, eventHandlerDelegate, sender, eventArgs );
                    }
                    else
#endif
                    {
                        // Invoke eventHandler delegate in this thread
                        eventHandlerDelegate( sender, eventArgs );
                    }
                }
            }
        }
    }
}
