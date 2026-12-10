
namespace HamJet.Services.IPC
{
    public interface ISocket<T>
    {
        bool Send( T message );
    }
}
