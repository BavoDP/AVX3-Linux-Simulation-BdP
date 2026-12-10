/// A common base class for all Membership implementations.
/// Intended to be used as the implementation interface for the static MembershipManager class,
/// with Group specific implementations providing most of the actual functionality.
/// Interactions between implementations and this base are controlled via the protected
/// section of the interface.
/// Interactions with the rest of the application are handled through the private Triggers,
/// and through the static MembershipManager class forwarding calls to the public interface.
///

#pragma once

// Includes
#include "HamRTime/Patterns/Functor.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "ISO11783Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"

// Types
namespace AVX3
{

class IMembership
{
public:

    virtual ~IMembership() = default;

    /// Set the System Key
    ///
    virtual void SetSystemKey( HamJet::Types::HJTypes::Key32 systemKey ) = 0;

    /// Get the System Key.
    ///
    virtual HamJet::Types::HJTypes::Key32 SystemKey() const = 0;

    /// Get whether the Member is Overridden.
    ///
    virtual bool IsOverridden() const = 0;

    /// Get whether the Member is Stopped.
    ///
    virtual bool IsStopped() const = 0;

    /// Get whether the Member is Override-able.
    /// Depends on the implemented IsOverrideable functor.
    ///
    virtual bool IsOverrideable() const = 0;

    /// Gets/Sets whether the Membership Manager is following the nodes leader for the Stopped and Overridden states
    /// By default each node will follow its leader (isFollowingLeader=true), but this behaviour can be changed, for
    /// example, when the PCU is in Local, and it follows the LCU ... and the LCU follows nothing
    ///
    virtual bool IsFollowingLeader() const = 0;
    virtual void SetIsFollowingLeader( bool isFollowingLeader ) = 0;

    /// Get whether Membership is Established.
    /// This is the case as soon as we have a Trusted Leader.
    /// Even if we lose our Leader, this doesn't reset.
    /// Only when we have lost Trust in our Leader does this reset.
    ///
    virtual bool IsMembershipEstablished() const = 0;

    /// Get whether the given Unit contains our current (Latched) Leader Node.
    ///
    /// DO NOT USE THIS FOR NEW CODE! In future *ALWAYS* use the Node GUID based versions.
    /// That is the correct thing to do and we are in the process of switching over to that.
    ///
    virtual bool IsLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit ) const = 0;

    /// Get whether the given Node is our currently Latched Leader.
    ///
    virtual bool IsLeader( HamJet::Types::HJTypes::GUID32 nodeGUID ) const = 0;

    /// Get whether the given Unit contains our last Latched Leader Node.
    /// If the Leader is present, this will be the same as IsLeader.
    /// This should be used in functions that handle Source expiry as well as updates,
    /// so that expiry is still handled if it happens after the Leader goes missing.
    ///
    /// DO NOT USE THIS FOR NEW CODE! In future *ALWAYS* use the Node GUID based versions.
    /// That is the correct thing to do and we are in the process of switching over to that.
    ///
    virtual bool IsLastSeenLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit ) const = 0;

    /// Get whether the given Node was our last Latched Leader.
    /// If the Leader is present, this will be the same as IsLeader.
    /// This should be used in functions that handle Source expiry as well as updates,
    /// so that expiry is still handled if it happens after the Leader goes missing.
    ///
    virtual bool IsLastLatchedLeader( HamJet::Types::HJTypes::GUID32 nodeGUID ) const = 0;

    // Virtual Handlers (which will be called by static Handlers in MembershipManager):

    /// Check any expiry timers relevant to the class.
    /// Intended to be called every 50ms
    ///
    virtual void CheckTimers() = 0;

    /// Handle a Heartbeat Message.
    ///
    virtual void HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork ) = 0;

    /// Handle a Leadership Status Message.
    ///
    virtual void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork ) = 0;

    /// Handle a System Credentials Message.
    ///
    virtual void HandleSystemCredentialsMessage( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork ) = 0;

    /// Handle a Local PCU Identity Message.
    ///
    virtual void HandleLocalUnitIdentityMessage( const HamJet::Protocols::AVX3Protocol::LocalUnitIdentity& message,
                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork ) = 0;

    virtual void SetIsOverridden( bool isOverridden ) = 0;
    virtual void SetIsStopped( bool isStopped ) = 0;
};


