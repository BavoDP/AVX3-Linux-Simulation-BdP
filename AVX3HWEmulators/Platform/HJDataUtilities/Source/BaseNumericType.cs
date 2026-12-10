using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Data.Utilities
{
    public abstract class BaseNumericType
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BaseNumericType()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SerialisedValue { get; set; }

        public double Value
        {
            get
            {
                double value = double.NaN;

                if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    if ( ( this.Minimum <= numericValue ) &&
                         ( numericValue <= this.Maximum ) )
                    {
                        value = numericValue;
                    }
                }

                return value;
            }

            set
            {
                if ( ( this.Minimum <= value ) &&
                     ( value <= this.Maximum ) )
                {
                    // Save as string with appropriate number of decimal places
                    this.SerialisedValue = StringHelpers.ToString( value, this.Resolution );
                }
                else
                {
                    this.SerialisedValue = string.Empty;
                }
            }
        }

        public abstract string State { get; }

        public abstract double Minimum { get; }

        public abstract double Maximum { get; }

        public abstract double NominalMinimum { get; }

        public abstract double NominalMaximum { get; }

        public abstract string Units { get; }

        public abstract double Resolution { get; }

        public abstract uint BaseWidth { get; }

        public abstract bool IsSigned { get; }

        public virtual bool IsBigEndian => false;

        public abstract long DefaultBaseValue { get; }

        public abstract long BaseValue { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public abstract bool IsInRange();

        public abstract bool IsValid();

        public override string ToString()
        {
            // NOTE: it's important this method remains parameterless as it overrides object.ToString(),
            // So we can't have ToString( bool includeUnits = true ) - been there, done that, broke it ... :-)

            // By default we include units
            return this.ToString( true );
        }

        public abstract string ToString( bool includeUnits );

        public void PackInto( IPacker packer )
        {
            if ( this.IsSigned )
            {
                if ( this.BaseWidth > 32 )
                {
                    if ( this.IsBigEndian )
                    {
                        this.BaseValue.PackIntoBigEndian( this.BaseWidth, packer );
                    }
                    else
                    {
                        this.BaseValue.PackInto( this.BaseWidth, packer );
                    }
                }
                else
                {
                    if ( this.IsBigEndian )
                    {
                        Convert.ToInt32( this.BaseValue ).PackIntoBigEndian( this.BaseWidth, packer );
                    }
                    else
                    {
                        Convert.ToInt32( this.BaseValue ).PackInto( this.BaseWidth, packer );
                    }
                }
            }
            else
            {
                if ( this.BaseWidth > 32 )
                {
                    if ( this.IsBigEndian )
                    {
                        Convert.ToUInt64( this.BaseValue ).PackIntoBigEndian( this.BaseWidth, packer );
                    }
                    else
                    {
                        Convert.ToUInt64( this.BaseValue ).PackInto( this.BaseWidth, packer );
                    }
                }
                else
                {
                    if ( this.IsBigEndian )
                    {
                        Convert.ToUInt32( this.BaseValue ).PackIntoBigEndian( this.BaseWidth, packer );
                    }
                    else
                    {
                        Convert.ToUInt32( this.BaseValue ).PackInto( this.BaseWidth, packer );
                    }
                }
            }
        }

        public void UnpackFrom( IUnpacker unpacker )
        {
            if ( this.IsSigned )
            {
                if ( this.BaseWidth > 32 )
                {
                    long value = 0;
                    if ( this.IsBigEndian )
                    {
                        value.UnpackFromBigEndian( this.BaseWidth, unpacker );
                    }
                    else
                    {
                        value.UnpackFrom( this.BaseWidth, unpacker );
                    }
                    this.BaseValue = value;
                }
                else
                {
                    int value = 0;
                    if ( this.IsBigEndian )
                    {
                        value.UnpackFromBigEndian( this.BaseWidth, unpacker );
                    }
                    else
                    {
                        value.UnpackFrom( this.BaseWidth, unpacker );
                    }
                    this.BaseValue = value;
                }
            }
            else
            {
                if ( this.BaseWidth > 32 )
                {
                    ulong value = 0;
                    if ( this.IsBigEndian )
                    {
                        value.UnpackFromBigEndian( this.BaseWidth, unpacker );
                    }
                    else
                    {
                        value.UnpackFrom( this.BaseWidth, unpacker );
                    }
                    if ( this.BaseWidth >= 64 )
                    {
                        // http://hamctl/trac/ticket/8138
                        throw new NotImplementedException( "PENDING: C# Types Code-Gen does not support unsigned 64 bit types" );
                    }
                    this.BaseValue = (long)value;
                }
                else
                {
                    uint value = 0;
                    if ( this.IsBigEndian )
                    {
                        value.UnpackFromBigEndian( this.BaseWidth, unpacker );
                    }
                    else
                    {
                        value.UnpackFrom( this.BaseWidth, unpacker );
                    }
                    this.BaseValue = value;
                }
            }
        }

        /// <summary>
        /// Determines if the current Value is 'perfectly' divisible by the Resolution
        /// </summary>
        /// <returns>true if current Value is numerical and is 'perfectly' divisible by the Resolution, otherwise false</returns>
        public bool ValueIsResolute()
        {
            // Note: Value should be NaN when NotFitted.
            //       Practically, Resolution should not be zero.
            if ( ( !double.IsNaN( this.Value ) ) &&
                 ( this.Resolution > 0 ) )
            {
                // Cast to Decimal to avoid floating point rounding issues
                decimal value = (decimal)this.Value;
                decimal resolution = (decimal)this.Resolution;

                return ( value % resolution ) == 0m;
            }

            // Probably NaN - assume resolute for now
            return true;
        }

        // Static functions implemented in CodeGen:
        //   public static bool IsInRange( <type> typeInstance )
        //   {
        //       return ( typeInstance.BaseValue <= (<basetype>)typeInstance.Maximum );
        //   }
        //
        //   public static bool IsValid( <type> typeInstance )
        //   {
        //      // Return true for any <type>.Values entries marked as valid
        //      switch ( typeInstance.State )
        //      {
        //          case <type>.Values.<valueN>:
        //            return true;
        //          default:
        //            break;
        //       }
        //       return <type>.IsInRange( typeInstance );
        //   }
    }


    /// <summary>
    /// A class that allows any Primitive type (i.e. Byte, SByte, UInt32, etc) to be made into a BaseNumericType.
    /// Complete with arbitrary width support (u4, u7, i13, etc).
    /// This can then be used anywhere a BaseNumericType is required.
    /// </summary>
    public class PrimitiveNumericType : BaseNumericType
    {
        // The default value for any built-in integral numeric type	is 0 (zero)
        private const long _DefaultBaseValue = 0;

        private readonly uint _width;
        private readonly bool _isSigned;
        private readonly long _baseMinimum;
        private readonly long _baseMaximum;

        private static readonly Type[] _supportedTypes = { typeof( Byte ), typeof( UInt16 ), typeof( UInt32 ), typeof( UInt64 ),
                                                           typeof( SByte ), typeof( Int16 ), typeof( Int32 ), typeof( Int64 ) };
        private static readonly Type[] _signedTypes = { typeof( SByte ), typeof( Int16 ), typeof( Int32 ), typeof( Int64 ) };

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Create a Primitive integral-based BaseNumericType with the C#-standard default value of '0'.
        /// </summary>
        /// <param name="primitive">
        /// Only used to check for valid support and to determine signed vs unsigned.
        /// Yes, if you want to be clever you can use a Byte with a width of 42 - and it will work.
        /// </param>
        /// <param name="width">Width in bits of the type to be used. Can be anything from 1 to 64.</param>
        ///
        public PrimitiveNumericType( System.Type primitive, uint width ) :
            this( primitive, width, (double)_DefaultBaseValue )
        {
        }

        /// <summary>
        /// Create a Primitive integral-based BaseNumericType with the provided default value.
        /// </summary>
        /// <param name="primitive">
        /// Only used to check for valid support and to determine signed vs unsigned.
        /// Yes, if you want to be clever you can use a Byte with a width of 42 - and it will work.
        /// </param>
        /// <param name="width">Width in bits of the type to be used. Can be anything from 1 to 64.</param>
        /// <param name="initialValue">Initial value to set at construction.</param>
        ///
        public PrimitiveNumericType( System.Type primitive, uint width, double initialValue )
        {
            // The primitive types are Boolean, Byte, SByte, Int16, UInt16, Int32, UInt32, Int64, UInt64, IntPtr, UIntPtr, Char, Double, and Single.
            // Here we only support a sub-set of that...
            // Do we support Boolean??? I'm not sure...
            if ( !_supportedTypes.Contains( primitive ) ||
                 ( width == 0 ) || ( width > 64 ) )
            {
                throw new NotSupportedException();
            }
            _width = width;
            _isSigned = _signedTypes.Contains( primitive );

            _baseMaximum = IsSigned ? ( 1 << ( (int)width - 1 ) ) - 1 : ( 1 << (int)width ) - 1;
            _baseMinimum = IsSigned ? ( _baseMaximum * -1 ) - 1 : 0;

            this.Value = initialValue;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State => null;
        public override double Minimum => (double)_baseMinimum;
        public override double Maximum => (double)_baseMaximum;
        public override double NominalMinimum => Minimum;
        public override double NominalMaximum => Maximum;
        public override string Units => "";
        public override double Resolution => (double)1;
        public override uint BaseWidth => _width;
        public override bool IsSigned => _isSigned;
        public override long DefaultBaseValue => _DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                long baseValue = DefaultBaseValue;

                if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    baseValue = (long)( Math.Round( numericValue ) );
                    if ( ( baseValue < _baseMinimum ) || ( _baseMaximum < baseValue ) )
                    {
                        baseValue = DefaultBaseValue;
                    }
                }
                return baseValue;
            }
            set
            {
                if ( ( _baseMinimum <= value ) && ( value <= _baseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = (double)value;
                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    this.SerialisedValue = String.Empty;
                }
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            // We are prevented from ever setting these out-of-range as they have no special values that can be set.
            // If anyone tries to set an out-of-range value they will revert to DefaultBaseValue - which is '0' - which is in-range...
            return true;
        }

        public override bool IsValid()
        {
            return IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
            return this.BaseValue.ToString();
        }
    }
}
