using FluentAssertions;
using Xunit;

namespace HamJet.Diagnostics.App.v1.Tests;

public class ApplicationNotificationTests
{
    [Fact]
    public void ConstructorWithoutTaskId_SetsDefaults()
    {
        var notification = new ApplicationNotification("Src", NotificationPurpose.Diagnostic, ApplicationEvent.Info, true, "Cat", Column.None, "Text", 12.3);

        notification.TaskIdentifier.Should().Be(-1);
        notification.AutoCloseTimeOut.Should().Be(Timeout.Infinite);
        notification.IsColumnSpecific.Should().BeFalse();
        notification.IsPrimary.Should().BeTrue();
    }

    [Fact]
    public void ConstructorWithTaskId_SetsValues()
    {
        var notification = new ApplicationNotification("Src", NotificationPurpose.TaskTracking, ApplicationEvent.TaskStart, 123, true, "Cat", Column.Column0, "Text", 1.2, 9);

        notification.TaskIdentifier.Should().Be(123);
        notification.AutoCloseTimeOut.Should().Be(9);
        notification.IsColumnSpecific.Should().BeTrue();
    }

    [Fact]
    public void ApplicationNotificationArgs_NotificationProperty_GetterAndSetter_Work()
    {
        var first = new ApplicationNotification("Src1", NotificationPurpose.Diagnostic, ApplicationEvent.Info, true, "Cat", Column.None, "Text1", 0.0);
        var second = new ApplicationNotification("Src2", NotificationPurpose.UserAlert, ApplicationEvent.Error, true, "Cat", Column.Column0, "Text2", 0.0);

        var args = new ApplicationNotificationArgs(first);
        args.Notification.Should().BeSameAs(first);

        args.Notification = second;
        args.Notification.Should().BeSameAs(second);
    }
}
