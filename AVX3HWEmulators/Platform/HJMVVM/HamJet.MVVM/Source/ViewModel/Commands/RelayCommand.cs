using System;
using System.Diagnostics;
using System.Windows.Input;
using System.Threading.Tasks;

namespace HamJet.MVVM.ViewModel
{
    /// <summary>
    /// A command whose sole purpose is to relay its functionality to other
    /// objects by invoking delegates. The default return value for the CanExecute
    /// method is 'true'.
    /// </summary>
    public class RelayCommand : ICommand
    {
        protected readonly Action<object> _execute;
        protected readonly Predicate<object> _canExecute;

        /// <summary>
        /// Creates a new command that can always execute.
        /// </summary>
        /// <param name="execute">The execution logic.</param>
        public RelayCommand( Action<object> execute )
            : this( execute, null )
        {
        }

        /// <summary>
        /// Creates a new command.
        /// </summary>
        /// <param name="execute">The execution logic.</param>
        /// <param name="canExecute">The execution status logic.</param>
        public RelayCommand( Action<object> execute, Predicate<object> canExecute )
        {
            if ( execute == null )
            {
                throw new ArgumentNullException( "execute" );
            }

            _execute = execute;
            _canExecute = canExecute;
        }

        ///////////////////////////////////////////////
        // ICommand Members
        ///////////////////////////////////////////////

        [DebuggerStepThrough]
        public bool CanExecute( object parameter )
        {
            return _canExecute == null ? true : _canExecute( parameter );
        }

        public event EventHandler CanExecuteChanged
        {
            add { CommandManager.RequerySuggested += value; }
            remove { CommandManager.RequerySuggested -= value; }
        }

        public virtual void Execute( object parameter )
        {
            _execute( parameter );
        }
    }

    /// <summary>
    /// A command whose sole purpose is to relay its functionality to other
    /// objects by invoking delegates. The delegate is invoked via Task.Run
    /// and therefore executes asynchronously
    /// </summary>
    public class RelayCommandViaTask : RelayCommand
    {

        /// <summary>
        /// Creates a new command.
        /// </summary>
        /// <param name="execute">The execution logic.</param>
        /// <param name="canExecute">The execution status logic. Optional. If Omitted, Task can always execute</param>
        public RelayCommandViaTask( Action<object> execute, Predicate<object> canExecute = null)
            : base( execute, canExecute )
        {
            if ( execute == null )
            {
                throw new ArgumentNullException( "execute" );
            }
        }

        ///////////////////////////////////////////////
        // ICommand Members
        ///////////////////////////////////////////////

        public override void Execute( object parameter )
        {
            Task.Run( () => { _execute( parameter ); } );
        }
    }

}
