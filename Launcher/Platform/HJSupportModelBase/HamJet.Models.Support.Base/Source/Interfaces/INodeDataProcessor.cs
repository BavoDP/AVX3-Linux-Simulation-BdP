
namespace HamJet.Models.Support
{
    public interface INodeDataProcessor<NodeData>
    {
        void Process( NodeAddress sourceAddress, NodeData data );
    }
}
