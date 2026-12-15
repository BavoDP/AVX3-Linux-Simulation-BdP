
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
            Assert.IsFalse( DataHelpers.PackageIsApplicable( 19.0m, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( 19.1m, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( 19.9m, mockParameterElement ) );


            // Check mixed Patch
            // 43.0, 43.1,43.2,43.5 should be excluded above
            Assert.IsFalse( DataHelpers.PackageIsApplicable( 43.0m, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( 43.1m, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( 43.2m, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( 43.3m, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( 43.4m, mockParameterElement ) );

            Assert.IsFalse( DataHelpers.PackageIsApplicable( 43.5m, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( 43.6m, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( 43.7m, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( 43.8m, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( 43.9m, mockParameterElement ) );

            Assert.IsTrue( DataHelpers.PackageIsApplicable( 44.0m, mockParameterElement ) );
        }
    }
}
