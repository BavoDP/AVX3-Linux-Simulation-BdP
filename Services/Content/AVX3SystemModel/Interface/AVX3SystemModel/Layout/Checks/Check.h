/// A base class for performing iterative checks of certain elements of the System Model.
///

#pragma once

//Includes
#include "stdint.h"
#include "HamRTime/Collections/Vector.h"

namespace HamJet::Models::SystemModels::AVX3
{
    class Check
    {
    public:
        /// Initialise the Check with default values for the case
        /// where SetResult or Next/End are never called.
        ///
        Check() :
            _result( false ),
            _hasChecked( false ),
            _moreToCheck( false )
        {}

        bool Result() const { return _result; }
        bool HasChecked() const { return _hasChecked; }
        bool MoreToCheck() const { return _moreToCheck; }

    protected:
        /// Safely get the item at the given index, returning nullptr on failure.
        /// Automatically checks for the end of the list and calls the correct handler
        /// function to update the index and the MoreToCheck flag.
        ///
        template<typename T>
        T* GetAndCheckForEnd( HamJet::RTE::Collections::Vector<T>& vector, uint32_t& index )
        {
            T* pitem = vector.ItemIfExists( index );
            if ( pitem == nullptr )
            {
                End( index );
            }
            else
            {
                if ( vector.IsLastValidIndex( index ) )
                {
                    End( index );
                }
                else
                {
                    Next( index );
                }
            }

            return pitem;
        }

        /// Set the Result to the given value.
        /// Automatically flags the check as being done.
        ///
        void SetResult( bool result )
        {
            _result = result;
            _hasChecked = true;
        }

        /// Reset the index and correctly set the MoreToCheck flag
        /// in the case that we're at the end of the list.
        ///
        void End( uint32_t& index )
        {
            index = 0;
            _moreToCheck = false;
        }

        /// Reset the index and set the MoreToCheck flag to true,
        /// in the case where another piece of state has changed,
        /// such that the index is searching another collection.
        ///
        void Continue( uint32_t& index )
        {
            index = 0;
            _moreToCheck = true;
        }

        /// Increment the index and correctly set the MoreToCheck flag
        /// in the case that we're not yet at the end of the list.
        ///
        void Next( uint32_t& index )
        {
            index++;
            _moreToCheck = true;
        }

    private:
        bool _result;
        bool _hasChecked;
        bool _moreToCheck;
    };

}
