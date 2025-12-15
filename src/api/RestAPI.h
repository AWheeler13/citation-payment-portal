#ifndef RESTAPI_H
#define RESTAPI_H

#include <string>
#include <sstream>
#include <iomanip>
#include "../database/DatabaseManager.h"
#include "../services/CitationService.h"
#include "../services/PaymentService.h"
#include "../services/AppealService.h"
#include "../models/Citation.h"
#include "../models/Payment.h"
#include "../models/Appeal.h"
#include "../models/Vehicle.h"

//forward declare crow types
namespace crow
{
    template<typename... Middlewares>
    class Crow;
    using SimpleApp = Crow<>;
}

class RestAPI
{
private:
    DatabaseManager* db;
    CitationService* citationService;
    PaymentService* paymentService;
    AppealService* appealService;

    //json serialization helpers
    std::string citationToJSON(const Citation& citation);
    std::string vehicleToJSON(const Vehicle& vehicle);
    std::string paymentToJSON(const Payment& payment);
    std::string appealToJSON(const Appeal& appeal);
    std::string citationDetailToJSON(const CitationService::CitationDetail& detail);

    //utility functions
    std::string timeToISO8601(std::time_t time);
    std::string escapeJSON(const std::string& input);

    //response builders
    std::string successResponse(const std::string& data);
    std::string errorResponse(const std::string& message, const std::string& code = "ERROR");

public:
    RestAPI(DatabaseManager* database,
            CitationService* citationSvc,
            PaymentService* paymentSvc,
            AppealService* appealSvc);

    ~RestAPI();

    void setupRoutes(crow::SimpleApp& app);
    void run(int port = 8080);
};

#endif //RESTAPI_H
