using System;
using System.Xml.Serialization;
using System.Collections.Generic;
using System.Collections.ObjectModel;

using HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlInclude( typeof( BusReference ) )]
    [XmlInclude( typeof( UnitReference ) )]
    public abstract class Reference
    {
        private static Dictionary<Type, string> _mappings = new Dictionary<Type, string>()
        {
            { typeof(ACU), "ACU" },
            { typeof(BIU), "BIU" },
            { typeof(CCU), "CCU" },
            { typeof(DLU), "DLU" },
            { typeof(DMIU), "DMIU" },
            { typeof(DPIU), "DPIU" },
            { typeof(ESIU), "ESIU" },
            { typeof(FFCU), "FFCU" },
            { typeof(HJU), "HJU" },
            { typeof(HRIU), "HRIU" },
            { typeof(HTU), "HTU" },
            { typeof(HWU), "HWU" },
            { typeof(JCU), "JCU" },
            { typeof(LCU), "LCU" },
            { typeof(MBU), "MBU" },
            { typeof(MJU), "MJU" },
            { typeof(SMJU), "SMJU" },
            { typeof(NTU), "NTU" },
            { typeof(PCU), "PCU" },
            { typeof(PCXU), "PCXU" },
            { typeof(SDU), "SDU" },
            { typeof(SJU), "SJU" },
            { typeof(VCU), "VCU" },
            { typeof(VDRIU), "VDRIU" },
            { typeof(XCIU), "XCIU" },
            { typeof(XIU), "XIU" },
            { typeof(CrossBus), "CROSSBUS" },
            { typeof(ExtensionBus), "EXTENSIONBUS" },
            { typeof(RingBus), "RINGBUS" },
            { typeof(BackupBus), "BACKUPBUS" },
            { typeof(PropulsionLineBus), "PROPULSIONLINEBUS" }
        };

        public Reference() { }

        [XmlText()]
        public string Key { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public static string FormatKey( Type itemType, int referenceNumber )
        {
            string name = "UNKNOWN";

            _mappings.TryGetValue( itemType, out name );

            string referenceKey = $"{name}_{referenceNumber:D2}";

            return referenceKey;
        }

        public static string FormatKey( UnitType unitType, int referenceNumber )
        {
            string referenceKey = $"{unitType.ToString()}_{referenceNumber:D2}";

            return referenceKey;
        }
    }

    public class BusReference : Reference
    {
        public BusReference() { }

        public BusReference( Bus bus )
        {
            this.Key = bus.ReferenceKey;
            this.Item = bus;
        }

        [XmlIgnore()]
        public Bus Item { get; set; }
    }

    public class UnitReference : Reference
    {
        public UnitReference() { }

        public UnitReference( Unit unit )
        {
            if ( unit != null )
            {
                this.Key = unit.ReferenceKey;
                this.Item = unit;
            }
        }

        [XmlIgnore()]
        public Unit Item { get; set; }
    }

    public class UnitReferenceComparer : IEqualityComparer<UnitReference>
    {
        public bool Equals( UnitReference x, UnitReference y )
        {
            return !ReferenceEquals( x, null ) &&
                   !ReferenceEquals( y, null ) &&
                   ( ReferenceEquals( x, y ) || x.Key.Equals( y.Key ) );
        }

        public int GetHashCode( UnitReference x )
        {
            return ReferenceEquals( x, null ) ? 0 : x.Key.GetHashCode();
        }
    }
}

