#include "DatabaseManager.h"
#include <iostream>
#include <fstream>
#include <sstream>

DatabaseManager::DatabaseManager(const std::string& path)
    : db(nullptr), dbPath(path), connected(false) {}

DatabaseManager::~DatabaseManager()
{
    disconnect();
}

bool DatabaseManager::connect()
{
    if (connected)
    {
        return true;
    }

    int result = sqlite3_open(dbPath.c_str(), &db);
    if (result != SQLITE_OK)
    {
        std::cerr << "Failed to open database: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    //enable foreign key constraints
    executeSQL("PRAGMA foreign_keys = ON;");

    connected = true;
    return true;
}

void DatabaseManager::disconnect()
{
    if (db != nullptr)
    {
        sqlite3_close(db);
        db = nullptr;
        connected = false;
    }
}

bool DatabaseManager::initializeSchema()
{
    //check if tables already exist
    const char* checkTableSQL = "SELECT name FROM sqlite_master WHERE type='table' AND name='administrators';";
    sqlite3_stmt* stmt;
    bool tablesExist = false;

    if (sqlite3_prepare_v2(db, checkTableSQL, -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            tablesExist = true;
        }
        sqlite3_finalize(stmt);
    }

    //if tables already exist, don't recreate them (to preserve data)
    if (tablesExist)
    {
        return true;
    }

    //tables don't exist, create them from safe init schema file
    std::ifstream schemaFile("src/database/init_schema.sql");
    if (!schemaFile.is_open())
    {
        std::cerr << "Could not open init_schema.sql file" << std::endl;
        return false;
    }

    std::stringstream buffer;
    buffer << schemaFile.rdbuf();
    std::string schema = buffer.str();
    schemaFile.close();

    //execute schema (split by semicolons and execute each statement)
    size_t pos = 0;
    while ((pos = schema.find(';')) != std::string::npos)
    {
        std::string statement = schema.substr(0, pos);
        if (!statement.empty() && statement.find_first_not_of(" \t\n\r") != std::string::npos)
        {
            if (!executeSQL(statement))
            {
                return false;
            }
        }
        schema.erase(0, pos + 1);
    }

    return true;
}

bool DatabaseManager::executeSQL(const std::string& sql)
{
    char* errMsg = nullptr;
    int result = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);

    if (result != SQLITE_OK)
    {
        std::cerr << "SQL Error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

std::string DatabaseManager::escapeString(const std::string& input)
{
    std::string output;
    for (char c : input)
    {
        if (c == '\'')
        {
            output += "''";
        }
        else
        {
            output += c;
        }
    }
    return output;
}

std::time_t DatabaseManager::parseTimestamp(const unsigned char* text)
{
    if (!text) return 0;

    std::string dateStr = reinterpret_cast<const char*>(text);
    std::tm tm = {};

    // Parse "YYYY-MM-DD HH:MM:SS" format
    if (sscanf(dateStr.c_str(), "%d-%d-%d %d:%d:%d",
               &tm.tm_year, &tm.tm_mon, &tm.tm_mday,
               &tm.tm_hour, &tm.tm_min, &tm.tm_sec) == 6)
    {
        tm.tm_year -= 1900;  // years since 1900
        tm.tm_mon -= 1;      // months since January (0-11)
        return mktime(&tm);
    }

    return 0;
}

std::string DatabaseManager::formatTimestamp(std::time_t time)
{
    if (time == 0) return "NULL";

    std::tm* tm = std::localtime(&time);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm);
    return std::string(buffer);
}

bool DatabaseManager::beginTransaction()
{
    return executeSQL("BEGIN TRANSACTION;");
}

bool DatabaseManager::commitTransaction()
{
    return executeSQL("COMMIT;");
}

bool DatabaseManager::rollbackTransaction()
{
    return executeSQL("ROLLBACK;");
}

//vehicle operations
int DatabaseManager::insertVehicle(const Vehicle& vehicle)
{
    std::stringstream ss;
    ss << "INSERT INTO vehicles (license_plate, state, make, model, color, "
       << "owner_name, owner_email, owner_phone) VALUES ('"
       << escapeString(vehicle.getLicensePlate()) << "', '"
       << escapeString(vehicle.getState()) << "', '"
       << escapeString(vehicle.getMake()) << "', '"
       << escapeString(vehicle.getModel()) << "', '"
       << escapeString(vehicle.getColor()) << "', '"
       << escapeString(vehicle.getOwnerName()) << "', '"
       << escapeString(vehicle.getOwnerEmail()) << "', '"
       << escapeString(vehicle.getOwnerPhone()) << "');";

    if (executeSQL(ss.str()))
    {
        return static_cast<int>(sqlite3_last_insert_rowid(db));
    }
    return -1;
}

Vehicle DatabaseManager::getVehicleById(int vehicleId)
{
    Vehicle vehicle;
    std::stringstream ss;
    ss << "SELECT * FROM vehicles WHERE vehicle_id = " << vehicleId << ";";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            vehicle.setVehicleId(sqlite3_column_int(stmt, 0));
            vehicle.setLicensePlate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            vehicle.setState(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
            vehicle.setMake(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            vehicle.setModel(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
            vehicle.setColor(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            vehicle.setOwnerName(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)));
            vehicle.setOwnerEmail(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
            vehicle.setOwnerPhone(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
        }
        sqlite3_finalize(stmt);
    }

    return vehicle;
}

Vehicle DatabaseManager::getVehicleByPlate(const std::string& licensePlate)
{
    Vehicle vehicle;
    std::stringstream ss;
    ss << "SELECT * FROM vehicles WHERE license_plate = '" << escapeString(licensePlate) << "';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            vehicle.setVehicleId(sqlite3_column_int(stmt, 0));
            vehicle.setLicensePlate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            vehicle.setState(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
            vehicle.setMake(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            vehicle.setModel(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
            vehicle.setColor(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            vehicle.setOwnerName(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)));
            vehicle.setOwnerEmail(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
            vehicle.setOwnerPhone(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
        }
        sqlite3_finalize(stmt);
    }

    return vehicle;
}

bool DatabaseManager::updateVehicle(const Vehicle& vehicle)
{
    std::stringstream ss;
    ss << "UPDATE vehicles SET "
       << "license_plate = '" << escapeString(vehicle.getLicensePlate()) << "', "
       << "state = '" << escapeString(vehicle.getState()) << "', "
       << "make = '" << escapeString(vehicle.getMake()) << "', "
       << "model = '" << escapeString(vehicle.getModel()) << "', "
       << "color = '" << escapeString(vehicle.getColor()) << "', "
       << "owner_name = '" << escapeString(vehicle.getOwnerName()) << "', "
       << "owner_email = '" << escapeString(vehicle.getOwnerEmail()) << "', "
       << "owner_phone = '" << escapeString(vehicle.getOwnerPhone()) << "' "
       << "WHERE vehicle_id = " << vehicle.getVehicleId() << ";";

    return executeSQL(ss.str());
}

std::vector<Vehicle> DatabaseManager::getAllVehicles()
{
    std::vector<Vehicle> vehicles;
    std::string sql = "SELECT * FROM vehicles;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Vehicle vehicle;
            vehicle.setVehicleId(sqlite3_column_int(stmt, 0));
            vehicle.setLicensePlate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            vehicle.setState(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
            vehicle.setMake(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            vehicle.setModel(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
            vehicle.setColor(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            vehicle.setOwnerName(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)));
            vehicle.setOwnerEmail(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
            vehicle.setOwnerPhone(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
            vehicles.push_back(vehicle);
        }
        sqlite3_finalize(stmt);
    }

    return vehicles;
}

//citation operations
int DatabaseManager::insertCitation(const Citation& citation)
{
    std::stringstream ss;
    ss << "INSERT INTO citations (citation_number, vehicle_id, violation_type, "
       << "violation_date, location, fine_amount, status, officer_badge, notes) VALUES ('"
       << escapeString(citation.getCitationNumber()) << "', "
       << citation.getVehicleId() << ", '"
       << escapeString(citation.getViolationType()) << "', '"
       << formatTimestamp(citation.getViolationDate()) << "', '"
       << escapeString(citation.getLocation()) << "', "
       << citation.getFineAmount() << ", '"
       << Citation::statusToString(citation.getStatus()) << "', '"
       << escapeString(citation.getOfficerBadge()) << "', '"
       << escapeString(citation.getNotes()) << "');";

    if (executeSQL(ss.str()))
    {
        return static_cast<int>(sqlite3_last_insert_rowid(db));
    }
    return -1;
}

Citation DatabaseManager::getCitationById(int citationId)
{
    Citation citation;
    std::stringstream ss;
    ss << "SELECT * FROM citations WHERE citation_id = " << citationId << ";";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            citation.setCitationId(sqlite3_column_int(stmt, 0));
            citation.setCitationNumber(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            citation.setVehicleId(sqlite3_column_int(stmt, 2));
            citation.setViolationType(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            citation.setViolationDate(parseTimestamp(sqlite3_column_text(stmt, 4)));
            citation.setLocation(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            citation.setFineAmount(sqlite3_column_double(stmt, 6));
            citation.setStatus(Citation::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7))));
            citation.setOfficerBadge(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
            citation.setNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9)));
        }
        sqlite3_finalize(stmt);
    }

    return citation;
}

Citation DatabaseManager::getCitationByNumber(const std::string& citationNumber)
{
    Citation citation;
    std::stringstream ss;
    ss << "SELECT * FROM citations WHERE citation_number = '" << escapeString(citationNumber) << "';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            citation.setCitationId(sqlite3_column_int(stmt, 0));
            citation.setCitationNumber(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            citation.setVehicleId(sqlite3_column_int(stmt, 2));
            citation.setViolationType(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            citation.setViolationDate(parseTimestamp(sqlite3_column_text(stmt, 4)));
            citation.setLocation(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            citation.setFineAmount(sqlite3_column_double(stmt, 6));
            citation.setStatus(Citation::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7))));
            citation.setOfficerBadge(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
            citation.setNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9)));
        }
        sqlite3_finalize(stmt);
    }

    return citation;
}

