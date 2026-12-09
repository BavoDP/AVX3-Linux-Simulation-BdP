# TODO

1. `HamJet.Diagnostics.App\Source\ApplicationNotifications\NotificationDispatcher.cs`: Make `NotificationDispatcher` disposable and clean up unmanaged resources (`_logWriter`, `_applicationNotificationIsWaiting`, `_cancellationTokenSource`). Make `Stop()` idempotent and null-safe. Reason: these resources are never disposed and `Stop()` assumes `_logWriter` is non-null, which can leak handles and cause shutdown issues.

2. `HamJet.Diagnostics.App\Source\ApplicationNotifications\NotificationDispatcher.cs`: Set the notification dispatch thread to background so it doesn't keep processes alive. Reason: `IsBackground = false` can keep a process alive after foreground work is done; for a diagnostic logger, background is usually correct.

3. `HamJet.Diagnostics.App\Source\ApplicationNotifications\Notify.cs`: Fix synchronization in `AppTaskNotificationPool`: replace `Mutex` with `lock` and use `try/finally` or `Interlocked.Increment` for `_nextIdentifier`. Reason: `Mutex` without `try/finally` risks leaving it locked if an exception is thrown; a `lock` or `Interlocked` is safer and simpler.

4. `HamJet.Diagnostics.App\Source\ApplicationNotifications\Notify.cs`: Avoid `ContainsKey` + indexer double lookup; use `TryGetValue` and remove tasks from `_taskNotifications` to avoid unbounded growth. Reason: double lookups are inefficient and the dictionary currently never removes tasks, so it can grow without bound.

5. `HamJet.Diagnostics.App\Source\ApplicationNotifications\Alert.cs`: Align `Alert` methods with `Notify.IsInitialised` and null checks to avoid NREs in `SetProgress`, `StepProgress`, and `TaskProgressIncrement`. Reason: these methods can call `Notify.GetCurrentTask` before init and then dereference null, unlike other guarded methods.

6. `HamJet.Diagnostics.App\Source\ApplicationNotifications\NotificationDispatcher.cs`: Consider replacing manual queue + `AutoResetEvent` with `Channel<T>` for safer producer/consumer logic. Reason: `System.Threading.Channels` simplifies the loop and handles cancellation/backpressure more robustly than manual `WaitAny`.

7. `HamJet.Diagnostics.App\Source\ApplicationNotifications\NotificationDispatcher.cs`: Handle Windows-only API usage without CA1416 pragmas by using `net8.0-windows` platform annotations where appropriate. Reason: this removes the need for suppressions and makes platform intent explicit.

8. `HamJet.Diagnostics.App\HamJet.Diagnostics.App.v1.csproj`, `HamJet.Diagnostics.App\Source\ApplicationNotifications\HelperClasses\ApplicationNotificationArgs.cs`, `HamJet.Diagnostics.App\Source\UserDialogue\HelperClasses\UserResponse.cs`: Enable nullable (phase in with `#nullable enable` per file) and remove unused usings. Reason: nullable helps catch hidden null issues post-port, and unused usings add noise.

9. `HamJet.Diagnostics.App\Source\ApplicationNotifications\HelperClasses\ApplicationNotification.cs`, `HamJet.Diagnostics.App\Source\ApplicationNotifications\HelperClasses\ApplicationNotificationArgs.cs`: Make DTO-style types immutable (`init`/`readonly`) where possible to reduce accidental mutation across threads. Reason: immutability reduces cross-thread mutation risks and makes data flow easier to reason about.
