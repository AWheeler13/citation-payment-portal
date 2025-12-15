#include "CitationService.h"
#include <sstream>
#include <iomanip>
#include <random>
#include <ctime>

CitationService::CitationService(DatabaseManager* database) : db(database) {}

std::string CitationService::generateCitationNumber()
{
    //generate citation number in format: CT-YYYYMMDD-XXXXX
    std::time_t now = std::time(nullptr);
    std::tm* tm = std::localtime(&now);

    std::stringstream ss;
    ss << "CT-"
       << std::setfill('0') << std::setw(4) << (tm->tm_year + 1900)
       << std::setfill('0') << std::setw(2) << (tm->tm_mon + 1)
       << std::setfill('0') << std::setw(2) << tm->tm_mday
       << "-";

    //add random 5-digit number
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(10000, 99999);
    ss << dis(gen);

    return ss.str();
}

Citation CitationService::issueCitation(const std::string& licensePlate,
                                       const std::string& state,
                                       const std::string& violationType,
                                       const std::string& location,
                                       double fineAmount,
                                       const std::string& officerBadge,
                                       const std::string& notes)
{
    //first, check if vehicle exists or create it
    Vehicle vehicle = db->getVehicleByPlate(licensePlate);
    int vehicleId;

    if (vehicle.getVehicleId() == 0)
    {
        //vehicle doesn't exist, create a basic record
        vehicle.setLicensePlate(licensePlate);
        vehicle.setState(state);
        vehicle.setOwnerName("Unknown"); //will need to be updated later
        vehicleId = db->insertVehicle(vehicle);
        vehicle.setVehicleId(vehicleId);
    }
    else
    {
        vehicleId = vehicle.getVehicleId();
    }

    //create citation
    Citation citation;
    citation.setCitationNumber(generateCitationNumber());
    citation.setVehicleId(vehicleId);
    citation.setViolationType(violationType);
    citation.setViolationDate(std::time(nullptr));
    citation.setLocation(location);
    citation.setFineAmount(fineAmount);
    citation.setStatus(Citation::Status::UNPAID);
    citation.setOfficerBadge(officerBadge);
    citation.setNotes(notes);

    int citationId = db->insertCitation(citation);
    citation.setCitationId(citationId);

    return citation;
}

Citation CitationService::getCitationByNumber(const std::string& citationNumber)
{
    return db->getCitationByNumber(citationNumber);
}

std::vector<Citation> CitationService::getCitationsByPlate(const std::string& licensePlate)
{
    return db->getCitationsByPlate(licensePlate);
}

std::vector<Citation> CitationService::getOverdueCitations()
{
    std::vector<Citation> allCitations = db->getAllCitations();
    std::vector<Citation> overdueCitations;

    for (const auto& citation : allCitations)
    {
        if (citation.isOverdue())
        {
            overdueCitations.push_back(citation);
        }
    }

    return overdueCitations;
}

std::vector<Citation> CitationService::getAllCitations()
{
    return db->getAllCitations();
}

bool CitationService::updateCitationStatus(int citationId, Citation::Status newStatus)
{
    Citation citation = db->getCitationById(citationId);
    if (citation.getCitationId() == 0)
    {
        return false;
    }

    citation.updateStatus(newStatus);
    return db->updateCitation(citation);
}

bool CitationService::updateCitationStatus(const std::string& citationNumber, Citation::Status newStatus)
{
    Citation citation = db->getCitationByNumber(citationNumber);
    if (citation.getCitationId() == 0)
    {
        return false;
    }

    citation.updateStatus(newStatus);
    return db->updateCitation(citation);
}

CitationService::CitationDetail CitationService::getCitationDetails(const std::string& citationNumber)
{
    CitationDetail detail;
    detail.citation = db->getCitationByNumber(citationNumber);

    if (detail.citation.getCitationId() != 0)
    {
        detail.vehicle = db->getVehicleById(detail.citation.getVehicleId());
    }

    return detail;
}

std::vector<CitationService::CitationDetail> CitationService::getCitationDetailsByPlate(const std::string& licensePlate)
{
    std::vector<CitationDetail> details;
    std::vector<Citation> citations = db->getCitationsByPlate(licensePlate);

    Vehicle vehicle = db->getVehicleByPlate(licensePlate);

    for (const auto& citation : citations)
    {
        CitationDetail detail;
        detail.citation = citation;
        detail.vehicle = vehicle;
        details.push_back(detail);
    }

    return details;
}