std::vector<Citation> DatabaseManager::getCitationsByVehicleId(int vehicleId)
{
    std::vector<Citation> citations;
    std::stringstream ss;
    ss << "SELECT * FROM citations WHERE vehicle_id = " << vehicleId << ";";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Citation citation;
            citation.setCitationId(sqlite3_column_int(stmt, 0));
            citation.setCitationNumber(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            citation.setVehicleId(sqlite3_column_int(stmt, 2));
            citation.setViolationType(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            citation.setViolationDate(parseTimestamp(sqlite3_column_text(stmt, 4)));
            citation.setLocation(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            citation.setFineAmount(sqlite3_column_double(stmt, 6));
            citation.setStatus(Citation::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7))));
            citation.setOfficerBadge(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
            citation.setNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9)));
            citations.push_back(citation);
        }
        sqlite3_finalize(stmt);
    }

    return citations;
}

std::vector<Citation> DatabaseManager::getCitationsByPlate(const std::string& licensePlate)
{
    std::vector<Citation> citations;
    std::stringstream ss;
    ss << "SELECT c.* FROM citations c "
       << "JOIN vehicles v ON c.vehicle_id = v.vehicle_id "
       << "WHERE v.license_plate = '" << escapeString(licensePlate) << "';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Citation citation;
            citation.setCitationId(sqlite3_column_int(stmt, 0));
            citation.setCitationNumber(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            citation.setVehicleId(sqlite3_column_int(stmt, 2));
            citation.setViolationType(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            citation.setViolationDate(parseTimestamp(sqlite3_column_text(stmt, 4)));
            citation.setLocation(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            citation.setFineAmount(sqlite3_column_double(stmt, 6));
            citation.setStatus(Citation::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7))));
            citation.setOfficerBadge(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
            citation.setNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9)));
            citations.push_back(citation);
        }
        sqlite3_finalize(stmt);
    }

    return citations;
}

