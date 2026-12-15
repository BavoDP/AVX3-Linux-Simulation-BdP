using System;

namespace HamJet.Models.Support
{
    public enum ModbusRegisterAccess
    {
        ReadOnly,
        ReadWrite
    }

    public class ModbusRegisterAttribute : Attribute
    {
        public ModbusRegisterAttribute( Type type, ModbusRegisterAccess access = ModbusRegisterAccess.ReadOnly )
        {
            RegisterType = type;
            RegisterAccess = access;
        }

        public Type RegisterType { get; set; }
        public ModbusRegisterAccess RegisterAccess { get; set; }
    }
}
