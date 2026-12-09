/// Definition of the Visitor Pattern
///
/// The Gang of Four defines the Visitor as:
///   " Represent an operation to be performed on elements of an object structure.
///     Visitor lets you define a new operation without changing the classes of the 
///     elements on which it operates."
///
/// The visitor pattern is a method of traversing an object structure without knowing
/// anything of its layout. It is particularly useful when the object structure is
/// heterogeneous in its layout: in that it may have a number of individual objects, 
/// arrays of objects, inherited objects and varying object depth.
/// 
/// The pattern is comprised of a Visitor, Visitee and Host.
/// The Host owns the object structure, with objects of Visitee's. A Visitor is created
/// and Hosted by the Host where it is arranged to visit the Visitee's.
///
/// Example:
/// Consider a Broker as a host of talking with Banks for, amongst other things, Home Buyers
/// to get a loan from.
///
/// class Broker : public IHost<Bank*>
/// {
/// public:
///     bool Host(HamJet::RTE::Patterns::IVisitor<Bank*>& visitor) override
///     {
///         visitor.Visit(pANZ);
///         visitor.Visit(pBNZ);
///         visitor.Visit(pWestpac);
///         pAssociate->Host(visitor);
///     }
///
/// private:
///     Bank* pANZ;
///     Bank* pBNZ;
///     Bank* pWestpac;
///     Broker* pAssociate;
/// }
///
/// class HomeBuyer : public IVisitor<Bank*>
/// {
/// public:
///     HomeBuyer(uint32_t income, uint32_t housePrice) : _income(income), _housePrice(housePrice), _plendingBank(nullptr);
///
///     bool Visit(Bank* visitee) override
///     {
///         if (visitee->WillLoan(_housePrice, _income))
///         {
///             _plendingBank = visitee;
///         }
///         // Keep looking if Bank wont loan
///         return _plendingBank == nullptr;
///     }
///
///     bool HaveLoan() { return _plendingBank != nullptr; }
///
/// private:
///     uint32_t _income;
///     uint32_t _housePrice;
///     Bank* _plendingBank;
/// }
///
/// To use one just creates a Broker and HomeBuyer, gets the Broker to Host HomeBuyer and check if the HomeBuyer
/// secured a loan or not:
///
/// HomeBuyer JohnDoe(50000, 10000000);
/// Broker JaneDoe;
///
/// JaneDoe.Host(JohnDoe);
///
/// if (JohnDoe.HaveLoan())
/// {
///     printf("John Doe can buy the house (that he probably cant afford!)");
/// }
///
/// It should be clear how this extendable for creating other types of Visitors to banks, 
/// all using the Brokers but without knowing anything about how the Broker has 
/// relationships with the Banks.
///
/// As a tongue twister:
/// A Visitor is something that wants to Visit Visitees. A Host is something that 
/// owns Visitees, as well as other Hosts, and Hosts the Visitors of Visitees. A Host is 
/// responsible for allowing the Visitor to Visit the Visitees.
///
#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Patterns
{
    template <class Visitee>
    class IVisitor
    {
    public:
        /// Visit the Visitee.
        /// Visitor performs what it needs to on the Visitee.
        ///
        /// @return    true if the visitor wants to visit more visitee's, false otherwise
        ///
        virtual bool Visit( Visitee visitee ) = 0;
    };

    template <class Visitee>
    class IHost
    {
    public:
        /// Host the Visitor.
        /// Calls the Visitors Visit function with each of the Hosts Visitee's.
        ///
        /// @return     true if the visitor wants to visit more visitee's, false otherwise
        ///
        virtual bool Host(IVisitor<Visitee>& visitor) = 0;
    };

}
}
}
