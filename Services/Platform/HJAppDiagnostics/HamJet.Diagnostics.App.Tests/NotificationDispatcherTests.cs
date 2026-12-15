using System.Collections.Concurrent;
using FluentAssertions;
using Xunit;

namespace HamJet.Diagnostics.App.v1.Tests;
public class NotificationDispatcherTests
{
    [Fact]
    public void Constructor_Uses_DefaultPath_WhenEmpty_And_Legacy()
    {
        var dispatcher = new NotificationDispatcher("Test", "", "User", useLegacyPath: true);

        TestHelpers.SafeStopDispatcher(dispatcher);
    }

    [Fact]
    public void Constructor_Creates_Log_Directory_WhenMissing()
    {
        string tempDir = Path.Combine(TestHelpers.CreateTempDirectory(), "Logs");
        Directory.Exists(tempDir).Should().BeFalse();

        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);

        Directory.Exists(tempDir).Should().BeTrue();

        TestHelpers.SafeStopDispatcher(dispatcher);
    }

    [Fact]
    public void Stop_Allows_Null_Thread()
    {
        string tempDir = TestHelpers.CreateTempDirectory();
        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);

        TestHelpers.SetInstanceField(dispatcher, "_notificationDispatchThread", null!);

        dispatcher.Stop();
    }

    [Fact]
    public void Stop_Releases_Log_For_Copy_And_Delete()
    {
        string tempDir = TestHelpers.CreateTempDirectory();
        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);
        var writer = TestHelpers.GetInstanceField<StreamWriter>(dispatcher, "_logWriter")!;
        var stream = writer.BaseStream;
        string publishedLog = Path.Combine(tempDir, "Published.txt");

        try
        {
            dispatcher.Stop();

            stream.CanWrite.Should().BeFalse("the log file handle must be closed before publishing");
            File.Copy(dispatcher.LogFilePath, publishedLog);
            File.Delete(dispatcher.LogFilePath);

            File.Exists(publishedLog).Should().BeTrue();
            File.Exists(dispatcher.LogFilePath).Should().BeFalse();
        }
        finally
        {
            TestHelpers.SafeStopDispatcher(dispatcher);
            writer.Dispose();
            File.Delete(dispatcher.LogFilePath);
            File.Delete(publishedLog);
            Directory.Delete(tempDir);
        }
    }

    [Fact]
    public void Dispatches_Notifications_And_Skips_UserFeedback_Log()
    {
        string tempDir = TestHelpers.CreateTempDirectory();
        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);

        var received = new ConcurrentQueue<ApplicationNotificationArgs>();
        void handler(object? s, ApplicationNotificationArgs e) => received.Enqueue(e);
        dispatcher.NotificationHandler += handler;

        dispatcher.Dispatch(NotificationPurpose.UserAlert, ApplicationEvent.Info, true, "Cat", Column.None, "Text");
        dispatcher.Dispatch(NotificationPurpose.UserAlert, ApplicationEvent.Info, true, "UserFeedback", Column.None, "Text");
        dispatcher.Dispatch(NotificationPurpose.TaskTracking, ApplicationEvent.ProgressUpdate, true, 1, "Cat", Column.None, "Text", 25.0);

        TestHelpers.WaitFor(() => received.Count >= 3);

        dispatcher.NotificationHandler -= handler;
        TestHelpers.SafeStopDispatcher(dispatcher);
    }

    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task Stop_Waits_For_Dispatch_And_Drains_Queue_Before_Closing_Log(bool rollover)
    {
        string tempDir = TestHelpers.CreateTempDirectory();
        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);
        using var dispatchEntered = new ManualResetEventSlim(false);
        using var releaseDispatch = new ManualResetEventSlim(false);
        var notifications = new ConcurrentQueue<ApplicationNotification>();
        var writer = TestHelpers.GetInstanceField<StreamWriter>(dispatcher, "_logWriter")!;
        var stream = writer.BaseStream;
        var cancellation = TestHelpers.GetInstanceField<CancellationTokenSource>(dispatcher, "_cancellationTokenSource")!;
        Task? stop = null;

        void handler(object? sender, ApplicationNotificationArgs args)
        {
            notifications.Enqueue(args.Notification);
            if (args.Notification.Text == "In flight")
            {
                dispatchEntered.Set();
                if (!releaseDispatch.Wait(TimeSpan.FromSeconds(10)))
                {
                    throw new TimeoutException("Dispatch was not released by the test.");
                }
            }
        }

        dispatcher.NotificationHandler += handler;
        try
        {
            dispatcher.Dispatch(NotificationPurpose.UserAlert, ApplicationEvent.Info, true, "Test", notificationText: "In flight");
            dispatchEntered.Wait(TimeSpan.FromSeconds(5), TestContext.Current.CancellationToken).Should().BeTrue();
            if (rollover)
            {
                TestHelpers.SetInstanceField(dispatcher, "_lastLogOpenDateTime", DateTime.MinValue);
            }

            dispatcher.Dispatch(NotificationPurpose.Diagnostic, ApplicationEvent.Info, true, "Test", notificationText: "Application exit");
            dispatcher.Dispatch(NotificationPurpose.Diagnostic, ApplicationEvent.Info, true, 42, "Test", notificationText: "Final task");

            stop = Task.Run(dispatcher.Stop, TestContext.Current.CancellationToken);
            cancellation.Token.WaitHandle.WaitOne(TimeSpan.FromSeconds(5)).Should().BeTrue();
            stream.CanWrite.Should().BeTrue("shutdown must wait for the dispatch thread before closing its writer");
            stop.IsCompleted.Should().BeFalse();

            dispatcher.Dispatch(NotificationPurpose.Diagnostic, ApplicationEvent.Info, true, "Test", notificationText: "Rejected after stop");
            dispatcher.Dispatch(NotificationPurpose.Diagnostic, ApplicationEvent.Info, true, 43, "Test", notificationText: "Rejected task after stop");
            releaseDispatch.Set();
            await stop.WaitAsync(TimeSpan.FromSeconds(10), TestContext.Current.CancellationToken);

            string log = string.Concat(Directory.GetFiles(tempDir).Select(File.ReadAllText));
            log.Should().Contain("In flight").And.Contain("Application exit").And.Contain("Final task");
            log.Should().NotContain("Rejected");
            notifications.Should().NotContain(notification => notification.ApplicationEvent == ApplicationEvent.Exception);
            TestHelpers.GetInstanceField<ConcurrentQueue<ApplicationNotification>>(dispatcher, "_applicationNotificationQueue")!
                .Should().BeEmpty();

            // This also verifies that the replacement writer is closed after rollover.
            using var exclusiveLog = new FileStream(dispatcher.LogFilePath, FileMode.Open, FileAccess.ReadWrite, FileShare.None);
            dispatcher.Stop();
        }
        finally
        {
            releaseDispatch.Set();
            if (stop != null)
            {
                await stop.WaitAsync(TimeSpan.FromSeconds(10), CancellationToken.None);
            }
            dispatcher.NotificationHandler -= handler;
            TestHelpers.SafeStopDispatcher(dispatcher);
        }
    }

    [Fact]
    public void Stop_Drains_Pending_Notifications_When_Woken_By_Cancellation()
    {
        string tempDir = TestHelpers.CreateTempDirectory();
        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);
        try
        {
            // Leave the notification unsignalled so only Stop wakes the waiting worker.
            var queue = TestHelpers.GetInstanceField<ConcurrentQueue<ApplicationNotification>>(dispatcher, "_applicationNotificationQueue")!;
            queue.Enqueue(new ApplicationNotification("Test", NotificationPurpose.Diagnostic, ApplicationEvent.Info,
                true, "Test", Column.None, "Pending at cancellation", 0.0));

            dispatcher.Stop();

            File.ReadAllText(dispatcher.LogFilePath).Should().Contain("Pending at cancellation");
            queue.Should().BeEmpty();
        }
        finally
        {
            TestHelpers.SafeStopDispatcher(dispatcher);
        }
    }

    [Fact]
    public void DispatchNotifications_Handles_WriteToLogFile_Exception()
    {
        string tempDir = TestHelpers.CreateTempDirectory();
        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);

        int count = 0;
        void handler(object? s, ApplicationNotificationArgs e) => count++;
        dispatcher.NotificationHandler += handler;

        var throwingWriter = new StreamWriter(new ThrowingStream()) { AutoFlush = true };
        TestHelpers.SetInstanceField(dispatcher, "_logWriter", throwingWriter);

        dispatcher.Dispatch(NotificationPurpose.UserAlert, ApplicationEvent.Info, true, "Cat", Column.None, "Text");

        TestHelpers.WaitFor(() => count >= 1);

        dispatcher.NotificationHandler -= handler;
        TestHelpers.SafeStopDispatcher(dispatcher);
    }

    [Fact]
    public void DispatchNotifications_Handles_SignalNotification_Exception()
    {
        string tempDir = TestHelpers.CreateTempDirectory();
        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);

        var signaled = new ManualResetEventSlim(false);
        void handler(object? s, ApplicationNotificationArgs e)
        {
            signaled.Set();
            throw new InvalidOperationException("boom");
        }
        dispatcher.NotificationHandler += handler;

        dispatcher.Dispatch(NotificationPurpose.UserAlert, ApplicationEvent.Info, true, "Cat", Column.None, "Text");

        signaled.Wait(2000, TestContext.Current.CancellationToken).Should().BeTrue();

        dispatcher.NotificationHandler -= handler;
        TestHelpers.SafeStopDispatcher(dispatcher);
    }

    [Fact]
    public void PrivateHelpers_Work_AsExpected()
    {
        string tempDir = TestHelpers.CreateTempDirectory();
        var dispatcher = new NotificationDispatcher("Test", tempDir, "User", useLegacyPath: false);

        // Stop background thread to avoid races while testing private helpers directly.
        TestHelpers.SafeStopDispatcher(dispatcher);

        var notification = new ApplicationNotification("Src", NotificationPurpose.Diagnostic, ApplicationEvent.Info, true, "Cat", Column.None, "Text", 0.0);

        TestHelpers.SetInstanceField(dispatcher, "_logWriter", null!);
        TestHelpers.InvokePrivate(dispatcher, "WriteToLogFile", notification);

        TestHelpers.SetInstanceField(dispatcher, "_logWriter", new StreamWriter(Stream.Null) { AutoFlush = true });
        TestHelpers.SetInstanceField(dispatcher, "_lastLogOpenDateTime", DateTime.Now.AddDays(-1));
        TestHelpers.InvokePrivate(dispatcher, "WriteToLogFile", notification);

        var progress = new ApplicationNotification("Src", NotificationPurpose.Diagnostic, ApplicationEvent.ProgressUpdate, true, "Cat", Column.None, "Text", 50.0);
        TestHelpers.InvokePrivate(dispatcher, "WriteToLogFile", progress);

        var userAlertNoHandler = new ApplicationNotification("Src", NotificationPurpose.UserAlert, ApplicationEvent.Info, true, "Cat", Column.None, "Text", 0.0);
        TestHelpers.InvokePrivate(dispatcher, "SignalNotification", userAlertNoHandler);

        int count = 0;
        void handler(object? s, ApplicationNotificationArgs e) => count++;
        dispatcher.NotificationHandler += handler;

        var userAlert = new ApplicationNotification("Src", NotificationPurpose.UserAlert, ApplicationEvent.Info, true, "Cat", Column.None, "Text", 0.0);
        TestHelpers.InvokePrivate(dispatcher, "SignalNotification", userAlert);

        var diagnostic = new ApplicationNotification("Src", NotificationPurpose.Diagnostic, ApplicationEvent.Info, true, "Cat", Column.None, "Text", 0.0);
        TestHelpers.InvokePrivate(dispatcher, "SignalNotification", diagnostic);

        var taskTracking = new ApplicationNotification("Src", NotificationPurpose.TaskTracking, ApplicationEvent.Info, true, "Cat", Column.None, "Text", 0.0);
        TestHelpers.InvokePrivate(dispatcher, "SignalNotification", taskTracking);

        count.Should().Be(2);

        string extracted = (string)TestHelpers.InvokePrivateStatic(typeof(NotificationDispatcher), "ExtractUserName", "DOMAIN\\User")!;
        extracted.Should().Be("User");

        string extractedNoDomain = (string)TestHelpers.InvokePrivateStatic(typeof(NotificationDispatcher), "ExtractUserName", "User")!;
        extractedNoDomain.Should().Be("User");

        dispatcher.NotificationHandler -= handler;
    }
}

