using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public interface ISystemOptions
    {
        decimal TargetPackageVersion { get; set; }

        SystemPackageInfo TargetPackageInfo { get; }

        IEnumerable<BaseParameter> ParametersList { get; }

        IEnumerable<IParameter> PropertyList { get; }

        IEnumerable<SetterProperty> SetterList { get; }

        IParameter GetParameter( string parameterPG, string parameterField, string layoutLocation, ParameterInstance instance = ParameterInstance.None );

        IParameter GetProperty( string parameterField, string layoutLocation = null );

        IParameter FindParameterWithLocationTolerance( PGNumber pgn, uint fieldNumber, string layoutLocation, ParameterInstance instance = ParameterInstance.None );

        IParameter FindParameterWithLocationTolerance( string pg, string field, string layoutLocation, ParameterInstance instance = ParameterInstance.None );

        IParameter FindParameter( PGNumber pgn, uint fieldNumber, string layoutLocation, ParameterInstance instance = ParameterInstance.None );

        IParameter FindParameter( PGNumber pgn, string fieldName, string layoutLocation, ParameterInstance instance = ParameterInstance.None );

        BaseParameter FindParameter( PGNumber pgn, uint fieldNumber, ParameterInstance instance, DesignReference designReference, uint nodeNumber );

        IEnumerable<BaseParameter> FindParameters( PGNumber pgn, uint fieldNum, ParameterInstance instance );

        IEnumerable<BaseParameter> FindParameters( PGNumber pgn, uint fieldNum );

        SetterProperty FindSetter( string fieldName, ParameterInstance instance, SetterCategory setterCategory );

        bool SensorIsFitted( PropulsionLineLocation location, string sensorName );

        bool SensorIsFitted( InputTarget bowThrusterLocation, uint index, string sensorName );
    }
}
