/// A version of the Visitor pattern for use with Modbus system models
/// For more details on the Visitor pattern see HamRTime\Patterns\Visitor.h

using HamJet.Data.Utilities;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Models.Support
{

    public interface IModbusVisitor
    {
        // Visit a specific system function in the model
        //
        // @returns  true is the visitor wants to continue visiting the model, else false
        bool VisitSystemFunction( ModbusSystemFunction systemFunction );
    }

    public class ModbusHost
    {
        // Host an IModbusVisitor in the model.
        //
        // The host will arrange for the visitor to visit all registers and system functions,
        // until one of the Visit methods returns true, at which point hosting will cease.
        // The host makes no guarantee about the order in which system functions will be visited,
        // but does guarantee that a visit to a system function will be immediately followed
        // by visits to all the registers that it owns.
        //
        public static void HostIn( object model, IModbusVisitor visitor )
        {
            HostIn( model, new List<IModbusVisitor>() { visitor } );
        }

        // Host multiple IModbusVisitors in the model.
        // The host will traverse all registers and system functions in the model, and for each
        // will let each visitor visit it in turn.
        // Continues until all none of the visitors return true on a given visit.
        //
        public static void HostIn( object model, IEnumerable<IModbusVisitor> visitors )
        {
            Traverse( model, visitors );
        }

        // Returns false to indicate that all visitors want to stop visiting
        static bool Traverse( object item, IEnumerable<IModbusVisitor> visitors )
        {
            if ( typeof( ModbusSystemFunction ).IsAssignableFrom( item.GetType() ) )
            {
                // This _is_ a MosbusSystemFunction - Visit it
                bool keepHosting = false;
                foreach ( var visitor in visitors )
                {
                    // VisitSystemFunction returns true if it wants to keep hosting
                    keepHosting = visitor.VisitSystemFunction( (ModbusSystemFunction)item ) || keepHosting;
                }
                if ( !keepHosting )
                {
                    return false;
                }
            }

            // Iterate over the items properties
            foreach ( var property in item.GetType().GetProperties() )
            {
                if ( property.PropertyType.IsGenericType && ReflectionHelpers.IsEnumerableOf( property.PropertyType, typeof( ModbusSystemFunction ) ) )
                {
                    // It's a collection of System Functions
                    var childCollection = (IEnumerable<ModbusSystemFunction>)property.GetValue( item );
                    foreach ( var childItem in childCollection )
                    {
                        if ( !Traverse( childItem, visitors ) )
                        {
                            return false;
                        }
                    }
                }
                else if ( typeof( ModbusSystemFunction ).IsAssignableFrom( property.PropertyType ) && property.GetValue( item ) != null )
                {
                    // It's a single ModbusSystemFunction
                    var childSystemFunction = (ModbusSystemFunction)property.GetValue( item );
                    if ( !Traverse( childSystemFunction, visitors ) )
                    {
                        return false;
                    }
                }
            }
            return true;
        }
    }


}
