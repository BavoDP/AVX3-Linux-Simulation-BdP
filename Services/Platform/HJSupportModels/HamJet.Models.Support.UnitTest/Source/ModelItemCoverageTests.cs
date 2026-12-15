using System;
using System.Linq;

using Microsoft.VisualStudio.TestTools.UnitTesting;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class ModelItemCoverageTests
{
    [TestMethod()]
    public void PublicModelConstructorsAndPropertiesAreCovered()
    {
        var assembly = typeof( SystemPackageInfo ).Assembly;
        var publicTypes = assembly.GetTypes()
                                  .Where( t => t.IsClass && t.IsPublic && !t.IsAbstract )
                                  .Where( t => t.Namespace != "HamJet.Versioning" )
                                  .ToList();

        foreach ( Type type in publicTypes )
        {
            object instance = ModelCoverageTestHelpers.CreateInstance( type );

            if ( instance == null )
            {
                continue;
            }

            ModelCoverageTestHelpers.ExerciseProperties( instance );
            ModelCoverageTestHelpers.ExerciseKnownMethods( instance );
            ModelCoverageTestHelpers.ExerciseCopyConstructor( type, instance );
        }
    }
}
