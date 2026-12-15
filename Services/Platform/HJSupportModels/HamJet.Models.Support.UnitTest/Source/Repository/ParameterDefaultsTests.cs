using System;
using System.IO;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class ParameterDefaultsTests
{
    [TestMethod()]
    public void ParameterDefaultsCoversSuccessAndFailureBranches()
    {
        string filename = Path.Combine( Path.GetTempPath(), $"{Guid.NewGuid()}.xml" );

        File.WriteAllText( filename,
@"<AVXParameterDefinitions>
  <Parameter PG=""PG"" Field=""Numeric"" Default=""12.5"" />
  <Parameter PG=""PG"" Field=""NumericEnum"" Default=""NotFitted"" />
  <Parameter PG=""PG"" Field=""NumericArray"" Default=""7,..."" />
  <Parameter PG=""PG"" Field=""NumericBad"" Default=""bogus"" />
  <Parameter PG=""PG"" Field=""BooleanTrue"" Default=""true"" />
  <Parameter PG=""PG"" Field=""BooleanBad"" Default=""maybe"" />
  <Parameter PG=""PG"" Field=""EnumValid"" Default=""NotFitted"" />
  <Parameter PG=""PG"" Field=""EnumBad"" Default=""bogus"" />
  <Parameter Field=""SetterEmpty"" Default="""" />
  <Parameter Field=""SetterValid"" Default=""NotFitted"" />
  <Parameter Field=""SetterBad"" Default=""bogus"" />
  <Parameter PG=""PG"" Field=""Unsigned"" Default=""42"" />
  <Parameter PG=""PG"" Field=""UnsignedBad"" Default=""-1"" />
</AVXParameterDefinitions>" );

        try
        {
            Assert.IsFalse( ParameterDefaults.Initialise( filename + ".missing" ) );
            Assert.AreEqual( System.Convert.ToInt64( SignalBipolar.Values.Error ), ParameterDefaults.NumericDefault<SignalBipolar, SignalBipolar.Values>( "PG", "Numeric" ).BaseValue );
            Assert.IsFalse( ParameterDefaults.BooleanDefault( "PG", "BooleanTrue" ) );
            Assert.AreEqual( default( SignalBipolar.Values ), ParameterDefaults.EnumDefault<SignalBipolar.Values>( "PG", "EnumValid" ) );
            Assert.AreEqual( default( SignalBipolar.Values ), ParameterDefaults.SetterPropertyDefault<SignalBipolar.Values>( "Missing" ) );
            Assert.AreEqual( 0UL, ParameterDefaults.UnsignedNumericDefault( "PG", "Unsigned" ) );

            Assert.IsTrue( ParameterDefaults.Initialise( filename ) );

            Assert.AreEqual( 12.5, ParameterDefaults.NumericDefault<SignalBipolar, SignalBipolar.Values>( "PG", "Numeric" ).Value );
            Assert.AreEqual( System.Convert.ToInt64( SignalBipolar.Values.NotFitted ), ParameterDefaults.NumericDefault<SignalBipolar, SignalBipolar.Values>( "PG", "NumericEnum" ).BaseValue );
            Assert.AreEqual( 7.0, ParameterDefaults.NumericDefault<SignalBipolar, SignalBipolar.Values>( "PG", "NumericArray", true ).Value );
            Assert.AreEqual( System.Convert.ToInt64( SignalBipolar.Values.Error ), ParameterDefaults.NumericDefault<SignalBipolar, SignalBipolar.Values>( "PG", "NumericBad" ).BaseValue );
            Assert.AreEqual( System.Convert.ToInt64( SignalBipolar.Values.Error ), ParameterDefaults.NumericDefault<SignalBipolar, SignalBipolar.Values>( "PG", "Missing" ).BaseValue );

            Assert.IsTrue( ParameterDefaults.BooleanDefault( "PG", "BooleanTrue" ) );
            Assert.IsFalse( ParameterDefaults.BooleanDefault( "PG", "BooleanBad" ) );
            Assert.IsFalse( ParameterDefaults.BooleanDefault( "PG", "Missing" ) );
            Assert.IsFalse( ParameterDefaults.BooleanPropertyDefault( "Missing" ) );

            Assert.AreEqual( SignalBipolar.Values.NotFitted, ParameterDefaults.EnumDefault<SignalBipolar.Values>( "PG", "EnumValid" ) );
            Assert.AreEqual( default( SignalBipolar.Values ), ParameterDefaults.EnumDefault<SignalBipolar.Values>( "PG", "EnumBad" ) );
            Assert.AreEqual( default( SignalBipolar.Values ), ParameterDefaults.EnumDefault<SignalBipolar.Values>( "PG", "Missing" ) );
            Assert.AreEqual( default( SignalBipolar.Values ), ParameterDefaults.EnumPropertyDefault<SignalBipolar.Values>( "Missing" ) );

            Assert.AreEqual( SignalBipolar.Values.NotFitted, ParameterDefaults.SetterPropertyDefault<SignalBipolar.Values>( "SetterEmpty" ) );
            Assert.AreEqual( SignalBipolar.Values.NotFitted, ParameterDefaults.SetterPropertyDefault<SignalBipolar.Values>( "SetterValid" ) );
            Assert.AreEqual( default( SignalBipolar.Values ), ParameterDefaults.SetterPropertyDefault<SignalBipolar.Values>( "SetterBad" ) );

            Assert.AreEqual( 42UL, ParameterDefaults.UnsignedNumericDefault( "PG", "Unsigned" ) );
            Assert.AreEqual( 0UL, ParameterDefaults.UnsignedNumericDefault( "PG", "UnsignedBad" ) );
            Assert.AreEqual( 0UL, ParameterDefaults.UnsignedNumericDefault( "PG", "Missing" ) );
        }
        finally
        {
            try
            {
                File.Delete( filename );
            }
            catch ( IOException )
            {
            }
        }
    }

    [TestMethod()]
    public void InvalidAndEmptyParameterDefaultsCoverLoadBranches()
    {
        string badDefaults = Path.Combine( Path.GetTempPath(), $"{Guid.NewGuid()}.xml" );
        File.WriteAllText( badDefaults, "<AVXParameterDefinitions><Parameter" );

        Assert.IsFalse( ParameterDefaults.Initialise( badDefaults ) );
        Assert.IsTrue( ParameterDefaults.Initialise( ModelCoverageTestHelpers.CreateParameterDefaultsFile() ) );
        Assert.AreEqual( SignalBipolar.Values.NotFitted, ParameterDefaults.SetterPropertyDefault<SignalBipolar.Values>( "MissingSetter" ) );
    }
}
