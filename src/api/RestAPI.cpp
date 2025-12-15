#include "RestAPI.h"
#include "../../external/crow/crow_all.h"
#include <vector>
#include <ctime>

RestAPI::RestAPI(DatabaseManager* database,
                 CitationService* citationSvc,
                 PaymentService* paymentSvc,
                 AppealService* appealSvc)
    : db(database), citationService(citationSvc),
      paymentService(paymentSvc), appealService(appealSvc)
{
}

RestAPI::~RestAPI()
{
}

//utility: convert time_t to ISO-8601 string
std::string RestAPI::timeToISO8601(std::time_t time)
{
    if (time == 0) return "null";
    std::tm* tm = std::gmtime(&time);
    char buffer[100];
    std::strftime(buffer, sizeof(buffer), "\"%Y-%m-%dT%H:%M:%SZ\"", tm);
    return std::string(buffer);
}

//utility: escape JSON string
std::string RestAPI::escapeJSON(const std::string& input)
{
    std::string output;
    for (char c : input)
    {
        switch (c)
        {
            case '"': output += "\\\""; break;
            case '\\': output += "\\\\"; break;
            case '\n': output += "\\n"; break;
            case '\r': output += "\\r"; break;
            case '\t': output += "\\t"; break;
            default: output += c; break;
        }
    }
    return output;
}

//json serialization: citation
std::string RestAPI::citationToJSON(const Citation& c)
{
    std::ostringstream json;
    json << std::fixed << std::setprecision(2);
    json << "{"
         << "\"citationId\":" << c.getCitationId() << ","
         << "\"citationNumber\":\"" << escapeJSON(c.getCitationNumber()) << "\","
         << "\"vehicleId\":" << c.getVehicleId() << ","
         << "\"violationType\":\"" << escapeJSON(c.getViolationType()) << "\","
         << "\"violationDate\":" << timeToISO8601(c.getViolationDate()) << ","
         << "\"location\":\"" << escapeJSON(c.getLocation()) << "\","
         << "\"fineAmount\":" << c.getFineAmount() << ","
         << "\"totalDue\":" << c.calculateTotalDue() << ","
         << "\"status\":\"" << c.getStatusString() << "\","
         << "\"isOverdue\":" << (c.isOverdue() ? "true" : "false") << ","
         << "\"officerBadge\":\"" << escapeJSON(c.getOfficerBadge()) << "\","
         << "\"notes\":\"" << escapeJSON(c.getNotes()) << "\","
         << "\"createdAt\":" << timeToISO8601(c.getCreatedAt())
         << "}";
    return json.str();
}

//json serialization: vehicle
std::string RestAPI::vehicleToJSON(const Vehicle& v)
{
    std::ostringstream json;
    json << "{"
         << "\"vehicleId\":" << v.getVehicleId() << ","
         << "\"licensePlate\":\"" << escapeJSON(v.getLicensePlate()) << "\","
         << "\"state\":\"" << escapeJSON(v.getState()) << "\","
         << "\"make\":\"" << escapeJSON(v.getMake()) << "\","
         << "\"model\":\"" << escapeJSON(v.getModel()) << "\","
         << "\"color\":\"" << escapeJSON(v.getColor()) << "\","
         << "\"ownerName\":\"" << escapeJSON(v.getOwnerName()) << "\","
         << "\"ownerEmail\":\"" << escapeJSON(v.getOwnerEmail()) << "\","
         << "\"ownerPhone\":\"" << escapeJSON(v.getOwnerPhone()) << "\","
         << "\"createdAt\":" << timeToISO8601(v.getCreatedAt())
         << "}";
    return json.str();
}

//json serialization: payment
std::string RestAPI::paymentToJSON(const Payment& p)
{
    std::ostringstream json;
    json << std::fixed << std::setprecision(2);
    json << "{"
         << "\"paymentId\":" << p.getPaymentId() << ","
         << "\"citationId\":" << p.getCitationId() << ","
         << "\"amount\":" << p.getAmount() << ","
         << "\"paymentDate\":" << timeToISO8601(p.getPaymentDate()) << ","
         << "\"method\":\"" << p.getMethodString() << "\","
         << "\"transactionId\":\"" << escapeJSON(p.getTransactionId()) << "\""
         << "}";
    return json.str();
}

