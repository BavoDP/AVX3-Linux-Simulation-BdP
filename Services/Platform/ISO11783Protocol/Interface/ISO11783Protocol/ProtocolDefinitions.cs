// NOTE - The below enums must be kept in sync with the corresponding native types in ProtocolDefinitions.h
//  They have not been moved to code generation yet because codegen doesn't support generating unscoped,
//  old-fashioned enum types, such as these.
//
// PENDING: autogenerate!
namespace HamJet.Protocols.ISO11783Protocol
{
    public enum Address
    {
        AddressFirst = 0,
        AddressLast = 251,
        AddressReserved = 252,
        AddressReserved2 = 253,
        AddressNull = 254,
        AddressGlobal = 255,
        AddressInvalid = AddressReserved2
    }

    public enum Priority
    {
        Priority0,
        PriorityHighest = 0,
        Priority1,
        Priority2,
        Priority3,
        Priority4,
        Priority5,
        Priority6,
        PriorityDefault = 6,
        Priority7,
        PriorityLowest = 7
    }
}
