#ifndef APPEAL_SERVICE_H
#define APPEAL_SERVICE_H

#include <string>
#include <vector>
#include "../database/DatabaseManager.h"
#include "../models/Appeal.h"
#include "../models/Citation.h"

class AppealService
{
private:
    DatabaseManager* db;

public:
    AppealService(DatabaseManager* database);

    //submit a new appeal
    Appeal submitAppeal(int citationId, const std::string& reason);
    Appeal submitAppeal(const std::string& citationNumber, const std::string& reason);

    //get appeals
    std::vector<Appeal> getPendingAppeals();
    std::vector<Appeal> getAppealsByCitation(int citationId);
    std::vector<Appeal> getAppealsByCitation(const std::string& citationNumber);

    //review appeals
    bool approveAppeal(int appealId, const std::string& reviewer, const std::string& notes);
    bool denyAppeal(int appealId, const std::string& reviewer, const std::string& notes);
    bool reviewAppeal(int appealId, bool approved, const std::string& reviewer, const std::string& notes);
};

#endif //APPEAL_SERVICE_H
