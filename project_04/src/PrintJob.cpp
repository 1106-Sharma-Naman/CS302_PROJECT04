// PrintJob.cpp
// CS 302 – Project 4: OS Priority Scheduler
//
// Implements all PrintJob methods.
// Follow pattern as Process.cpp.

#include "PrintJob.h"


// Default constructor

PrintJob::PrintJob() : name_(""), id_(0), priority_(0)
{
}


// Parameterized constructor

PrintJob::PrintJob(const std::string& name, int id, int priority)
    : name_(name), id_(id), priority_(priority)
{
}


// Accessors

std::string PrintJob::getName() const
{
    return name_;
}

int PrintJob::getId() const
{
    return id_;
}

int PrintJob::getPriority() const
{
    return priority_;
}


// operator<  — compares by priority_.
//   If this->priority_ < rhs.priority_, then rhs is more urgent
//   and should be printed first.

bool PrintJob::operator<(const PrintJob& rhs) const
{
    // return true if this job has lower priority than rhs
    return priority_ < rhs.priority_;
}


// operator==  — compares by priority_.

bool PrintJob::operator==(const PrintJob& rhs) const
{
    // return true if both jobs have the same priority
    return priority_ == rhs.priority_;
}


// operator<<  — prints the job in a readable format.

std::ostream& operator<<(std::ostream& os, const PrintJob& p)
{
    // Example output: [PrintJob] id=1 name=report priority=7
    os << "[PrintJob] id=" << p.id_ << " name=" << p.name_ << " priority=" << p.priority_;
    return os;
}
