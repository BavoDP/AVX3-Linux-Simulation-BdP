
namespace HamJet.Models.SystemModels.AVX3
{
    /// <summary>
    /// Status of a Package Version.
    /// Anything non-zero is not-Ok, and values are deliberately arranged from
    /// least important to most important.
    /// This is so that when working with a collection of statuses (stati?) the
    /// most important value can be easily determined with a simple arithmetic
    /// comparison, and it will take precedence over less important ones.
    /// </summary>

    public enum PackageVersionStatus
    {
        // This is the 'Ok' state - Released code is 'Ok' code
        Release = 0,
        // Note that these are arranged in order from least severe to most severe.
        // There are parts of the code that do an arithmetic comparison and expect
        // this ordering. BE CAREFUL IF YOU CHANGE IT!!!
        Unavailable = 1,
        Updating = 2,

        Mismatched = 3,
        Experimental = 4,
        Developmental = 5
    }
}
