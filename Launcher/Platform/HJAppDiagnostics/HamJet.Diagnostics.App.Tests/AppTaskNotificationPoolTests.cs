using FluentAssertions;
using Xunit;

namespace HamJet.Diagnostics.App.v1.Tests;

public class AppTaskNotificationPoolTests
{
    [Fact]
    public void GetNewTask_AllocatesAndStacksByColumn()
    {
        var pool = new AppTaskNotificationPool();

        var task0 = pool.GetNewTask(true, Column.Column0);
        var task1 = pool.GetNewTask(true, Column.Column1);
        var taskNone = pool.GetNewTask(true, Column.None);

        pool.GetCurrentTask(Column.Column0).Should().Be(task0);
        pool.GetCurrentTask(Column.Column1).Should().Be(task1);
        pool.GetCurrentTask(Column.None).Should().Be(taskNone);
    }

    [Fact]
    public void GetCurrentTask_FallsBack_WhenColumnStackEmpty()
    {
        var pool = new AppTaskNotificationPool();

        var taskNone = pool.GetNewTask(true, Column.None);

        pool.GetCurrentTask(Column.Column0).Should().Be(taskNone);
        pool.GetCurrentTask(Column.Column1).Should().Be(taskNone);
    }

    [Fact]
    public void GetTask_ReturnsExistingOrNull()
    {
        var pool = new AppTaskNotificationPool();

        var task = pool.GetNewTask(true, Column.None);

        pool.GetTask(task.Identifier).Should().Be(task);
        pool.GetTask(task.Identifier + 1).Should().BeNull();
    }

    [Fact]
    public void RemoveTask_SetsInactiveAndPopsByColumn()
    {
        var pool = new AppTaskNotificationPool();

        var task0 = pool.GetNewTask(true, Column.Column0);
        var task1 = pool.GetNewTask(true, Column.Column1);
        var taskNone = pool.GetNewTask(true, Column.None);

        pool.RemoveTask(task0.Identifier, Column.Column0);
        pool.RemoveTask(task1.Identifier, Column.Column1);
        pool.RemoveTask(taskNone.Identifier, Column.None);

        task0.IsActive.Should().BeFalse();
        task1.IsActive.Should().BeFalse();
        taskNone.IsActive.Should().BeFalse();

        pool.RemoveTask(999, Column.None);
    }
}
