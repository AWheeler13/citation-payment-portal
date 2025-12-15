#ifndef APPEAL_H
#define APPEAL_H

#include <string>
#include <ctime>

class Appeal
{
public:
    enum class Status
    {
        PENDING,
        APPROVED,
        DENIED
    };

private:
    int appealId;
    int citationId;
    std::time_t appealDate;
    std::string reason;
    Status status;
    std::string reviewedBy;
    std::time_t reviewDate;
    std::string reviewNotes;

public:
    //constructors
    Appeal();
    Appeal(int id, int citationId, const std::string& reason);

    //getters
    int getAppealId() const
    { return appealId; }
    int getCitationId() const
    { return citationId; }
    std::time_t getAppealDate() const
    { return appealDate; }
    std::string getReason() const
    { return reason; }
    Status getStatus() const
    { return status; }
    std::string getReviewedBy() const
    { return reviewedBy; }
    std::time_t getReviewDate() const
    { return reviewDate; }
    std::string getReviewNotes() const
    { return reviewNotes; }

    //setters
    void setAppealId(int id)
    { appealId = id; }
    void setCitationId(int id)
    { citationId = id; }
    void setAppealDate(std::time_t date)
    { appealDate = date; }
    void setReason(const std::string& r)
    { reason = r; }
    void setStatus(Status st)
    { status = st; }
    void setReviewedBy(const std::string& reviewer)
    { reviewedBy = reviewer; }
    void setReviewDate(std::time_t date)
    { reviewDate = date; }
    void setReviewNotes(const std::string& notes)
    { reviewNotes = notes; }

    //utility methods
    void approve(const std::string& reviewer, const std::string& notes);
    void deny(const std::string& reviewer, const std::string& notes);
    std::string getStatusString() const;
    static std::string statusToString(Status status);
    static Status stringToStatus(const std::string& statusStr);
};

#endif //APPEAL_H
