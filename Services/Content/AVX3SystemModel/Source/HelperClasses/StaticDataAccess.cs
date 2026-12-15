using System.Diagnostics;

namespace HamJet.Models.SystemModels.AVX3
{


    // This is a poor-mans dependancy injection interface to allow AVX3 SystemModel to access the static data repository.
    public interface IStaticDataAccess
    {

        bool HasExplicitExternalOperatingPositions( decimal targetPackageVersion );
    }

    public static class StaticDataAccess
    {
        private static IStaticDataAccess _interface;

        public static IStaticDataAccess Interface
        {
            get
            {
                Debug.Assert( _interface != null, "StaticDataAccess.Interface not yet initialised - ensure initialisation before first use" );
                return _interface;
            }
            set => _interface = value;
        }
    }
}
