#ifndef CITATION_H
#define CITATION_H

#include <string>
#include <ctime>

class Citation
{
public:
    enum class Status
    {
        UNPAID,
        PAID,
        APPEALED,
        DISMISSED
    };

private:
    int citationId;
    std::string citationNumber;
    int vehicleId;
    std::string violationType;
    std::time_t violationDate;
    std::string location;
    double fineAmount;
    Status status;
    std::string officerBadge;
    std::string notes;
    std::time_t createdAt;

    //late fee configuration (static)
    static constexpr double LATE_FEE_RATE = 0.10; //10% per month
    static constexpr int GRACE_PERIOD_DAYS = 30;

public:
    //constructors
    Citation();
    Citation(int id, const std::string& number, int vehicleId,
             const std::string& violationType, std::time_t violationDate,
             const std::string& location, double fineAmount,
             const std::string& officerBadge, const std::string& notes);

    //getters
    int getCitationId() const
    { return citationId; }
    std::string getCitationNumber() const
    { return citationNumber; }
    int getVehicleId() const
    { return vehicleId; }
    std::string getViolationType() const
    { return violationType; }
    std::time_t getViolationDate() const
    { return violationDate; }
    std::string getLocation() const
    { return location; }
    double getFineAmount() const
    { return fineAmount; }
    Status getStatus() const
    { return status; }
    std::string getOfficerBadge() const
    { return officerBadge; }
    std::string getNotes() const
    { return notes; }
    std::time_t getCreatedAt() const
    { return createdAt; }

    //setters
    void setCitationId(int id)
    { citationId = id; }
    void setCitationNumber(const std::string& number)
    { citationNumber = number; }
    void setVehicleId(int id)
    { vehicleId = id; }
    void setViolationType(const std::string& type)
    { violationType = type; }
    void setViolationDate(std::time_t date)
    { violationDate = date; }
    void setLocation(const std::string& loc)
    { location = loc; }
    void setFineAmount(double amount)
    { fineAmount = amount; }
    void setStatus(Status st)
    { status = st; }
    void setOfficerBadge(const std::string& badge)
    { officerBadge = badge; }
    void setNotes(const std::string& n)
    { notes = n; }
    void setCreatedAt(std::time_t time)
    { createdAt = time; }

    //utility methods
    double calculateTotalDue() const;
    bool isOverdue() const;
    void updateStatus(Status newStatus);
    std::string getStatusString() const;
    static std::string statusToString(Status status);
    static Status stringToStatus(const std::string& statusStr);
};

#endif //CITATION_H
