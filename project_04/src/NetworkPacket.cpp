// NetworkPacket.cpp
// CS 302 – Project 4: OS Priority Scheduler

// Implements all NetworkPacket methods.
// It will follow same pattern as Process.cpp.

#include "NetworkPacket.h"


// Default constructor

NetworkPacket::NetworkPacket() : name_(""), id_(0), priority_(0)
{
}


// Parameterized constructor

NetworkPacket::NetworkPacket(const std::string& name, int id, int priority)
    : name_(name), id_(id), priority_(priority)
{
}


// Accessors

std::string NetworkPacket::getName() const
{
    return name_;
}

int NetworkPacket::getId() const
{
    return id_;
}

int NetworkPacket::getPriority() const
{
    return priority_;
}

// ---------------------------------------------------------
// operator<  — compares by priority_.
//   If this->priority_ < rhs.priority_, then rhs has a higher
//   QoS class and should be processed first.
// ---------------------------------------------------------
bool NetworkPacket::operator<(const NetworkPacket& rhs) const
{
    // return true if this packet has lower priority than rhs
    return priority_ < rhs.priority_;
}


// operator==  — compares by priority_.

bool NetworkPacket::operator==(const NetworkPacket& rhs) const
{
    // return true if both packets have the same priority
    return priority_ == rhs.priority_;
}


// operator<<  — prints the packet in a readable format.

std::ostream& operator<<(std::ostream& os, const NetworkPacket& p)
{
    // Example output: [NetworkPacket] id=1 name=http_request priority=8
    os << "[NetworkPacket] id=" << p.id_ << " name=" << p.name_ << " priority=" << p.priority_;
    return os;
}
