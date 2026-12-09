using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public enum VRUType
    {
        [XmlEnum(Name="CHIMU-JX")]
        CHIMUJX,
        [XmlEnum(Name="Xsens-MTi2")]
        XsensMTi2
    }
}