class Membership : public IMembership
{
public:
    /// Provided from the Node App class, determines whether the Node is Override-able.
    /// Override-able Members will go to Overridden when their Leaders do.
    /// Const as the user shouldn't be able to rebind it.
    using IsOverrideableFunctor = const HamJet::RTE::Patterns::IFunctor0<bool>;

    /// Not default constructible
    ///
    Membership() = delete;

    ~Membership() override = default;

    /// Construct with a pointer to a functor that determines whether the Node is Override-able.
    /// May be nullptr, in which case the Member is always Override-able.
    ///
    explicit Membership( IsOverrideableFunctor* pisOverrideable );

    /// Set the System Key
    ///
    void SetSystemKey( HamJet::Types::HJTypes::Key32 systemKey ) override;

    /// Get the System Key.
    ///
    HamJet::Types::HJTypes::Key32 SystemKey() const override;

    /// Get whether the Member is Overridden.
    ///
    bool IsOverridden() const override;

    /// Get whether the Member is Stopped.
    ///
    bool IsStopped() const override;

    /// Get whether the Member is Override-able.
    /// Depends on the implemented IsOverrideable functor.
    ///
    bool IsOverrideable() const override;

    /// Gets/Sets whether the Membership Manager is following the nodes leader for the Stopped and Overridden states
    /// By default each node will follow its leader (isFollowingLeader=true), but this behaviour can be changed, for
    /// example, when the PCU is in Local, and it follows the LCU ... and the LCU follows nothing
    ///
    bool IsFollowingLeader() const override;
    void SetIsFollowingLeader( bool isFollowingLeader ) override;


    /// Get whether the given Unit contains our Last Seen Leader.
    /// If the Leader is present, this will be the same as IsLeader.


    /// Handle a Local PCU Identity Message.
    /// Unlike all the other handlers, this has a no-op implemntation here as it is only used by members
    /// of the Propulsion Line Group, so no need for all implementations to implement it.
    ///
    void HandleLocalUnitIdentityMessage( const HamJet::Protocols::AVX3Protocol::LocalUnitIdentity& message,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

    void SetIsOverridden( bool isOverridden ) override;
    void SetIsStopped( bool isStopped ) override;

protected:

    bool IsTrustEstablished( HamJet::Types::HJTypes::Key32 leaderSystemKey ) const;

    static constexpr bool _Trace = true;


    // Protected Triggers:

    /// Indicates, to any handlers, that a leader has been found.
    /// Also called when we already had a Leader but we've changed to a new one.
    ///
    /// @attribute Trigger(LeaderFound, Function)
    ///
    void LeaderFound();

    /// Indicates, to any handlers, that there are now no active leaders
    ///
    /// @attribute Trigger(LeaderMissing, Function)
    ///
    void LeaderMissing();

    /// Indicates, to any handlers, that we have established trust with the System,
    /// which is when we first trust our Leader.
    /// Even if we lose our Leader, we still have System Trust.
    /// The only thing that resets this is if our Leader sends an untrusted System Key.
    ///
    /// @attribute Trigger(MembershipEstablished, Function)
    ///
    void MembershipEstablished();

private:
    // Private Triggers:

    /// Indicates, to any handlers, that we are now in override.
    ///
    /// @attribute Trigger(OverrideActive, Function)
    ///
    static void OverrideActive();

    /// Indicates, to any handlers, that override has been canceled.
    ///
    /// @attribute Trigger(OverrideCancelled, Function)
    ///
    static void OverrideCancelled();

    /// Indicates, to any handlers, that we are now stopped.
    ///
    /// @attribute Trigger(StoppedActive, Function)
    ///
    static void StoppedActive();

    /// Indicates, to any handlers, that stopped has been canceled.
    ///
    /// @attribute Trigger(StoppedCancelled, Function)
    ///
    static void StoppedCancelled();

    /// Indicate to any handlers that the System Key has been updated, and pass the new System Key.
    ///
    /// @attribute Trigger(SystemKeyUpdated, Function)
    ///
    static void SystemKeyUpdated( HamJet::Types::HJTypes::Key32 newKey );

    IsOverrideableFunctor* _pisOverrideable;
    bool _isOverridden;
    bool _isStopped;
    bool _isFollowingLeader;
    HamJet::Types::HJTypes::Key32 _systemKey;
};
}
