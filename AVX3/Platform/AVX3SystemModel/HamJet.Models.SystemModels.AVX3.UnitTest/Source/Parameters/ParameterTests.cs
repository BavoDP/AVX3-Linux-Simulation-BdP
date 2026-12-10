
using System.Xml;
using System.Collections.Generic;
using Microsoft.VisualStudio.TestTools.UnitTesting;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3.UnitTest
{
    [TestClass]
    public class ParameterTests
    {
        // Tests that ExcludedPackages are correctly detected in the BaseParameter.PackageIsApplicable method
        [TestMethod()]
        public void TestParameterPackageIsApplicableExcludes()
        {
            XmlDocument mockDefinition = new XmlDocument();
            var mockParameterElement = mockDefinition.AddElement( "Parameter" );

            var firstAttrib = mockDefinition.CreateAttribute( "FirstPackage" );
            var lastAttrib = mockDefinition.CreateAttribute( "LastPackage" );
            var excludedAttrib = mockDefinition.CreateAttribute( "ExcludedPackages" );

            List<decimal> excludedPackageVersions = new List<decimal>
            {
                2m,3m,5m,7m,11m,13m,17m,19m,23m,29m,31m,37m,41m,43.0m,43.1m,43.2m,43.5m
            };

            firstAttrib.Value = "0";
            lastAttrib.Value = "44";
            excludedAttrib.Value = string.Join( ",", excludedPackageVersions );

            mockParameterElement.Attributes.Append( firstAttrib );
            mockParameterElement.Attributes.Append( lastAttrib );
            mockParameterElement.Attributes.Append( excludedAttrib );

            // Go through a series of whole-number package versions and check the excluded packages are detected correctly
            // Note that this loop stops before reaching the decimal-point version numbers - they have been added for the tests below
            for ( int targetPackageVersion = 0; targetPackageVersion < 42; targetPackageVersion++ )
            {
                var packageIsApplicable = DataHelpers.PackageIsApplicable( (decimal)targetPackageVersion, mockParameterElement );

                // If this package version is in the expect excluded versions it should not be applicable, otherwise it should be
                if ( excludedPackageVersions.Contains( targetPackageVersion ) )
                {
                    Assert.IsFalse( packageIsApplicable );
                }
                else
                {
                    Assert.IsTrue( packageIsApplicable );
                }
            }


            // Check a package version with no decimal place excludes all patches of that package,
            // eg "18" excludes all 18.*, and "18.0"/"18.1" only excludes "18.0"/"18.1" respectively.

            //The presence of a plain "19" should make all 19.* patches not applicable
            Assert.IsFalse( DataHelpers.PackageIsApplicable( (decimal)19.0, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( (decimal)19.1, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( (decimal)19.9, mockParameterElement ) );


            // Check mixed Patch
            // 43.0, 43.1,43.2,43.5 should be excluded above
            Assert.IsFalse( DataHelpers.PackageIsApplicable( (decimal)43.0, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( (decimal)43.1, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( (decimal)43.2, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( (decimal)43.3, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( (decimal)43.4, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( (decimal)43.5, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( (decimal)43.6, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( (decimal)43.7, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( (decimal)43.8, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( (decimal)43.9, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( (decimal)44.0, mockParameterElement ) );
        }
    }
}
