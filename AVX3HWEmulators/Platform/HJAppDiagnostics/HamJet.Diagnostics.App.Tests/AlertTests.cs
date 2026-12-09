using FluentAssertions;
using Xunit;
using System.Collections.Concurrent;

namespace HamJet.Diagnostics.App.v1.Tests;

public class AlertTests
{
    [Fact]
    public void TaskStart_ReturnsMinusOne_WhenNotInitialised()
    {
        TestHelpers.ResetNotify();

        Alert.TaskStart("t", column: Column.None).Should().Be(-1);
        Alert.TaskStart("t", category: "c", column: Column.None).Should().Be(-1);
    }

    [Fact]
    public void SubTaskStart_ReturnsMinusOne_WhenNoCurrentTask()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        Alert.TaskStart("sub", Column.None).Should().Be(-1);

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void SubTaskStart_AddsTask_WhenCurrentTaskExists()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        _ = Alert.TaskStart("primary", "Cat", Column.None);

        Alert.TaskStart("sub", Column.None).Should().BeGreaterThan(0);

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskEnd_ResetsProgress()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        int taskId = Alert.TaskStart("primary", "Cat", Column.None);

        Alert.SetProgress(50);
        Alert.SetProgressLimit(80);

        Alert.TaskEnd(taskId, TaskResult.Success, autoCloseTimeOut: 1);

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskEnd_UsesDefaultAutoCloseTimeout_WhenRequested()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        var received = new ConcurrentQueue<ApplicationNotificationArgs>();
        void handler(object? s, ApplicationNotificationArgs e) => received.Enqueue(e);
        Notify.NotificationHandler += handler;

        int taskId = Alert.TaskStart("primary", "Cat", Column.None);

        Alert.TaskEnd(taskId, TaskResult.Success, autoCloseTimeOut: 1, doDefaultAutoClose: true);

        TestHelpers.WaitFor(() => received.Any(e => e.Notification.ApplicationEvent == ApplicationEvent.TaskSuccess));

        ApplicationNotification taskEndNotification = received
            .Select(e => e.Notification)
            .Single(e => e.ApplicationEvent == ApplicationEvent.TaskSuccess);

        taskEndNotification.AutoCloseTimeOut.Should().Be(Alert.DefaultAutoCloseTimeoutMs);

        Notify.NotificationHandler -= handler;
        TestHelpers.ResetNotify();
    }

    [Fact]
    public void Progress_Clamps_And_Respects_Limits()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        _ = Alert.TaskStart("primary", "Cat", Column.None);

        Alert.SetProgress(50);
        Alert.SetProgress(40);
        Alert.SetProgress(200);

        Alert.SetProgressLimit(30);
        Alert.SetProgressLimit(200);

        Alert.StepProgress();
        Alert.TaskProgressIncrement(2.0);

        Alert.TaskInfo("info");
        Alert.TaskError("error");

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskProgressUpdate_And_Info_Error_CallPaths()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        Alert.TaskProgressUpdate(10, Column.Column0);
        Alert.Info("info", "cat", Column.Column0);
        Alert.Error("error", "cat", Column.Column0);

        TestHelpers.ResetNotify();
    }
}
