using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Models.Support
{
    using ProviderIndex = UInt32;

    public class RegisterDescription
    {
        public RegisterDescription( ModbusRegister register,
                                    ModbusSystemFunction parent,
                                    BindingSubSection subSection = null,
                                    bool useHoldingRegistersForReadonly = false )
        {
            Name = register.Name;
            Address = register.Address;
            Parent = parent;
            Access = register.Attribute.RegisterAccess;
            RegisterType = register.Type( useHoldingRegistersForReadonly );
            SubSection = subSection;
            DataType = register.Attribute.RegisterType;
        }

        public string Name { get; }

        public HoldingRegisterAddressDataValue Address { get; }

        public ModbusSystemFunction Parent { get; }

        public ModbusRegisterAccess Access { get; }

        public ModbusRegisterType RegisterType { get; }

        public BindingSubSection SubSection { get; }

        public Type DataType { get; }
    }

    public enum ModbusRegisterType
    {
        Holding,
        Input
    }

    public class DuplicateGlobalIndexVisitor : IModbusVisitor
    {
        private HashSet<ProviderIndex> _seenIndices = new HashSet<ProviderIndex>();

        public List<ModbusSystemFunction> SystemFunctionsWithDuplicateIndices { get; } = new List<ModbusSystemFunction>();

        public uint MaxSeenIndex => _seenIndices.Max();

        public bool VisitSystemFunction( ModbusSystemFunction systemFunction )
        {

            var index = systemFunction.GlobalIndex;
            if ( _seenIndices.Contains( index ) )
            {
                this.SystemFunctionsWithDuplicateIndices.Add( systemFunction );
            }
            else
            {
                _seenIndices.Add( index );
            }
            // Always want to visit the entire model
            return true;
        }
    }

    public class DuplicateAddressVisitor : IModbusVisitor
    {
        private bool _readOnlyRegistersAreHoldingRegisters;
        private Dictionary<ProviderIndex, Dictionary<ModbusRegisterType, HashSet<uint>>> _lookup;
        private ModbusSystemFunction _currentSystemFunction = null;

        public DuplicateAddressVisitor( bool readOnlyRegistersAreHoldingRegisters )
        {
            _readOnlyRegistersAreHoldingRegisters = readOnlyRegistersAreHoldingRegisters;
            _lookup = new Dictionary<ProviderIndex, Dictionary<ModbusRegisterType, HashSet<uint>>>();
        }

        public List<RegisterDescription> RegistersWithDuplicateAddresses { get; } = new List<RegisterDescription>();

        public List<RegisterDescription> RegistersWithInvalidAddresses { get; } = new List<RegisterDescription>();

        public Dictionary<ProviderIndex, Dictionary<ModbusRegisterType, uint>> MaximumSeenAddress = new Dictionary<ProviderIndex, Dictionary<ModbusRegisterType, uint>>();

        public bool VisitSystemFunction( ModbusSystemFunction systemFunction )
        {
            _currentSystemFunction = systemFunction;

            if ( systemFunction is BindingModbusSystemFunction bindingSystemFunction )
            {
                // Need to manually check the bound registers
                foreach( var subSection in bindingSystemFunction.SubSections )
                {
                    foreach ( var register in subSection.GetAddressValues( useHoldingRegistersForReadonly: _readOnlyRegistersAreHoldingRegisters,
                                                                           parent: systemFunction ) )
                    {
                        // We explicitly check the SerialisedValue string here, because that holds exactly what is written in the xml
                        // If the SerialisedValue is OOR (e.g 65537) or gibberish, HoldingRegisterAddressDataValue.BaseValue
                        // returns HoldingRegisterAddress._DefaultBaseValue - which it NotFitted!
                        // If the register isn't defined in the xml, then SerialisedValue *is* set to NotFitted
                        if ( register.Address.SerialisedValue != "NotFitted" )
                        {
                            if ( !register.Address.IsInRange )
                            {
                                RegistersWithInvalidAddresses.Add( register );
                            }
                            else
                            {
                                CheckRegister( register );
                            }
                        }
                    }
                }
            }
            // Always want to visit the entire model
            return true;
        }

        private void CheckRegister( RegisterDescription register )
        {
            var provider = _currentSystemFunction.ProviderIndex;
            if ( !_lookup.ContainsKey( provider ) )
            {
                _lookup[provider] = new Dictionary<ModbusRegisterType, HashSet<uint>>()
                {
                    { ModbusRegisterType.Holding, new HashSet<uint>() },
                    { ModbusRegisterType.Input, new HashSet<uint>() }
                };
                MaximumSeenAddress[provider] = new Dictionary<ModbusRegisterType, uint>()
                {
                    { ModbusRegisterType.Holding, 0 },
                    { ModbusRegisterType.Input, 0 }
                };
            }
            var registers = _lookup[provider][register.RegisterType];
            uint addressValue = (uint)register.Address.NumericValue.BaseValue;

            // We only care about duplicated *In Range* addresses.
            if ( registers.Contains( addressValue ) )
            {
                this.RegistersWithDuplicateAddresses.Add( register );
            }
            else
            {
                registers.Add( addressValue );
                MaximumSeenAddress[provider][register.RegisterType] =
                    Math.Max( MaximumSeenAddress[provider][register.RegisterType], addressValue );
            }
        }
    }

    /// Utilities for validating Modbus-based Layout maps
    public class ModbusLayoutMapValidator
    {

        public static ValidationResult ValidateLayoutMap( ModbusLayoutMap layoutMap, bool readOnlyRegistersAreHoldingRegisters )
        {
            var duplicateAddresses = new DuplicateAddressVisitor( readOnlyRegistersAreHoldingRegisters );
            var duplicateIndices = new DuplicateGlobalIndexVisitor();

            ModbusHost.HostIn( layoutMap, new IModbusVisitor[] { duplicateAddresses, duplicateIndices } );

            var result = new ValidationResult();

            string duplicateRegisterSummaryMessage = $"One or more registers in the {layoutMap.Name} has a duplicate address";
            foreach ( var register in duplicateAddresses.RegistersWithDuplicateAddresses )
            {
                result.RecordError( duplicateRegisterSummaryMessage,
                                    $"Modbus Register \"{register.Parent.Name}.{register.Name}\" has a duplicate address ({register.Address.SerialisedValue})" );
            }

            string invalidRegisterSummaryMessage = $"One or more registers in the {layoutMap.Name} is invalid";
            foreach ( var register in duplicateAddresses.RegistersWithInvalidAddresses )
            {
                result.RecordError( invalidRegisterSummaryMessage,
                                    $"Modbus Register \"{register.Parent.Name}.{register.Name}\" has an invalid address ({register.Address.SerialisedValue})" );
            }

            string duplicateSystemFunctionSummaryMessage = $"One or more System Functions in the {layoutMap.Name} has a duplicate Global Index";
            foreach ( var function in duplicateIndices.SystemFunctionsWithDuplicateIndices )
            {
                result.RecordError( duplicateSystemFunctionSummaryMessage,
                                    $"System Function \"{function.Name}\" has a duplicate Global Index ({function.GlobalIndex})" );
            }

            return result;
        }
    }
}
