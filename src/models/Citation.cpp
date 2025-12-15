#include "Citation.h"
#include <cmath>

Citation::Citation()
    : citationId(0), vehicleId(0), violationDate(0), fineAmount(0.0),
      status(Status::UNPAID), createdAt(0) {}

Citation::Citation(int id, const std::string& number, int vehicleId,
                   const std::string& violationType, std::time_t violationDate,
                   const std::string& location, double fineAmount,
                   const std::string& officerBadge, const std::string& notes)
    : citationId(id), citationNumber(number), vehicleId(vehicleId),
      violationType(violationType), violationDate(violationDate),
      location(location), fineAmount(fineAmount), status(Status::UNPAID),
      officerBadge(officerBadge), notes(notes)
{
    createdAt = std::time(nullptr);
}

double Citation::calculateTotalDue() const
{
    if (status == Status::PAID || status == Status::DISMISSED)
    {
        return 0.0;
    }

    double total = fineAmount;

    //calculate late fees if overdue
    if (isOverdue())
    {
        std::time_t now = std::time(nullptr);
        double daysPassed = std::difftime(now, violationDate) / (60 * 60 * 24);

        if (daysPassed > GRACE_PERIOD_DAYS)
        {
            int monthsLate = static_cast<int>((daysPassed - GRACE_PERIOD_DAYS) / 30);
            double lateFee = fineAmount * LATE_FEE_RATE * (monthsLate + 1);
            total += lateFee;
        }
    }

    return total;
}

bool Citation::isOverdue() const
{
    if (status == Status::PAID || status == Status::DISMISSED)
    {
        return false;
    }

    std::time_t now = std::time(nullptr);
    double daysPassed = std::difftime(now, violationDate) / (60 * 60 * 24);

    return daysPassed > GRACE_PERIOD_DAYS;
}

void Citation::updateStatus(Status newStatus)
{
    //validation: can't change status of already paid/dismissed citations
    //unless dismissing a paid citation (refund case)
    if (status == Status::PAID && newStatus != Status::DISMISSED)
    {
        return;
    }
    if (status == Status::DISMISSED)
    {
        return;
    }

    status = newStatus;
}

std::string Citation::getStatusString() const
{
    return statusToString(status);
}

std::string Citation::statusToString(Status status)
{
    switch (status)
    {
        case Status::UNPAID: return "UNPAID";
        case Status::PAID: return "PAID";
        case Status::APPEALED: return "APPEALED";
        case Status::DISMISSED: return "DISMISSED";
        default: return "UNKNOWN";
    }
}

Citation::Status Citation::stringToStatus(const std::string& statusStr)
{
    if (statusStr == "UNPAID") return Status::UNPAID;
    if (statusStr == "PAID") return Status::PAID;
    if (statusStr == "APPEALED") return Status::APPEALED;
    if (statusStr == "DISMISSED") return Status::DISMISSED;
    return Status::UNPAID; //default
}