std::vector<Citation> DatabaseManager::getCitationsByStatus(Citation::Status status)
{
    std::vector<Citation> citations;
    std::stringstream ss;
    ss << "SELECT * FROM citations WHERE status = '" << Citation::statusToString(status) << "';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Citation citation;
            citation.setCitationId(sqlite3_column_int(stmt, 0));
            citation.setCitationNumber(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            citation.setVehicleId(sqlite3_column_int(stmt, 2));
            citation.setViolationType(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            citation.setViolationDate(parseTimestamp(sqlite3_column_text(stmt, 4)));
            citation.setLocation(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            citation.setFineAmount(sqlite3_column_double(stmt, 6));
            citation.setStatus(Citation::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7))));
            citation.setOfficerBadge(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
            citation.setNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9)));
            citations.push_back(citation);
        }
        sqlite3_finalize(stmt);
    }

    return citations;
}

std::vector<Citation> DatabaseManager::getAllCitations()
{
    std::vector<Citation> citations;
    std::string sql = "SELECT * FROM citations;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Citation citation;
            citation.setCitationId(sqlite3_column_int(stmt, 0));
            citation.setCitationNumber(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
            citation.setVehicleId(sqlite3_column_int(stmt, 2));
            citation.setViolationType(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            citation.setViolationDate(parseTimestamp(sqlite3_column_text(stmt, 4)));
            citation.setLocation(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            citation.setFineAmount(sqlite3_column_double(stmt, 6));
            citation.setStatus(Citation::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7))));
            citation.setOfficerBadge(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8)));
            citation.setNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9)));
            citations.push_back(citation);
        }
        sqlite3_finalize(stmt);
    }

    return citations;
}

