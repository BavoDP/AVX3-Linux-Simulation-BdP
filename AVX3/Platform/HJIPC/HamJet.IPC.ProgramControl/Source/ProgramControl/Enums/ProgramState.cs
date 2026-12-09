
namespace HamJet.IPC.ProgramControl
{
    public enum ProgramState
    {
        NotRunning = 0,
        Running = 1,
        Stopped = 2,
        Crashed = 3,
        FailedToRun = 4,
        ForciblyKilled = 5,
    }
}