//json serialization: appeal
std::string RestAPI::appealToJSON(const Appeal& a)
{
    std::ostringstream json;
    json << "{"
         << "\"appealId\":" << a.getAppealId() << ","
         << "\"citationId\":" << a.getCitationId() << ","
         << "\"appealDate\":" << timeToISO8601(a.getAppealDate()) << ","
         << "\"reason\":\"" << escapeJSON(a.getReason()) << "\","
         << "\"status\":\"" << a.getStatusString() << "\","
         << "\"reviewedBy\":\"" << escapeJSON(a.getReviewedBy()) << "\","
         << "\"reviewDate\":" << timeToISO8601(a.getReviewDate()) << ","
         << "\"reviewNotes\":\"" << escapeJSON(a.getReviewNotes()) << "\""
         << "}";
    return json.str();
}

//json serialization: citation detail (citation + vehicle)
std::string RestAPI::citationDetailToJSON(const CitationService::CitationDetail& detail)
{
    std::ostringstream json;
    json << "{"
         << "\"citation\":" << citationToJSON(detail.citation) << ","
         << "\"vehicle\":" << vehicleToJSON(detail.vehicle)
         << "}";
    return json.str();
}

//response builders
std::string RestAPI::successResponse(const std::string& data)
{
    return "{\"success\":true,\"data\":" + data + "}";
}

std::string RestAPI::errorResponse(const std::string& message, const std::string& code)
{
    return "{\"success\":false,\"error\":\"" + escapeJSON(message) + "\",\"code\":\"" + code + "\"}";
}

