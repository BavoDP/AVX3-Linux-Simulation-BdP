using System;

namespace HamJet.Models.Support
{
    public interface IUpdatable
    {
        void OnSDUProgressUpdate( object sender, ProgressUpdateArgs eventArgs );
    }
}
