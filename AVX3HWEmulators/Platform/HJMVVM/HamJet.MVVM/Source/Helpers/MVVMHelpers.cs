using System;
using System.Windows;

namespace HamJet.MVVM.Helpers
{
    public interface IMVVMHelpers
    {
        abstract void InvokeOnUIThread( Action action );
    }

    public class MVVMHelpers : IMVVMHelpers
    {
        /// <summary>
        /// Runs the action on the UI thread.
        ///
        /// Callers on the UI thread run inline, so ordering is unchanged for them. Callers on any other
        /// thread post the action and continue without waiting: a blocking Invoke would stall the calling
        /// thread until the UI thread is free, which deadlocks whenever the UI thread is itself waiting
        /// </summary>
        public void InvokeOnUIThread( Action action )
        {
            var dispatcher = Application.Current?.Dispatcher ?? throw new InvalidOperationException( "The UI thread is not available." );

            dispatcher.BeginInvoke( action );
        }
    }
}
