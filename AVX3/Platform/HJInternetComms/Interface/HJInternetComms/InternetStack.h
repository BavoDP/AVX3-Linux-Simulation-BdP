/// Internet Stack
///
/// The InternetStack initialises HJInternetComms objects and assembles them into
/// a stack. This has a node and target specific implementation. This follows the
/// model of NetworkStack, which currently builds the J1939 / ISO11783 network
/// stack. Potentially the two classes could be merged, or the implementation of
/// this class could be code-gen'd like NetworkStack.
///
/// The Internet Stack may currently only be used from ONE thread due to limitations of lwIP
/// and the Ethernet driver.
///

#include "HamRTime/ErrorNo.h"
#include "HJInternetComms/IPNetworkInterface.h"

// Defines & Macros

// Types
namespace HamJet::Comms::Internet
{

// PENDING - Implementation of this is should be node specific
// if more than just the ESIU implement ethernet, and should be code-gen'd
enum class IPNetworkInterfaceID
{
    Ethernet = 0
};

class InternetStack
{
public:
    static const uint32_t NetworkInterfaceCount;

    /// Build Internet Stack. Note it will initialise to the Disabled state
    /// You must call Enable after Init before internet comms are possible
    /// Will return ErrorOK if the initialisation succeeded
    ///
    static ErrorNo Init();

    /// Enable the Internet Stack.
    /// Will have no effect if the stack hasn't been Initialised, and return ErrorNotInitialised
    /// Will have no effect and will return ErrorOk if the Stack is already enabled.
    /// Will return an error if the Stack is initialised but an error occurs when enabling
    ///
    static ErrorNo Enable();

    /// Disable the stack
    /// Will have no effect if the stack has not been initialised
    ///
    static void Disable();

    /// Tick the Internet Stack. Ticks the network interfaces and calls any
    /// periodic functions in the TCP/IP stack that need to be called
    ///
    /// PENDING - Need to figure out the frequency for this
    ///           Start off with a 1 ms tick and asses performance
    /// @attribute Handler(MainTick, 1)
    ///
    static void Tick();

    /// Handle new parameters loaded
    /// Note this may be called from ANY thread (and will be, as on
    /// initialisation parameters are loaded on MainTask, but following a
    /// re-binding they are loaded on Command Task).
    /// The real work will be done on MainTask in the Tick method
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded() { _newParametersLoaded = true; }

    /// Is the stack succesfully initialised? Note it may be disabled, and this will still return true.
    ///
    static bool IsInitialised() { return IsEnabled() || IsDisabled();  }

    /// Is the stack enabled?
    ///
    static bool IsEnabled() { return _status == ErrorOK; }

    /// Is the stack disabled? Note this will return false if the stack is not-initialised
    ///
    static bool IsDisabled() { return _status == ErrorNotSupported; }

    static IPNetworkInterface* NetworkInterface( IPNetworkInterfaceID id );

    /// Get a reference to the IPNetworkIntergaceDiagnostics corresponding to the
    /// given IPNetworkInterface. If the Status is ErrorOK and the
    /// IPNetworkInterfaceID is valid, the reference will be valid. If not, it
    /// will return the default reference.
    ///
    static const IPNetworkInterfaceDiagnostics& NetworkInterfaceDiagnostics( IPNetworkInterfaceID id );

    /// ID of the thread that the stack may be accessed from
    ///
    static uint32_t ThreadID() { return _threadID; }

private:

    /// Node specific initialisation
    /// Should return ErrorOK on success, otherwise a specific error, but should NOT change _status
    ///
    static ErrorNo DoInit();

    static void DoHandleNewParametersLoaded();

    /// Status of the Internet Stack. Note this ONLY tracks initialisation/enabled/disabled state,
    /// including initialistion errors, but not any errors that may occur
    /// during operation - those are reported by the individual interfaces.
    /// Will be set to:
    ///   - ErrorNotInitialised if the stack has not been initialised
    ///   - ErrorNotSupported if the stack has been disabled, or initialised but not enabled
    ///   - ErrorOK if the stack is enabled and everything is awesome
    ///   - Some other error code if an error occured while initialising
    ///
    static inline ErrorNo _status = ErrorNotInitialised;

    static IPNetworkInterface* _pnetworkInterfaces[];

    static inline uint32_t _threadID = 0;

    static inline bool _newParametersLoaded = false;
};

}
