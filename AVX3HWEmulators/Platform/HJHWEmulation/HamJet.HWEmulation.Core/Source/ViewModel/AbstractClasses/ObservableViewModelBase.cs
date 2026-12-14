using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.IO;
using System.Linq;
using System.Runtime.CompilerServices;

using HamJet.Data.Utilities;

namespace HamJet.HWEmulation.ViewModel
{
    /// <summary>
    /// Portable base class for the emulator logic classes. It provides property change notification,
    /// a DisplayName and an AutomationID, with no dependency on any UI framework.
    /// </summary>
    public abstract class ObservableViewModelBase : INotifyPropertyChanged
    {
        protected ObservableViewModelBase()
        {
        }

        protected ObservableViewModelBase( string displayName, string automationID = "" )
        {
            this.DisplayName = displayName;
            this.AutomationID = automationID;
        }

        public event PropertyChangedEventHandler PropertyChanged;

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
            this.PropertyChanged?.Invoke( this, new PropertyChangedEventArgs( propertyName ) );
            return true;
        }

        public virtual void SignalPropertyChanged( [CallerMemberName] string propertyName = null )
        {
            this.PropertyChanged?.Invoke( this, new PropertyChangedEventArgs( propertyName ) );
        }

        public string MakeChildAutoID( string childID ) => MakeAutoID( this.AutomationID, childID );

        public static string MakeAutoID( params string[] ids )
        {
            return string.Join( ".", string.Join( ".", ids ).Split( '.' ).Select(
                block => block.ToPascalCase() ) ).RemoveFromStart( "." ).RemoveFromEnd( "." );
        }

        protected string GetHALFilePath( string processorName, string version = "h100" )
        {
            // Provide this as a backwards compatible interface for existing AVX3HWEmulators:
            return this.GetHALFilePathFrom( "./HJHardwareDefinitions", processorName, version );
        }

        protected string GetHALFilePathFrom( string directory, string processorName, string version = "h100" )
        {
            string HALFilePath = String.Empty;

            string[] files = Directory.GetFiles( directory, String.Format( "{0}*{1}*.xml", processorName, version ) );

            if ( files.Length > 0 )
            {
                HALFilePath = files[0];
            }
            else
            {
                throw new Exception( String.Format( "Unable to find HAL definition file for {0} [{1}]", processorName, version ) );
            }

            return HALFilePath;
        }


    }
}
