using System;
using System.Collections.ObjectModel;
using System.IO;
using System.Linq;
using System.Reflection;

using HamJet.Models.Support.Vessels;

namespace HamJet.Models.Support.UnitTest;

internal static class ModelCoverageTestHelpers
{
    public static SystemLogFileSummary CreateLog( string sduLogFileName, long recordedSize, long capturedSize )
    {
        return new SystemLogFileSummary( "repo", "SDU", sduLogFileName, recordedSize, $"{sduLogFileName.Replace( '.', '-' )}-20260615_020304.bin", capturedSize, new DateTime( 2026, 6, 15, 1, 2, 3 ) );
    }

    public static string CreateParameterDefaultsFile()
    {
        string filename = Path.Combine( Path.GetTempPath(), $"{Guid.NewGuid()}.xml" );
        File.WriteAllText( filename, "<AVXParameterDefinitions />" );
        return filename;
    }

    public static void InvokePrivate( object instance, string methodName )
    {
        instance.GetType()
                .GetMethod( methodName, BindingFlags.Instance | BindingFlags.NonPublic )
                .Invoke( instance, null );
    }

    public static void InvokeResetMeasurements( Session session )
    {
        session.GetType()
               .GetMethod( "ResetMeasurements", BindingFlags.Instance | BindingFlags.NonPublic )
               .Invoke( session, null );
    }

    public static object CreateInstance( Type type )
    {
        ConstructorInfo defaultConstructor = type.GetConstructor( Type.EmptyTypes );

        if ( defaultConstructor != null )
        {
            return defaultConstructor.Invoke( null );
        }

        ConstructorInfo constructor = type.GetConstructors().OrderBy( c => c.GetParameters().Length ).FirstOrDefault();

        if ( constructor == null )
        {
            return null;
        }

        object[] parameters = constructor.GetParameters().Select( p => CreateValue( p.ParameterType ) ).ToArray();

        return constructor.Invoke( parameters );
    }

    public static void ExerciseProperties( object instance )
    {
        foreach ( PropertyInfo property in instance.GetType().GetProperties( BindingFlags.Instance | BindingFlags.Public ) )
        {
            if ( property.GetIndexParameters().Length != 0 )
            {
                continue;
            }

            if ( property.CanWrite )
            {
                property.SetValue( instance, CreatePropertyValue( property ) );
            }

            if ( property.CanRead )
            {
                _ = property.GetValue( instance );
            }
        }
    }

    public static void ExerciseKnownMethods( object instance )
    {
        MethodInfo setOwnership = instance.GetType().GetMethod( "SetOwnership", new[] { typeof( bool? ) } );
        setOwnership?.Invoke( instance, new object[] { true } );
        setOwnership?.Invoke( instance, new object[] { null } );

        MethodInfo reset = instance.GetType().GetMethod( "Reset", Type.EmptyTypes );
        reset?.Invoke( instance, null );

        if ( instance is VisitLogEntry visitLogEntry )
        {
            visitLogEntry.AddDetail( "Name", "Value" );
        }

        if ( instance is SystemPackageInfo packageInfo )
        {
            packageInfo.PackageVersions = "1.0,2.0";
            packageInfo.Match( 1.0m );
            packageInfo.Match( 3.0m );
        }
    }

    public static void ExerciseCopyConstructor( Type type, object source )
    {
        ConstructorInfo copyConstructor = type.GetConstructors()
                                              .FirstOrDefault( c =>
                                              {
                                                  ParameterInfo[] parameters = c.GetParameters();
                                                  return parameters.Length == 2 &&
                                                         parameters[0].ParameterType == type &&
                                                         parameters[1].ParameterType == typeof( bool? );
                                              } );

        copyConstructor?.Invoke( new object[] { source, false } );
    }

    private static object CreateValue( Type type )
    {
        Type nullableType = Nullable.GetUnderlyingType( type );

        if ( nullableType != null )
        {
            return CreateValue( nullableType );
        }

        if ( type.IsAbstract || type.IsInterface )
        {
            return null;
        }

        if ( type == typeof( string ) )
        {
            return "Value";
        }

        if ( type == typeof( bool ) )
        {
            return true;
        }

        if ( type == typeof( int ) )
        {
            return 1;
        }

        if ( type == typeof( uint ) )
        {
            return 1U;
        }

        if ( type == typeof( long ) )
        {
            return 1L;
        }

        if ( type == typeof( ulong ) )
        {
            return 1UL;
        }

        if ( type == typeof( double ) )
        {
            return 1.25;
        }

        if ( type == typeof( decimal ) )
        {
            return 1.25m;
        }

        if ( type == typeof( DateTime ) )
        {
            return new DateTime( 2026, 6, 15, 1, 2, 3 );
        }

        if ( type.IsEnum )
        {
            Array values = Enum.GetValues( type );
            return values.GetValue( values.Length > 1 ? 1 : 0 );
        }

        if ( type.IsGenericType && type.GetGenericTypeDefinition() == typeof( Collection<> ) )
        {
            return Activator.CreateInstance( type );
        }

        ConstructorInfo defaultConstructor = type.GetConstructor( Type.EmptyTypes );

        if ( defaultConstructor != null )
        {
            return defaultConstructor.Invoke( null );
        }

        return null;
    }

    private static object CreatePropertyValue( PropertyInfo property )
    {
        if ( property.DeclaringType == typeof( SystemPackageInfo ) &&
             property.Name == "PackageVersions" )
        {
            return "1.0,2.0";
        }

        return CreateValue( property.PropertyType );
    }
}
