using System;
using System.Reflection;
using System.ComponentModel;

namespace HamJet.MVVM.ViewModel
{
    public class EnumTypeViewModel<EnumT> : BaseViewModel
        where EnumT : struct
    {
        private const string _Separator = " - ";

        private Enum _value;
        private string _name;
        private string _description;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public EnumTypeViewModel( Enum value )
        {
            _value = value;
            this.DisplayDescriptionAsName = false;

            _name = value.ToString();

            FieldInfo field = value.GetType().GetField( _name );
            DescriptionAttribute[] attributes = ( DescriptionAttribute[] )field.GetCustomAttributes( typeof( DescriptionAttribute ), false );
            string descriptionAttribute = attributes.Length > 0 ? attributes[0].Description : null;

            if ( descriptionAttribute != null )
            {
                if ( descriptionAttribute.Contains( " - " ) )
                {
                    _name = descriptionAttribute.Substring( 0, descriptionAttribute.IndexOf( _Separator ) );
                    _description = descriptionAttribute.Substring( descriptionAttribute.IndexOf( _Separator ) + _Separator.Length );
                }
                else
                {
                    _name = descriptionAttribute;
                }
            }
        }

        public EnumTypeViewModel( EnumTypeViewModel<EnumT> toCopy, bool displayDescriptionAsName )
        {
            // Copies data over
            _name = toCopy._name;
            _description = toCopy._description;
            _value = toCopy._value;

            // Override
            this.DisplayDescriptionAsName = displayDescriptionAsName;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public EnumT Value => ( EnumT )( object )_value;

        public bool DisplayDescriptionAsName { get; set; }

        private bool HasDescription => ( _description != null ) && ( _description?.Length > 0 );

        public string Name
        {
            get
            {
                if ( this.DisplayDescriptionAsName && this.HasDescription )
                {
                    return _description;
                }
                else
                {
                    return _name;
                }
            }
        }

        public string NameAndDescription
        {
            get
            {
                if ( this.HasDescription )
                {
                    return _name + _Separator + _description;
                }
                else
                {
                    return this.Name;
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Methods
        ///////////////////////////////////////////////////////////////////////
        private void ValueChanged()
        {
            this.SignalPropertyChanged( nameof( this.Name ) );
            this.SignalPropertyChanged( nameof( this.NameAndDescription ) );
        }
    }
}