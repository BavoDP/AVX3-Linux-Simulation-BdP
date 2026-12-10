using System.Collections.Concurrent;
using FluentAssertions;
using Xunit;

namespace HamJet.Diagnostics.App.v1.Tests;
public class NotifyTests
{
    [Fact]
    public void ConvertToColumn_MapsExpectedValues()
    {
        Notify.ConvertToColumn("Network0").Should().Be(Column.Column0);
        Notify.ConvertToColumn("Column0").Should().Be(Column.Column0);
        Notify.ConvertToColumn("0").Should().Be(Column.Column0);

        Notify.ConvertToColumn("Network1").Should().Be(Column.Column1);
        Notify.ConvertToColumn("Column1").Should().Be(Column.Column1);
        Notify.ConvertToColumn("1").Should().Be(Column.Column1);

        Notify.ConvertToColumn("None").Should().Be(Column.None);
    }

    [Fact]
    public void Initialise_IsIdempotent_And_StopClears()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();

        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);
        Notify.IsInitialised.Should().BeTrue();

        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);
        Notify.IsInitialised.Should().BeTrue();

        Notify.Stop();
        Notify.IsInitialised.Should().BeFalse();
    }

    [Fact]
    public void Detail_Info_Error_Exception_NoDispatcher_NoThrow()
    {
        TestHelpers.ResetNotify();

        Notify.Detail(NotificationPurpose.Diagnostic, "text", "cat", Column.None);
        Notify.Info(NotificationPurpose.Diagnostic, "text", "cat", Column.None);
        Notify.Error(NotificationPurpose.Diagnostic, "text", "cat", Column.None);
        Notify.Exception(NotificationPurpose.Diagnostic, new InvalidOperationException("boom"), Column.None);
    }

    [Fact]
    public void TaskNotifications_DispatchExpectedEvents()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        var received = new ConcurrentQueue<ApplicationNotificationArgs>();
        void handler(object? s, ApplicationNotificationArgs e) => received.Enqueue(e);
        Notify.NotificationHandler += handler;

        var task = new AppTaskNotification(101, true)
        {
            Category = "Cat",
            Column = Column.Column0,
            Text = "Text"
        };

        Notify.Exception(NotificationPurpose.Diagnostic, new Exception("boom"), Column.Column1);

        Notify.AppTaskStart(NotificationPurpose.TaskTracking, task);
        Notify.AppTaskProgressUpdate(NotificationPurpose.TaskTracking, task, 10.0);
        Notify.AppTaskDetail(NotificationPurpose.TaskTracking, task, "detail");
        Notify.AppTaskInfo(NotificationPurpose.TaskTracking, task, "info");
        Notify.AppTaskError(NotificationPurpose.TaskTracking, task, "error");
        Notify.AppTaskException(NotificationPurpose.TaskTracking, task, new Exception("ex"));

        task.Result = TaskResult.Success;
        Notify.AppTaskEnd(NotificationPurpose.TaskTracking, task);

        task.Result = TaskResult.Failure;
        Notify.AppTaskEnd(NotificationPurpose.TaskTracking, task);

        task.Result = TaskResult.Abort;
        Notify.AppTaskEnd(NotificationPurpose.TaskTracking, task);

        task.Result = TaskResult.Done;
        Notify.AppTaskEnd(NotificationPurpose.TaskTracking, task);

        Notify.TestsComplete();

        TestHelpers.WaitFor(() => received.Count >= 8);

        Notify.NotificationHandler -= handler;
        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskNotifications_NullTask_NoThrow()
    {
        TestHelpers.ResetNotify();

        string tempDir = TestHelpers.CreateTempDirectory();
        Notify.Initialise("Test", tempDir, "User", useLegacyPath: false);

        Notify.AppTaskStart(NotificationPurpose.TaskTracking, null);
        Notify.AppTaskEnd(NotificationPurpose.TaskTracking, null);
        Notify.AppTaskProgressUpdate(NotificationPurpose.TaskTracking, null, 1.0);
        Notify.AppTaskDetail(NotificationPurpose.TaskTracking, null, "detail");
        Notify.AppTaskInfo(NotificationPurpose.TaskTracking, null, "info");
        Notify.AppTaskError(NotificationPurpose.TaskTracking, null, "error");
        Notify.AppTaskException(NotificationPurpose.TaskTracking, null, new Exception("ex"));

        TestHelpers.ResetNotify();
    }

    [Fact]
    public void TaskNotifications_NoDispatcher_NoThrow()
    {
        TestHelpers.ResetNotify();

        var task = new AppTaskNotification(7, true)
        {
            Category = "Cat",
            Column = Column.Column1,
            Text = "Text"
        };

        Notify.AppTaskStart(NotificationPurpose.TaskTracking, task);
        Notify.AppTaskEnd(NotificationPurpose.TaskTracking, task);
        Notify.AppTaskProgressUpdate(NotificationPurpose.TaskTracking, task, 1.0);
        Notify.AppTaskDetail(NotificationPurpose.TaskTracking, task, "detail");
        Notify.AppTaskInfo(NotificationPurpose.TaskTracking, task, "info");
        Notify.AppTaskError(NotificationPurpose.TaskTracking, task, "error");
        Notify.AppTaskException(NotificationPurpose.TaskTracking, task, new Exception("ex"));
    }
}