//setup all routes
void RestAPI::setupRoutes(crow::SimpleApp& app)
{
    //health check
    CROW_ROUTE(app, "/api/health")([]()
    {
        crow::response res(200, "{\"status\":\"OK\",\"service\":\"Citation Management API\"}");
        res.add_header("Access-Control-Allow-Origin", "*");
        return res;
    });

    //POST /api/auth/login - administrator login (with OPTIONS for CORS)
    CROW_ROUTE(app, "/api/auth/login").methods(crow::HTTPMethod::Post, crow::HTTPMethod::Options)
    ([this](const crow::request& req)
    {
        //handle CORS preflight
        if (req.method == crow::HTTPMethod::Options)
        {
            crow::response res(204);
            res.add_header("Access-Control-Allow-Origin", "*");
            res.add_header("Access-Control-Allow-Methods", "POST, OPTIONS");
            res.add_header("Access-Control-Allow-Headers", "Content-Type");
            return res;
        }

        //handle POST login
        try
        {
            auto body = crow::json::load(req.body);
            if (!body)
            {
                crow::response res(400, errorResponse("Invalid JSON", "BAD_REQUEST"));
                res.add_header("Access-Control-Allow-Origin", "*");
                return res;
            }

            std::string employeeId = body["employeeId"].s();
            std::string password = body["password"].s();

            //query database for administrator
            std::string query = "SELECT admin_id, employee_id, full_name, role FROM administrators WHERE employee_id = ? AND password_hash = ? AND is_active = 1";
            sqlite3_stmt* stmt;
            if (sqlite3_prepare_v2(db->getDatabase(), query.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
            {
                throw std::runtime_error("Failed to prepare login query");
            }

            sqlite3_bind_text(stmt, 1, employeeId.c_str(), -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_STATIC);

            crow::response res;
            if (sqlite3_step(stmt) == SQLITE_ROW)
            {
                //login successful
                int adminId = sqlite3_column_int(stmt, 0);
                std::string empId = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                std::string fullName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                std::string role = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

                //update last_login
                std::string updateQuery = "UPDATE administrators SET last_login = CURRENT_TIMESTAMP WHERE admin_id = ?";
                sqlite3_stmt* updateStmt;
                if (sqlite3_prepare_v2(db->getDatabase(), updateQuery.c_str(), -1, &updateStmt, nullptr) == SQLITE_OK)
                {
                    sqlite3_bind_int(updateStmt, 1, adminId);
                    sqlite3_step(updateStmt);
                    sqlite3_finalize(updateStmt);
                }

                std::ostringstream json;
                json << "{"
                     << "\"adminId\":" << adminId << ","
                     << "\"employeeId\":\"" << escapeJSON(empId) << "\","
                     << "\"fullName\":\"" << escapeJSON(fullName) << "\","
                     << "\"role\":\"" << escapeJSON(role) << "\""
                     << "}";

                res = crow::response(200, successResponse(json.str()));
            }
            else
            {
                //login failed
                res = crow::response(401, errorResponse("Invalid credentials", "UNAUTHORIZED"));
            }

            sqlite3_finalize(stmt);
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;

        }
        catch (const std::exception& e)
        {
            crow::response res(500, errorResponse(e.what(), "SERVER_ERROR"));
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;
        }
    });

    //GET /api/citations - get all citations
    CROW_ROUTE(app, "/api/citations")
    ([this]()
    {
        try
        {
            auto citations = citationService->getAllCitations();
            std::ostringstream json;
            json << "[";
            for (size_t i = 0; i < citations.size(); ++i)
            {
                json << citationToJSON(citations[i]);
                if (i < citations.size() - 1) json << ",";
            }
            json << "]";
            crow::response res(200, successResponse(json.str()));
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;
        }
        catch (const std::exception& e)
        {
            crow::response res(500, errorResponse(e.what(), "SERVER_ERROR"));
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;
        }
    });

    //GET /api/citations/number/<citationNumber> - get citation by number
    CROW_ROUTE(app, "/api/citations/number/<string>")
    ([this](const std::string& citationNumber)
    {
        try
        {
            auto detail = citationService->getCitationDetails(citationNumber);
            if (detail.citation.getCitationId() == 0)
            {
                crow::response res(404, errorResponse("Citation not found", "NOT_FOUND"));
                res.add_header("Access-Control-Allow-Origin", "*");
                return res;
            }
            crow::response res(200, successResponse(citationDetailToJSON(detail)));
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;
        }
        catch (const std::exception& e)
        {
            crow::response res(500, errorResponse(e.what(), "SERVER_ERROR"));
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;
        }
    });

    //GET /api/citations/plate/<licensePlate> - get citations by plate
    CROW_ROUTE(app, "/api/citations/plate/<string>")
    ([this](const std::string& licensePlate)
    {
        try
        {
            auto details = citationService->getCitationDetailsByPlate(licensePlate);
            std::ostringstream json;
            json << "[";
            for (size_t i = 0; i < details.size(); ++i)
            {
                json << citationDetailToJSON(details[i]);
                if (i < details.size() - 1) json << ",";
            }
            json << "]";
            crow::response res(200, successResponse(json.str()));
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;
        }
        catch (const std::exception& e)
        {
            crow::response res(500, errorResponse(e.what(), "SERVER_ERROR"));
            res.add_header("Access-Control-Allow-Origin", "*");
            return res;
        }
    });

    //GET /api/citations/overdue - get overdue citations
    CROW_ROUTE(app, "/api/citations/overdue")
    ([this]()
    {
        try
        {
            auto citations = citationService->getOverdueCitations();
            std::ostringstream json;
            json << "[";
            for (size_t i = 0; i < citations.size(); ++i)
            {
                json << citationToJSON(citations[i]);
                if (i < citations.size() - 1) json << ",";
            }
            json << "]";
            return crow::response(200, successResponse(json.str()));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //POST /api/citations - issue new citation
    CROW_ROUTE(app, "/api/citations").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req)
    {
        try
        {
            auto body = crow::json::load(req.body);
            if (!body)
            {
                return crow::response(400, errorResponse("Invalid JSON", "INVALID_JSON"));
            }

            std::string licensePlate = body["licensePlate"].s();
            std::string state = body["state"].s();
            std::string violationType = body["violationType"].s();
            std::string location = body["location"].s();
            double fineAmount = body["fineAmount"].d();
            std::string officerBadge = body["officerBadge"].s();
            std::string notes = "";
            if (body.has("notes"))
            {
                notes = body["notes"].s();
            }

            Citation citation = citationService->issueCitation(
                licensePlate, state, violationType, location,
                fineAmount, officerBadge, notes
            );

            return crow::response(201, successResponse(citationToJSON(citation)));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //POST /api/payments - process payment
    CROW_ROUTE(app, "/api/payments").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req)
    {
        try
        {
            auto body = crow::json::load(req.body);
            if (!body)
            {
                return crow::response(400, errorResponse("Invalid JSON", "INVALID_JSON"));
            }

            std::string citationNumber = body["citationNumber"].s();
            double amount = body["amount"].d();
            std::string methodStr = body["method"].s();

            Payment::Method method = Payment::stringToMethod(methodStr);
            Payment payment = paymentService->processPayment(citationNumber, amount, method);

            if (payment.getPaymentId() == 0)
            {
                return crow::response(400, errorResponse("Payment processing failed", "PAYMENT_FAILED"));
            }

            return crow::response(201, successResponse(paymentToJSON(payment)));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //POST /api/payments/calculate - calculate total due
    CROW_ROUTE(app, "/api/payments/calculate").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req)
    {
        try
        {
            auto body = crow::json::load(req.body);
            if (!body)
            {
                return crow::response(400, errorResponse("Invalid JSON", "INVALID_JSON"));
            }

            std::string citationNumber = body["citationNumber"].s();
            double totalDue = paymentService->calculateTotalDue(citationNumber);

            if (totalDue == 0.0)
            {
                return crow::response(404, errorResponse("Citation not found or already paid", "NOT_FOUND"));
            }

            std::ostringstream json;
            json << std::fixed << std::setprecision(2);
            json << "{\"citationNumber\":\"" << escapeJSON(citationNumber) << "\","
                 << "\"totalDue\":" << totalDue << "}";

            return crow::response(200, successResponse(json.str()));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //POST /api/appeals - submit appeal
    CROW_ROUTE(app, "/api/appeals").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req)
    {
        try
        {
            auto body = crow::json::load(req.body);
            if (!body)
            {
                return crow::response(400, errorResponse("Invalid JSON", "INVALID_JSON"));
            }

            std::string citationNumber = body["citationNumber"].s();
            std::string reason = body["reason"].s();

            Appeal appeal = appealService->submitAppeal(citationNumber, reason);

            if (appeal.getAppealId() == 0)
            {
                return crow::response(400, errorResponse("Appeal submission failed", "APPEAL_FAILED"));
            }

            return crow::response(201, successResponse(appealToJSON(appeal)));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //GET /api/appeals/pending - get pending appeals
    CROW_ROUTE(app, "/api/appeals/pending")
    ([this]()
    {
        try
        {
            auto appeals = appealService->getPendingAppeals();
            std::ostringstream json;
            json << "[";
            for (size_t i = 0; i < appeals.size(); ++i)
            {
                json << appealToJSON(appeals[i]);
                if (i < appeals.size() - 1) json << ",";
            }
            json << "]";
            return crow::response(200, successResponse(json.str()));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //PUT /api/appeals/<id>/approve - approve appeal
    CROW_ROUTE(app, "/api/appeals/<int>/approve").methods(crow::HTTPMethod::Put)
    ([this](const crow::request& req, int appealId)
    {
        try
        {
            auto body = crow::json::load(req.body);
            if (!body)
            {
                return crow::response(400, errorResponse("Invalid JSON", "INVALID_JSON"));
            }

            std::string reviewer = body["reviewer"].s();
            std::string notes = body["notes"].s();

            bool success = appealService->approveAppeal(appealId, reviewer, notes);

            if (!success)
            {
                return crow::response(400, errorResponse("Appeal approval failed", "APPROVAL_FAILED"));
            }

            return crow::response(200, successResponse("{\"message\":\"Appeal approved\"}"));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //PUT /api/appeals/<id>/deny - deny appeal
    CROW_ROUTE(app, "/api/appeals/<int>/deny").methods(crow::HTTPMethod::Put)
    ([this](const crow::request& req, int appealId)
    {
        try
        {
            auto body = crow::json::load(req.body);
            if (!body)
            {
                return crow::response(400, errorResponse("Invalid JSON", "INVALID_JSON"));
            }

            std::string reviewer = body["reviewer"].s();
            std::string notes = body["notes"].s();

            bool success = appealService->denyAppeal(appealId, reviewer, notes);

            if (!success)
            {
                return crow::response(400, errorResponse("Appeal denial failed", "DENY_FAILED"));
            }

            return crow::response(200, successResponse("{\"message\":\"Appeal denied\"}"));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //GET /api/reports/revenue - financial summary
    CROW_ROUTE(app, "/api/reports/revenue")
    ([this]()
    {
        try
        {
            double totalRevenue = db->getTotalRevenue();
            double outstandingAmount = db->getOutstandingAmount();
            int outstandingCount = db->getOutstandingCount();

            std::ostringstream json;
            json << std::fixed << std::setprecision(2);
            json << "{"
                 << "\"totalRevenue\":" << totalRevenue << ","
                 << "\"outstandingAmount\":" << outstandingAmount << ","
                 << "\"outstandingCount\":" << outstandingCount
                 << "}";

            return crow::response(200, successResponse(json.str()));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });

    //GET /api/reports/violations - violation breakdown
    CROW_ROUTE(app, "/api/reports/violations")
    ([this]()
    {
        try
        {
            auto violations = db->getViolationTypeCounts();
            std::ostringstream json;
            json << "[";
            for (size_t i = 0; i < violations.size(); ++i)
            {
                json << "{"
                     << "\"violationType\":\"" << escapeJSON(violations[i].first) << "\","
                     << "\"count\":" << violations[i].second
                     << "}";
                if (i < violations.size() - 1) json << ",";
            }
            json << "]";
            return crow::response(200, successResponse(json.str()));
        }
        catch (const std::exception& e)
        {
            return crow::response(500, errorResponse(e.what(), "SERVER_ERROR"));
        }
    });
}
