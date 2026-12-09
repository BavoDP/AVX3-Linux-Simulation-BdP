/// Provides metadata on a field of a parameter group
///
/// @file   FieldMetadata.cs
/// @date   02/04/2019
///

using System;

namespace HamJet.Protocols.BaseProtocol
{
    public struct FieldMetadata
    {
        public FieldMetadata(string name, byte fieldNo, int count, byte width, Type type )
        {
            Name = name;
            FieldNo = fieldNo;
            Count = count;
            Width = width;
            Type = type;
        }

        public string Name;
        public byte FieldNo;
        public int Count;
        public byte Width;
        public Type Type;
    }
}