bool DatabaseManager::updateCitation(const Citation& citation)
{
    std::stringstream ss;
    ss << "UPDATE citations SET "
       << "citation_number = '" << escapeString(citation.getCitationNumber()) << "', "
       << "vehicle_id = " << citation.getVehicleId() << ", "
       << "violation_type = '" << escapeString(citation.getViolationType()) << "', "
       << "violation_date = '" << formatTimestamp(citation.getViolationDate()) << "', "
       << "location = '" << escapeString(citation.getLocation()) << "', "
       << "fine_amount = " << citation.getFineAmount() << ", "
       << "status = '" << Citation::statusToString(citation.getStatus()) << "', "
       << "officer_badge = '" << escapeString(citation.getOfficerBadge()) << "', "
       << "notes = '" << escapeString(citation.getNotes()) << "' "
       << "WHERE citation_id = " << citation.getCitationId() << ";";

    return executeSQL(ss.str());
}

bool DatabaseManager::updateCitationStatus(int citationId, Citation::Status status)
{
    std::stringstream ss;
    ss << "UPDATE citations SET status = '" << Citation::statusToString(status)
       << "' WHERE citation_id = " << citationId << ";";

    return executeSQL(ss.str());
}

//payment operations
int DatabaseManager::insertPayment(const Payment& payment)
{
    std::stringstream ss;
    ss << "INSERT INTO payments (citation_id, payment_amount, payment_method, transaction_id) VALUES ("
       << payment.getCitationId() << ", "
       << payment.getAmount() << ", '"
       << Payment::methodToString(payment.getMethod()) << "', '"
       << escapeString(payment.getTransactionId()) << "');";

    if (executeSQL(ss.str()))
    {
        return static_cast<int>(sqlite3_last_insert_rowid(db));
    }
    return -1;
}

Payment DatabaseManager::getPaymentById(int paymentId)
{
    Payment payment;
    std::stringstream ss;
    ss << "SELECT * FROM payments WHERE payment_id = " << paymentId << ";";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            payment.setPaymentId(sqlite3_column_int(stmt, 0));
            payment.setCitationId(sqlite3_column_int(stmt, 1));
            payment.setAmount(sqlite3_column_double(stmt, 2));
            payment.setPaymentDate(parseTimestamp(sqlite3_column_text(stmt, 3)));
            payment.setMethod(Payment::stringToMethod(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4))));
            payment.setTransactionId(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
        }
        sqlite3_finalize(stmt);
    }

    return payment;
}

std::vector<Payment> DatabaseManager::getPaymentsByCitationId(int citationId)
{
    std::vector<Payment> payments;
    std::stringstream ss;
    ss << "SELECT * FROM payments WHERE citation_id = " << citationId << ";";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Payment payment;
            payment.setPaymentId(sqlite3_column_int(stmt, 0));
            payment.setCitationId(sqlite3_column_int(stmt, 1));
            payment.setAmount(sqlite3_column_double(stmt, 2));
            payment.setPaymentDate(parseTimestamp(sqlite3_column_text(stmt, 3)));
            payment.setMethod(Payment::stringToMethod(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4))));
            payment.setTransactionId(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            payments.push_back(payment);
        }
        sqlite3_finalize(stmt);
    }

    return payments;
}

//appeal operations
int DatabaseManager::insertAppeal(const Appeal& appeal)
{
    std::stringstream ss;
    ss << "INSERT INTO appeals (citation_id, reason, status) VALUES ("
       << appeal.getCitationId() << ", '"
       << escapeString(appeal.getReason()) << "', '"
       << Appeal::statusToString(appeal.getStatus()) << "');";

    if (executeSQL(ss.str()))
    {
        return static_cast<int>(sqlite3_last_insert_rowid(db));
    }
    return -1;
}

