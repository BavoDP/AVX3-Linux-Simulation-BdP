using FluentAssertions;
using Xunit;

namespace HamJet.Diagnostics.App.v1.Tests;
public class DialogueTests
{
    [Fact]
    public void RequestUserResponse_TimesOut_WhenNoResponse()
    {
        var dialogueType = typeof(Dialogue<UserAnswer>);
        var list = TestHelpers.GetStaticField<AutoResetEvent[]>(dialogueType, "_responseProvidedEventList")!;
        list[0] = null!;
        list[1] = null!;
        TestHelpers.SetStaticField(dialogueType, "_nextIndex", 0u);

        bool requiredCalled = false;
        bool timeoutCalled = false;

        void requiredHandler(object? s, EventArgs e) => requiredCalled = true;
        void timeoutHandler(object? s, EventArgs e) => timeoutCalled = true;

        Dialogue<UserAnswer>.ResponseRequiredEventHandler += requiredHandler;
        Dialogue<UserAnswer>.ResponseTimeoutHandler += timeoutHandler;

        var response = QuestionDialogue.Ask("Question?", timeout: 0, defaultAnswer: UserAnswer.Yes, async: false);

        response.Value.Should().Be(UserAnswer.Yes);
        Dialogue<UserAnswer>.Message.Should().Be("Question?");
        requiredCalled.Should().BeTrue();
        timeoutCalled.Should().BeTrue();

        Dialogue<UserAnswer>.ResponseRequiredEventHandler -= requiredHandler;
        Dialogue<UserAnswer>.ResponseTimeoutHandler -= timeoutHandler;
    }

    [Fact]
    public void RequestUserResponse_Async_DoesNotWait()
    {
        var dialogueType = typeof(Dialogue<UserAnswer>);
        var list = TestHelpers.GetStaticField<AutoResetEvent[]>(dialogueType, "_responseProvidedEventList")!;
        list[0] = null!;
        list[1] = null!;
        TestHelpers.SetStaticField(dialogueType, "_nextIndex", 0u);

        bool timeoutCalled = false;

        void timeoutHandler(object? s, EventArgs e) => timeoutCalled = true;
        Dialogue<UserAnswer>.ResponseTimeoutHandler += timeoutHandler;

        var response = QuestionDialogue.Ask("Async?", timeout: 1, defaultAnswer: UserAnswer.No, async: true);

        response.Value.Should().Be(UserAnswer.No);
        timeoutCalled.Should().BeFalse();

        Dialogue<UserAnswer>.ResponseTimeoutHandler -= timeoutHandler;
    }

    [Fact]
    public void Respond_SignalsWaitingThreads()
    {
        var dialogueType = typeof(Dialogue<UserAnswer>);
        var list = TestHelpers.GetStaticField<AutoResetEvent[]>(dialogueType, "_responseProvidedEventList")!;

        list[0] = new AutoResetEvent(false);
        list[1] = new AutoResetEvent(false);

        Dialogue<UserAnswer>.Respond(new UserResponse<UserAnswer>(UserAnswer.Yes));

        list[0].WaitOne(0).Should().BeTrue();
        list[1].WaitOne(0).Should().BeTrue();

        list[0] = null!;
        list[1] = null!;
    }

    [Fact]
    public void RequestUserResponse_Skips_WhenSlotBusy()
    {
        var dialogueType = typeof(Dialogue<UserAnswer>);
        var list = TestHelpers.GetStaticField<AutoResetEvent[]>(dialogueType, "_responseProvidedEventList")!;

        list[0] = null!;
        TestHelpers.SetStaticField(dialogueType, "_nextIndex", 0u);

        _ = QuestionDialogue.Ask("First", timeout: 1, defaultAnswer: UserAnswer.No, async: true);

        list[0] = new AutoResetEvent(false);
        TestHelpers.SetStaticField(dialogueType, "_nextIndex", 0u);

        _ = QuestionDialogue.Ask("Second", timeout: 1, defaultAnswer: UserAnswer.Yes, async: true);

        Dialogue<UserAnswer>.Message.Should().Be("First");

        list[0] = null!;
    }

    [Fact]
    public void UpdateNextIndex_WrapsAndIncrements()
    {
        var dialogueType = typeof(Dialogue<UserAnswer>);
        var list = TestHelpers.GetStaticField<AutoResetEvent[]>(dialogueType, "_responseProvidedEventList")!;

        list[1] = null!;
        TestHelpers.SetStaticField(dialogueType, "_nextIndex", 1u);
        _ = QuestionDialogue.Ask("Wrap", timeout: 1, defaultAnswer: UserAnswer.No, async: true);

        var indexAfterWrap = TestHelpers.GetStaticField<uint>(dialogueType, "_nextIndex");
        indexAfterWrap.Should().Be(0u);

        list[0] = null!;
        TestHelpers.SetStaticField(dialogueType, "_nextIndex", 0u);
        _ = QuestionDialogue.Ask("Inc", timeout: 1, defaultAnswer: UserAnswer.No, async: true);

        var indexAfterInc = TestHelpers.GetStaticField<uint>(dialogueType, "_nextIndex");
        indexAfterInc.Should().Be(1u);
    }

    [Fact]
    public void Confirmation_And_Input_Dialogues_ReturnDefaults()
    {
        var confirm = ConfirmationDialogue.Get("Confirm", timeout: 0);
        confirm.Value.Should().Be(UserConfirmation.OK);

        var input = InputDialogue<int>.Get("Input", allowCancel: true, timeout: 0, defaultInputValue: 123);
        input.Value.Should().Be(123);
        InputDialogue<int>.IsCancelable.Should().BeTrue();

        _ = InputDialogue<int>.Get("Input", allowCancel: false, timeout: 0, defaultInputValue: 456);
        InputDialogue<int>.IsCancelable.Should().BeFalse();
    }
}
