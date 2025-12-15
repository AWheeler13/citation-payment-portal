#include "Appeal.h"

Appeal::Appeal()
    : appealId(0), citationId(0), appealDate(0), status(Status::PENDING),
      reviewDate(0) {}

Appeal::Appeal(int id, int citationId, const std::string& reason)
    : appealId(id), citationId(citationId), reason(reason),
      status(Status::PENDING), reviewDate(0)
{
    appealDate = std::time(nullptr);
}

void Appeal::approve(const std::string& reviewer, const std::string& notes)
{
    status = Status::APPROVED;
    reviewedBy = reviewer;
    reviewNotes = notes;
    reviewDate = std::time(nullptr);
}

void Appeal::deny(const std::string& reviewer, const std::string& notes)
{
    status = Status::DENIED;
    reviewedBy = reviewer;
    reviewNotes = notes;
    reviewDate = std::time(nullptr);
}

std::string Appeal::getStatusString() const
{
    return statusToString(status);
}

std::string Appeal::statusToString(Status status)
{
    switch (status)
    {
        case Status::PENDING: return "PENDING";
        case Status::APPROVED: return "APPROVED";
        case Status::DENIED: return "DENIED";
        default: return "UNKNOWN";
    }
}

Appeal::Status Appeal::stringToStatus(const std::string& statusStr)
{
    if (statusStr == "PENDING") return Status::PENDING;
    if (statusStr == "APPROVED") return Status::APPROVED;
    if (statusStr == "DENIED") return Status::DENIED;
    return Status::PENDING; //default
}
