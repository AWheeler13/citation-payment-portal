#include "AppealService.h"

AppealService::AppealService(DatabaseManager* database) : db(database) {}

Appeal AppealService::submitAppeal(int citationId, const std::string& reason)
{
    Citation citation = db->getCitationById(citationId);

    if (citation.getCitationId() == 0)
    {
        //citation not found
        return Appeal();
    }

    //check if citation can be appealed
    if (citation.getStatus() == Citation::Status::DISMISSED)
    {
        //cannot appeal dismissed citations
        return Appeal();
    }

    //create appeal
    Appeal appeal;
    appeal.setCitationId(citationId);
    appeal.setReason(reason);
    appeal.setStatus(Appeal::Status::PENDING);
    appeal.setAppealDate(std::time(nullptr));

    int appealId = db->insertAppeal(appeal);
    appeal.setAppealId(appealId);

    //update citation status to APPEALED
    citation.updateStatus(Citation::Status::APPEALED);
    db->updateCitation(citation);

    return appeal;
}

Appeal AppealService::submitAppeal(const std::string& citationNumber, const std::string& reason)
{
    Citation citation = db->getCitationByNumber(citationNumber);

    if (citation.getCitationId() == 0)
    {
        return Appeal();
    }

    return submitAppeal(citation.getCitationId(), reason);
}

std::vector<Appeal> AppealService::getPendingAppeals()
{
    return db->getAppealsByStatus(Appeal::Status::PENDING);
}

std::vector<Appeal> AppealService::getAppealsByCitation(int citationId)
{
    return db->getAppealsByCitationId(citationId);
}

std::vector<Appeal> AppealService::getAppealsByCitation(const std::string& citationNumber)
{
    Citation citation = db->getCitationByNumber(citationNumber);

    if (citation.getCitationId() == 0)
    {
        return std::vector<Appeal>();
    }

    return db->getAppealsByCitationId(citation.getCitationId());
}

bool AppealService::approveAppeal(int appealId, const std::string& reviewer, const std::string& notes)
{
    Appeal appeal = db->getAppealById(appealId);

    if (appeal.getAppealId() == 0 || appeal.getStatus() != Appeal::Status::PENDING)
    {
        return false;
    }

    //approve the appeal
    appeal.approve(reviewer, notes);
    db->updateAppeal(appeal);

    //update citation status to DISMISSED
    Citation citation = db->getCitationById(appeal.getCitationId());
    citation.updateStatus(Citation::Status::DISMISSED);
    db->updateCitation(citation);

    return true;
}

bool AppealService::denyAppeal(int appealId, const std::string& reviewer, const std::string& notes)
{
    Appeal appeal = db->getAppealById(appealId);

    if (appeal.getAppealId() == 0 || appeal.getStatus() != Appeal::Status::PENDING)
    {
        return false;
    }

    //deny the appeal
    appeal.deny(reviewer, notes);
    db->updateAppeal(appeal);

    //update citation status back to UNPAID
    Citation citation = db->getCitationById(appeal.getCitationId());
    citation.updateStatus(Citation::Status::UNPAID);
    db->updateCitation(citation);

    return true;
}

bool AppealService::reviewAppeal(int appealId, bool approved, const std::string& reviewer, const std::string& notes)
{
    if (approved)
    {
        return approveAppeal(appealId, reviewer, notes);
    }
    else
    {
        return denyAppeal(appealId, reviewer, notes);
    }
}
