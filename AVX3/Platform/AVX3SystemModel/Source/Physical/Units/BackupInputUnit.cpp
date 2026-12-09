/// A BackupInputUnit in the System Model
///
/// @file BackupInputUnit.cpp
/// @date 18/11/2016
///

// Includes
#include "AVX3SystemModel/Physical/Units/BackupInputUnit.h"

using namespace HamJet::Types::HJTypes;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* BackupInputUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_consoleNode;
        }
        return nullptr;
    }

    const Node* BackupInputUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_consoleNode;
        }
        return nullptr;
    }

    ControlStation* BackupInputUnit::ControlStation() const
    {
        if ( _pbackupControlSet != nullptr )
        {
            return _pbackupControlSet->ParentControlStation();
        }
        return nullptr;
    }

    PropulsionLineLocation BackupInputUnit::Location() const
    {
        if ( _pbackupControlSet != nullptr )
        {
            return _pbackupControlSet->TargetPropulsionLine();
        }
        return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet
