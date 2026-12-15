using System.Diagnostics;
using System.Reflection;

namespace HamJet.Diagnostics.App.v1.Tests;

internal static class TestHelpers
{
    public static string CreateTempDirectory()
    {
        string path = Path.Combine(Path.GetTempPath(), "HamJet.Diagnostics.App.Tests", Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(path);
        return path;
    }

    public static void ResetNotify()
    {
        var notifyType = typeof(Notify);
        var dispatcherField = notifyType.GetField("_notificationDispatcher", BindingFlags.NonPublic | BindingFlags.Static);

        if (dispatcherField?.GetValue(null) is NotificationDispatcher dispatcher)
        {
            SafeStopDispatcher(dispatcher);
        }

        dispatcherField?.SetValue(null, null);

        var poolField = notifyType.GetField("_appTaskNotificationPool", BindingFlags.NonPublic | BindingFlags.Static);
        poolField?.SetValue(null, null);
    }

    public static T? GetStaticField<T>(Type type, string name)
    {
        var field = type.GetField(name, BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static)!;
        return (T?)field.GetValue(null);
    }

    public static void SetStaticField(Type type, string name, object value)
    {
        var field = type.GetField(name, BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static)!;
        field.SetValue(null, value);
    }

    public static T? GetInstanceField<T>(object instance, string name)
    {
        var field = instance.GetType().GetField(name, BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Instance)!;
        return (T?)field.GetValue(instance);
    }

    public static void SetInstanceField(object instance, string name, object value)
    {
        var field = instance.GetType().GetField(name, BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Instance)!;
        field.SetValue(instance, value);
    }

    public static void SafeStopDispatcher(NotificationDispatcher dispatcher)
    {
        if (dispatcher == null)
        {
            return;
        }

        var tokenSource = GetInstanceField<CancellationTokenSource>(dispatcher, "_cancellationTokenSource");
        var thread = GetInstanceField<Thread>(dispatcher, "_notificationDispatchThread");
        var waitEvent = GetInstanceField<AutoResetEvent>(dispatcher, "_applicationNotificationIsWaiting");
        var logWriter = GetInstanceField<StreamWriter>(dispatcher, "_logWriter");

        tokenSource?.Cancel();
        waitEvent?.Set();

        thread?.Join();

        logWriter?.Close();
    }

    public static object? InvokePrivate(object instance, string name, params object[] args)
    {
        var method = instance.GetType().GetMethod(name, BindingFlags.NonPublic | BindingFlags.Instance)!;
        return method.Invoke(instance, args);
    }

    public static object? InvokePrivateStatic(Type type, string name, params object[] args)
    {
        var method = type.GetMethod(name, BindingFlags.NonPublic | BindingFlags.Static)!;
        return method.Invoke(null, args);
    }

    public static void WaitFor(Func<bool> condition, int timeoutMs = 2000)
    {
        var sw = Stopwatch.StartNew();
        while (sw.ElapsedMilliseconds < timeoutMs)
        {
            if (condition())
            {
                return;
            }
            System.Threading.Thread.Sleep(10);
        }

        throw new TimeoutException("Condition not met in time.");
    }
}

internal sealed class ThrowingStream : Stream
{
    public override bool CanRead => false;
    public override bool CanSeek => false;
    public override bool CanWrite => true;
    public override long Length => 0;
    public override long Position { get => 0; set { } }

    public override void Flush() { }

    public override int Read(byte[] buffer, int offset, int count) => 0;

    public override long Seek(long offset, SeekOrigin origin) => 0;

    public override void SetLength(long value) { }

    public override void Write(byte[] buffer, int offset, int count)
    {
        throw new IOException("Forced write failure");
    }
}
