#ifndef CITATION_SERVICE_H
#define CITATION_SERVICE_H

#include <string>
#include <vector>
#include <memory>
#include "../database/DatabaseManager.h"
#include "../models/Citation.h"
#include "../models/Vehicle.h"

class CitationService
{
private:
    DatabaseManager* db;

    //helper to generate unique citation numbers
    std::string generateCitationNumber();

public:
    CitationService(DatabaseManager* database);

    //issue a new citation
    Citation issueCitation(const std::string& licensePlate,
                          const std::string& state,
                          const std::string& violationType,
                          const std::string& location,
                          double fineAmount,
                          const std::string& officerBadge,
                          const std::string& notes = "");

    //retrieve citations
    Citation getCitationByNumber(const std::string& citationNumber);
    std::vector<Citation> getCitationsByPlate(const std::string& licensePlate);
    std::vector<Citation> getOverdueCitations();
    std::vector<Citation> getAllCitations();

    //update citation status
    bool updateCitationStatus(int citationId, Citation::Status newStatus);
    bool updateCitationStatus(const std::string& citationNumber, Citation::Status newStatus);

    //get citation with vehicle details
    struct CitationDetail
    {
        Citation citation;
        Vehicle vehicle;
    };
    CitationDetail getCitationDetails(const std::string& citationNumber);
    std::vector<CitationDetail> getCitationDetailsByPlate(const std::string& licensePlate);
};

#endif //CITATION_SERVICE_H
