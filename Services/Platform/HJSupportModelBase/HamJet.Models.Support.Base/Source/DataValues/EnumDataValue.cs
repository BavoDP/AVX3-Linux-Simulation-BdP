using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

namespace HamJet.Models.Support
{
    public class EnumDataValue<TEnum> : BaseDataValue<TEnum>
        where TEnum : struct
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EnumDataValue()
            : base()
        {
        }

        public EnumDataValue( TEnum initialValue )
            : base( initialValue )
        {
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public EnumDataValue( EnumDataValue<TEnum> source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.AssignDefaultValue( source.Value );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public bool IsEnumDefault => ( ( this.IsDefault ) &&
                                       ( this.Matches( this.Value, default( TEnum ) ) ) );

        // PENDING - This doesn't work if TEnum is not a HJType?
        public override bool IsValid => HamJet.Types.HJTypes.TypeHelpers.IsValid( this.Value );

        public override bool IsInRange => HamJet.Types.HJTypes.TypeHelpers.IsInRange( this.Value );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AssignSerialisedValue( string serialisedValue )
        {
            bool isEnum = EnumHelpers.IsEnumValueName( serialisedValue, typeof( TEnum ) );

            if ( isEnum )
            {
                if ( Enum.TryParse( serialisedValue, true, out TEnum enumValue ) )
                {
                    this.AssignValue( enumValue );
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool Matches( TEnum value1, TEnum value2 )
        {
            return ( value1.ToString() == value2.ToString() );
        }
    }
}
