using System;
using System.Diagnostics;
using System.ComponentModel;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Collections.Generic;

using HamJet.Data.Utilities;

namespace HamJet.MVVM.ViewModel
{
    /// <summary>
    /// Base class for all ViewModel classes in the application.
    /// It provides support for property change notifications
    /// and has a DisplayName property.  This class is abstract.
    /// </summary>
    public abstract class BaseViewModel : INotifyPropertyChanged
    {

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        protected BaseViewModel()
        {
        }

        protected BaseViewModel( string displayName, string automationID = "" )
        {
            this.DisplayName = displayName;
            this.AutomationID = automationID;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Returns the user-friendly name of this object.
        /// Child classes can set this property to a new value,
        /// or override it to determine the value on-demand.
        /// </summary>
        public virtual string DisplayName
        {
            get;
            set => this.SetProperty( ref field, value );
        }

        public string AutomationID
        {
            get;
            set => this.SetProperty( ref field, value );
        }

        protected bool SetProperty<T>( ref T backingField, T value, [CallerMemberName] string propertyName = null )
        {
            if ( EqualityComparer<T>.Default.Equals( backingField, value ) )
            {
                return false;
            }

            backingField = value;
            PropertyChanged?.Invoke( this, new PropertyChangedEventArgs( propertyName ) );
            return true;
        }


        /// <summary>
        /// Returns the combined AutomationID string of this object and a child ID.
        /// For use in designated initialisation of a child View Model.
        /// </summary>
        /// <param name="childID">
        /// The Child
        /// </param>
        public string MakeChildAutoID( string childID ) => MakeAutoID( this.AutomationID, childID );

        /// <summary>
        /// Returns the combined AutomationID string of any number of IDs.
        /// For use in Automatable object constructors.
        /// </summary>
        /// <param name="ids">Variable number of string inputs to create the AutoID from.</param>
        public static string MakeAutoID( params string[] ids )
        {
            return string.Join( ".", string.Join( ".", ids ).Split( '.' ).Select(
                block => block.ToPascalCase() ) ).RemoveFromStart( "." ).RemoveFromEnd( "." );
        }

        ////////////////////////////////////////////////////////////////////////
        // INotifyPropertyChanged Members
        ////////////////////////////////////////////////////////////////////////

        /// <summary>
        /// Raised when a property on this object has a new value.
        /// </summary>
        public event PropertyChangedEventHandler PropertyChanged;

        /// <summary>
        /// Raises this object's PropertyChanged event.
        /// If called from within a property setter there is no need to specify the propertyName - the CallerMemberName attribute will populate it
        /// </summary>
        /// <param name="propertyName">The property that has a new value.</param>
        public virtual void SignalPropertyChanged( [System.Runtime.CompilerServices.CallerMemberName] string propertyName = null )
        {
            this.VerifyPropertyName( propertyName );

            this.PropertyChanged?.Invoke( this, new PropertyChangedEventArgs( propertyName ) );
        }

        ////////////////////////////////////////////////////////////////////////
        // IDisposable Members
        ////////////////////////////////////////////////////////////////////////


        #region Debugging Aides

        /// <summary>
        /// Warns the developer if this object does not have
        /// a public property with the specified name. This
        /// method does not exist in a Release build.
        /// </summary>
        [Conditional( "DEBUG" )]
        [DebuggerStepThrough]
        public void VerifyPropertyName( string propertyName )
        {
            // Verify that the property name matches a real,
            // public, instance property on this object.
            if ( TypeDescriptor.GetProperties( this )[propertyName] == null )
            {
                string msg = "Invalid property name: " + propertyName;

                if ( this.ThrowOnInvalidPropertyName )
                {
                    throw new Exception( msg );
                }
                else
                {
                    Debug.Fail( msg );
                }
            }
        }

        /// <summary>
        /// Returns whether an exception is thrown, or if a Debug.Fail() is used
        /// when an invalid property name is passed to the VerifyPropertyName method.
        /// The default value is false, but subclasses used by unit tests might
        /// override this property's getter to return true.
        /// </summary>
        protected virtual bool ThrowOnInvalidPropertyName { get; private set; }

        #endregion // Debugging Aides


    }
}