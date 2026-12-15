using System;

namespace HamJet.Models.Support
{
    public interface INetworkInterface
    {
        NodeAddress CurrentAddress { get; }
    }

}
