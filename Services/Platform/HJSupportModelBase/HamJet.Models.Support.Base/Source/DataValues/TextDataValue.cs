using System;
using System.Text;
using System.Text.RegularExpressions;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public class TextDataValue : BaseDataValue<string>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public TextDataValue()
            : base()
        {
        }

        public TextDataValue( String initialValue )
            : base( initialValue )
        {
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public TextDataValue( TextDataValue source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.AssignDefaultValue( source.Value );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public override string Value
        {
            get
            {
                if ( _value == null )
                {
                    _value = String.Empty;
                }

                // SVN requires all line-ends to be consistent, and our xml used <CR><LF> while multiline text fields use <LF>
                // Here, we therefore replace the <LF> (\n) line endings with <CR><LF> (\r\n)
                // "(?<!\r)\n" is a 'negative look behind' - it matches any \n not preceeded by \r
                Regex regex = new Regex( "(?<!\r)\n" );

                _value = regex.Replace( _value, "\r\n" );

                return _value;
            }

            set
            {
                this.AssignValue( value );

                this.IsDefault = false;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AssignRetrievedValue( byte[] retrievedValue )
        {
            String retrievedValueCompleteString = Encoding.UTF8.GetString( retrievedValue );

            // Check for null terminator within the byte array
            int stringEnd = retrievedValueCompleteString.IndexOf( '\0' );

            this.Value = stringEnd < 0 ? retrievedValueCompleteString : retrievedValueCompleteString.Substring( 0, stringEnd );
            base.IsRetrieved = true;
        }

        public override void AssignSerialisedValue( string serialisedValue )
        {
            this.AssignValue( serialisedValue );
        }

        public override string ToString() => this.Value;


        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool Matches( String value1, String value2 ) => ( value1 == value2 );

    }
}
