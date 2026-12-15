using System.Linq;

using Microsoft.VisualStudio.TestTools.UnitTesting;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class SystemPackageInfoTests
{
    [TestMethod()]
    public void SystemPackageInfoCoversPackageParsingAndMatching()
    {
        var packageInfo = new SystemPackageInfo();

        packageInfo.PackageVersions = "1.0,2.5";

        Assert.AreEqual( "1.0,2.5", packageInfo.PackageVersions );
        Assert.IsTrue( packageInfo.Match( 2.5m ) );
        Assert.IsFalse( packageInfo.Match( 3.0m ) );
        Assert.AreEqual( 2, packageInfo.Packages.Count() );
    }
}
