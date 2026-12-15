using FluentAssertions;
using Xunit;

namespace HamJet.Diagnostics.App.v1.Tests;
public class VersionNumberTests
{
    [Fact]
    public void VersionNumber_Fields_AreAccessible()
    {
        var versionType = typeof(Record).Assembly.GetType("HamJet.Versioning.VersionNumber", throwOnError: true)!;

        var major = (ushort)versionType.GetField("Major")!.GetValue(null)!;
        var minor = (ushort)versionType.GetField("Minor")!.GetValue(null)!;
        var patch = (ushort)versionType.GetField("Patch")!.GetValue(null)!;
        var build = (uint)versionType.GetField("Build")!.GetValue(null)!;
        var stage = versionType.GetField("Stage")!.GetValue(null);
        var asm = (string)versionType.GetField("AssemblyVersion")!.GetValue(null)!;
        var file = (string)versionType.GetField("FileVersion")!.GetValue(null)!;
        var product = (string)versionType.GetField("ProductVersion")!.GetValue(null)!;

        major.Should().BeGreaterThanOrEqualTo((ushort)0);
        minor.Should().BeGreaterThanOrEqualTo((ushort)0);
        patch.Should().BeGreaterThanOrEqualTo((ushort)0);
        build.Should().BeGreaterThanOrEqualTo((uint)0);
        stage.Should().NotBeNull();
        asm.Should().NotBeNullOrWhiteSpace();
        file.Should().NotBeNullOrWhiteSpace();
        product.Should().NotBeNullOrWhiteSpace();
    }
}
