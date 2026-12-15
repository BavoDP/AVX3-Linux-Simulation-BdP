using FluentAssertions;
using Xunit;

namespace HamJet.Diagnostics.App.v1.Tests;
public class RecordTests
{
    [Fact]
    public void TaskStart_ReturnsMinusOne_WhenNotInitialised()
    {
        TestHelpers.ResetNotify();

        Record.TaskStart("t", "c").Should().Be(-1);
        Record.TaskStart("t").Should().Be(-1);
    }

    [Fact]
    public void TaskStart_UsesCurrentTaskCategory_WhenPresent()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        _ = Record.TaskStart("primary", "Cat", Column.Column0);
        int subId = Record.TaskStart("sub", Column.Column0);

        var subTask = Notify.GetTask(subId);
        subTask.Category.Should().Be("Cat");

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskStart_UsesEmptyCategory_WhenNoCurrentTask()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        int subId = Record.TaskStart("sub", Column.Column1);

        var subTask = Notify.GetTask(subId);
        subTask.Category.Should().Be("");

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskEnd_HandlesMissingTask()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        Record.TaskEnd(999, TaskResult.Failure);

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskEnd_EndsExistingTask()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        int taskId = Record.TaskStart("primary", "Cat", Column.None);

        Record.TaskEnd(taskId, TaskResult.Success);

        var task = Notify.GetTask(taskId);
        task.IsActive.Should().BeFalse();

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskUpdates_HandleMissingAndExistingTasks()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        Record.TaskProgressUpdate(10, Column.Column0);
        Record.TaskDetail("detail", Column.Column0);
        Record.TaskInfo("info", Column.Column0);
        Record.TaskError("error", Column.Column0);
        Record.TaskException(new Exception("ex"), Column.Column0);

        int taskId = Record.TaskStart("primary", "Cat", Column.Column0);

        Record.TaskProgressUpdate(10, Column.Column0);
        Record.TaskDetail("detail", Column.Column0);
        Record.TaskInfo("info", Column.Column0);
        Record.TaskError("error", Column.Column0);
        Record.TaskException(new Exception("ex"), Column.Column0);

        Record.TaskEnd(taskId, TaskResult.Done);

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void Diagnostics_WriteDebugLines_WhenRequested()
    {
        TestHelpers.ResetNotify();

        Record.Detail("detail", "cat", "None", outputToDebug: true);
        Record.Detail("detail", "cat", "None", outputToDebug: false);

        Record.Info("info", "cat", "None", outputToDebug: true);
        Record.Info("info", "cat", "None", outputToDebug: false);

        Record.Error("error", "cat", "None", outputToDebug: true);
        Record.Error("error", "cat", "None", outputToDebug: false);

        Record.Exception(new Exception("ex"), Column.None, outputToDebug: true);
        Record.Exception(new Exception("ex"), Column.None, outputToDebug: false);
    }

    [Fact]
    public void Stop_ForwardsToNotify()
    {
        TestHelpers.ResetNotify();

        Record.Stop();
    }
}
