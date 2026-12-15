
namespace HamJet.Models.Support
{
    /// <summary>
    /// Generic Status of an Aspect of the System.
    /// Anything non-zero is not-Ok, and values are deliberately arranged from
    /// least important to most important.
    /// </summary>
    public enum AspectStatus
    {
        Ok = 0,
        Updating = 1,
        Unknown = 2,
        Warning = 3,
        Problem = 4
    }
}