Appeal DatabaseManager::getAppealById(int appealId)
{
    Appeal appeal;
    std::stringstream ss;
    ss << "SELECT * FROM appeals WHERE appeal_id = " << appealId << ";";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            appeal.setAppealId(sqlite3_column_int(stmt, 0));
            appeal.setCitationId(sqlite3_column_int(stmt, 1));
            appeal.setAppealDate(parseTimestamp(sqlite3_column_text(stmt, 2)));
            appeal.setReason(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            appeal.setStatus(Appeal::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4))));
            if (sqlite3_column_text(stmt, 5))
            {
                appeal.setReviewedBy(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            }
            appeal.setReviewDate(parseTimestamp(sqlite3_column_text(stmt, 6)));
            if (sqlite3_column_text(stmt, 7))
            {
                appeal.setReviewNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
            }
        }
        sqlite3_finalize(stmt);
    }

    return appeal;
}

std::vector<Appeal> DatabaseManager::getAppealsByCitationId(int citationId)
{
    std::vector<Appeal> appeals;
    std::stringstream ss;
    ss << "SELECT * FROM appeals WHERE citation_id = " << citationId << ";";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Appeal appeal;
            appeal.setAppealId(sqlite3_column_int(stmt, 0));
            appeal.setCitationId(sqlite3_column_int(stmt, 1));
            appeal.setAppealDate(parseTimestamp(sqlite3_column_text(stmt, 2)));
            appeal.setReason(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            appeal.setStatus(Appeal::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4))));
            if (sqlite3_column_text(stmt, 5))
            {
                appeal.setReviewedBy(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            }
            appeal.setReviewDate(parseTimestamp(sqlite3_column_text(stmt, 6)));
            if (sqlite3_column_text(stmt, 7))
            {
                appeal.setReviewNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
            }
            appeals.push_back(appeal);
        }
        sqlite3_finalize(stmt);
    }

    return appeals;
}

std::vector<Appeal> DatabaseManager::getAppealsByStatus(Appeal::Status status)
{
    std::vector<Appeal> appeals;
    std::stringstream ss;
    ss << "SELECT * FROM appeals WHERE status = '" << Appeal::statusToString(status) << "';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            Appeal appeal;
            appeal.setAppealId(sqlite3_column_int(stmt, 0));
            appeal.setCitationId(sqlite3_column_int(stmt, 1));
            appeal.setAppealDate(parseTimestamp(sqlite3_column_text(stmt, 2)));
            appeal.setReason(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
            appeal.setStatus(Appeal::stringToStatus(
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4))));
            if (sqlite3_column_text(stmt, 5))
            {
                appeal.setReviewedBy(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            }
            appeal.setReviewDate(parseTimestamp(sqlite3_column_text(stmt, 6)));
            if (sqlite3_column_text(stmt, 7))
            {
                appeal.setReviewNotes(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
            }
            appeals.push_back(appeal);
        }
        sqlite3_finalize(stmt);
    }

    return appeals;
}

bool DatabaseManager::updateAppeal(const Appeal& appeal)
{
    std::stringstream ss;
    ss << "UPDATE appeals SET "
       << "reason = '" << escapeString(appeal.getReason()) << "', "
       << "status = '" << Appeal::statusToString(appeal.getStatus()) << "', "
       << "reviewed_by = '" << escapeString(appeal.getReviewedBy()) << "', "
       << "review_date = " << appeal.getReviewDate() << ", "
       << "review_notes = '" << escapeString(appeal.getReviewNotes()) << "' "
       << "WHERE appeal_id = " << appeal.getAppealId() << ";";

    return executeSQL(ss.str());
}

//reporting queries
double DatabaseManager::getTotalRevenue()
{
    double total = 0.0;
    std::string sql = "SELECT SUM(payment_amount) FROM payments;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            total = sqlite3_column_double(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    return total;
}

double DatabaseManager::getOutstandingAmount()
{
    double total = 0.0;
    std::string sql = "SELECT SUM(fine_amount) FROM citations WHERE status = 'UNPAID' OR status = 'APPEALED';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            total = sqlite3_column_double(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    return total;
}

int DatabaseManager::getOutstandingCount()
{
    int count = 0;
    std::string sql = "SELECT COUNT(*) FROM citations WHERE status = 'UNPAID' OR status = 'APPEALED';";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            count = sqlite3_column_int(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    return count;
}

std::vector<std::pair<std::string, int>> DatabaseManager::getViolationTypeCounts()
{
    std::vector<std::pair<std::string, int>> results;
    std::string sql = "SELECT violation_type, COUNT(*) as count FROM citations GROUP BY violation_type ORDER BY count DESC;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            std::string violationType = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            int count = sqlite3_column_int(stmt, 1);
            results.push_back({violationType, count});
        }
        sqlite3_finalize(stmt);
    }

    return results;
}
