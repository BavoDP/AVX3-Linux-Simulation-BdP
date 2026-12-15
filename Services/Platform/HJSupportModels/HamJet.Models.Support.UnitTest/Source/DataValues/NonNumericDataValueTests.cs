using System;
using System.IO;
using System.Xml.Serialization;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class NonNumericDataValueTests
{
    [TestMethod()]
    public void TestEnumConstructor1()
    {
        var location = new EnumDataValue<PropulsionLineLocation>();

        Assert.AreEqual( PropulsionLineLocation.PortOuter, location.Value );
        Assert.IsTrue( location.IsDefault );
        Assert.IsNull( location.IsRetrieved );
        Assert.IsNull( location.IsOwnedByPLSRepo );
    }

    [TestMethod()]
    public void TestEnumConstructor2()
    {
        var location = new EnumDataValue<PropulsionLineLocation>( PropulsionLineLocation.Unknown );

        Assert.AreEqual( PropulsionLineLocation.Unknown, location.Value );
        Assert.IsTrue( location.IsDefault );
        Assert.IsNull( location.IsRetrieved );
        Assert.IsNull( location.IsOwnedByPLSRepo );
    }

    [TestMethod()]
    public void TestEnumValueSet()
    {
        var location = new EnumDataValue<PropulsionLineLocation>( PropulsionLineLocation.Unknown );

        location.Value = PropulsionLineLocation.Centre;

        Assert.AreEqual( PropulsionLineLocation.Centre, location.Value );
        Assert.IsFalse( location.IsDefault );
        Assert.IsNull( location.IsRetrieved );
        Assert.IsNull( location.IsOwnedByPLSRepo );
    }

    [TestMethod()]
    public void TestEnumAssignRetrievedValue()
    {
        var location = new EnumDataValue<PropulsionLineLocation>( PropulsionLineLocation.Unknown );

        location.AssignRetrievedValue( PropulsionLineLocation.PortInner );

        Assert.AreEqual( PropulsionLineLocation.PortInner, location.Value );
        Assert.IsFalse( location.IsDefault );
        Assert.IsTrue( location.IsRetrieved );
        Assert.IsNull( location.IsOwnedByPLSRepo );
    }

    [TestMethod()]
    public void TestEnumAssignDefaultValue()
    {
        var location = new EnumDataValue<PropulsionLineLocation>();

        location.AssignDefaultValue( PropulsionLineLocation.Unknown );

        Assert.AreEqual( PropulsionLineLocation.Unknown, location.Value );
        Assert.IsTrue( location.IsDefault );
        Assert.IsNull( location.IsRetrieved );
        Assert.IsNull( location.IsOwnedByPLSRepo );
    }
}
