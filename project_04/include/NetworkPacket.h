// NetworkPacket.h
// CS 302 – Project 4: OS Priority Scheduler
//
// Represents a network packet in a router queue.
// Priority represents Quality of Service (QoS) class:
//   higher value = higher priority traffic.
//
// Follows the same pattern as Process.h.

#ifndef NETWORK_PACKET_H
#define NETWORK_PACKET_H

#include "Comparable.h"
#include <string>
#include <iostream>

class NetworkPacket : public Comparable<NetworkPacket>
{
private:
    std::string name_;
    int id_;
    int priority_;

public:
    // Default constructor (needed for arrays in heapSort demo)
    NetworkPacket();

    // Parameterized constructor
    NetworkPacket(const std::string& name, int id, int priority);

    // Accessors
    std::string getName() const;
    int getId() const;
    int getPriority() const;

    // Comparable interface
    bool operator<(const NetworkPacket& rhs) const override;
    bool operator==(const NetworkPacket& rhs) const override;

    // Stream output
    friend std::ostream& operator<<(std::ostream& os, const NetworkPacket& p);

}; // end NetworkPacket

#endif
