using System;
using System.ComponentModel;

namespace HamJet.Models.Support
{
    public interface INode : INotifyPropertyChanged
    {
        string Label { get; }

        bool IsVisible { get; }

        INetworkInterface VisibleNetworkInterface { get; }
    }

}
