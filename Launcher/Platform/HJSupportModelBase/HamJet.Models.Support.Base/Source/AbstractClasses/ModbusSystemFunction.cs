using HamJet.Types.HJTypes;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.ComponentModel;
using System.Linq;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public abstract class ModbusSystemFunction : ModelItem
    {
        [XmlIgnore]
        public virtual string Name { get; }

        [XmlIgnore]
        public virtual string AbbreviatedName { get; }

        [XmlElement( "ProviderIndex" )]
        public uint ProviderIndex { get; set; }

        [XmlElement( "GlobalIndex" )]
        public uint GlobalIndex { get; set; }
    }

    public abstract class IndexedModbusSystemFunction : ModbusSystemFunction
    {
        [XmlIgnore]
        public uint Index { get; set; } = 0;
    }

    public class ModbusSystemFunctionCollection<T> : Collection<T> where T : IndexedModbusSystemFunction
    {
        public ModbusSystemFunctionCollection() { }

        public ModbusSystemFunctionCollection( IList<T> enumerable ) : base( enumerable )
        { }

        public void SetIndices()
        {
            uint i = 0;
            foreach ( var item in this.OrderBy( x => x.GlobalIndex ) )
            {
                item.Index = i++;
            }
        }

    }

    public class ModbusRegister
    {
        public string Name { get; set; }

        // This Address is always the actual, final Address, regardless of whether it has been specified via
        // an Address or BaseAddress + Offset
        public HoldingRegisterAddressDataValue Address { get; set; }

        public ModbusRegisterAttribute Attribute { get; set; }

        public ModbusRegisterType Type( bool useHoldingRegistersForReadonly ) => ( Attribute.RegisterAccess == ModbusRegisterAccess.ReadWrite || useHoldingRegistersForReadonly ) ? ModbusRegisterType.Holding : ModbusRegisterType.Input;
    }

    public interface IModbusRegisterBinding
    {
        // All Registers provide the final Address, but consumers need to know the BaseAddress when
        // aligning the Registers with the Binding object, as Binding Fields may be Addresses or Offsets.
        // If the Binding Fields are direct Addresses, the BaseAddress will be Not Fitted.
        HoldingRegisterAddressDataValue BaseAddress { get; }

        IEnumerable<ModbusRegister> Registers { get; }

        // This object will be a "Binding" struct containing either the Offsets or Addresses for all of the Registers here, based on whether BaseAddress is fitted.
        // This Binding struct is what is delivered to the system, so the Fields align with the Diagnostic Code assignment.
        object Addresses { get; }
    }

    /// <summary>
    /// For system functions with an external Layout, the Layout class should implement this interface.
    /// The Offsets object is the Binding struct that is delivered to the system, and is used to assign the
    /// Diagnostic Codes in a way that is synchronised with the System code.
    /// </summary>
    public interface IModbusSystemFunctionLayout
    {
        object Offsets { get; }
    }

    public class BindingFromLayout : IModbusRegisterBinding
    {
        private readonly IModbusSystemFunctionLayout _layout;

        public BindingFromLayout( IModbusSystemFunctionLayout layout, HoldingRegisterAddressDataValue baseAddress )
        {
            _layout = layout;
            this.BaseAddress = baseAddress;
        }

        public HoldingRegisterAddressDataValue BaseAddress { get; }

        public IEnumerable<ModbusRegister> Registers => this.BaseAddress.IsInRange ? _layout.GetType().GetProperties()
            .Where( prop => prop.PropertyType == typeof( HoldingRegisterAddressDataValue ) )
            .Select( prop => new ModbusRegister()
            {
                Name = prop.Name,
                Address = new HoldingRegisterAddressDataValue( new HoldingRegisterAddress( this.BaseAddress.BaseValue + ( (HoldingRegisterAddressDataValue)prop.GetValue( _layout ) ).BaseValue ) ),
                Attribute = (ModbusRegisterAttribute)prop.GetCustomAttributes( false ).FirstOrDefault( att => att is ModbusRegisterAttribute )
            } )
            .Where( r => r.Address.IsInRange && r.Attribute != null ) :
            Enumerable.Empty<ModbusRegister>();

        public object Addresses => _layout.Offsets;
    }

    public class BindingFromSystemFunction : IModbusRegisterBinding
    {
        public BindingFromSystemFunction( BindingModbusSystemFunction systemFunction, object binding )
        {
            this.SystemFunction = systemFunction;
            this.Addresses = binding;
        }

        public ModbusSystemFunction SystemFunction { get; }

        // Always NotFitted
        public HoldingRegisterAddressDataValue BaseAddress => new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        public IEnumerable<ModbusRegister> Registers => this.SystemFunction.GetType().GetProperties()
            .Where( prop => prop.PropertyType == typeof( HoldingRegisterAddressDataValue ) )
            .Select( prop => new ModbusRegister()
            {
                Name = prop.Name,
                Address = (HoldingRegisterAddressDataValue)prop.GetValue( this.SystemFunction ),
                Attribute = (ModbusRegisterAttribute)prop.GetCustomAttributes( false ).FirstOrDefault( att => att is ModbusRegisterAttribute )
            } )
            .Where( r => r.Address.IsInRange && r.Attribute != null );

        public object Addresses { get; }
    }

    public class BindingSubSection
    {
        public BindingSubSection( IModbusRegisterBinding binding, int subSectionIndex )
        {
            Binding = binding;
            Index = subSectionIndex;
        }

        public IModbusRegisterBinding Binding { get; }

        public int Index { get; }

        /// <summary>
        /// Returns an enumerable collection of the calculated (BaseAddress + Offset) Addresses.
        /// </summary>
        public RegisterDescription[] GetAddressValues( bool useHoldingRegistersForReadonly = false, ModbusSystemFunction parent = null ) =>
            this.Binding.Registers
            .Select( register => new RegisterDescription( register, parent, this, useHoldingRegistersForReadonly ) )
            .ToArray();
    }

    /// <summary>
    /// For system functions that contain one or multuple Binding structs with Register Addresses to be delivered to the System,
    /// the system function should inherit this class.
    /// </summary>
    public abstract class BindingModbusSystemFunction : IndexedModbusSystemFunction
    {
        [XmlIgnore]
        public abstract BindingSubSection[] SubSections { get; }

        // Helper function for implementing the SubSections accessor, for the case where the System Function has only one Binding SubSection.
        protected BindingSubSection[] SingleSubSection( object binding ) => new BindingSubSection[]
        {
            // No SubSections: just the one Binding
            new BindingSubSection( new BindingFromSystemFunction( this, binding ), 0 ),
        };
    }
}
