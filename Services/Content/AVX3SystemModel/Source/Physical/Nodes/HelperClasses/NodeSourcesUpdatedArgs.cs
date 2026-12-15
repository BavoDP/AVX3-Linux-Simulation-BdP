using System;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class NodeSourcesUpdatedArgs : EventArgs
    {
        public NodeSourcesUpdatedArgs( int timestamp )
        {
            this.Timestamp = timestamp;
        }

        public int Timestamp { get; private set; }
    }

    public class PropulsionLineIndexedNodeSourcesUpdatedArgs : NodeSourcesUpdatedArgs
    {
        public PropulsionLineIndexedNodeSourcesUpdatedArgs( int timestamp, PropulsionLineLocation location)
            : base( timestamp )
        {
            this.Location = location;
        }

        public PropulsionLineLocation Location { get; private set; }
    }

    public class VesselAxisIndexedNodeSourcesUpdatedArgs : NodeSourcesUpdatedArgs
    {
        public VesselAxisIndexedNodeSourcesUpdatedArgs ( VesselAxis axis, int timestamp )
            : base( timestamp )
        {
            this.Axis = axis;
        }

        public VesselAxis Axis { get; private set; }
    }

    // This isn't a Source that we will be receiving all the time.
    // This 'Source' is only updated when the new Jet Setup algorithm is in progress.
    public class JetAxisUpdatedArgs : EventArgs
    {
        public JetAxisUpdatedArgs( JetAxis axis, JetSetupMeasurement measurement, JetSetupStep step,
                                   CurrentBipolar current, JetSetupResult result )
        {
            this.Axis = axis;
            this.Measurement = measurement;
            this.AxisCurrent = current;
            this.Step = step;
            this.Result = result;
        }

        public JetAxis Axis { get; private set; }
        public JetSetupMeasurement Measurement { get; private set; }
        public JetSetupStep Step { get; private set; }
        public CurrentBipolar AxisCurrent { get; private set; }
        public JetSetupResult Result { get; private set; }
    }

}
