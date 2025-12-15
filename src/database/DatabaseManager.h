#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <string>
#include <vector>
#include <memory>
#include <sqlite3.h>
#include "../models/Vehicle.h"
#include "../models/Citation.h"
#include "../models/Payment.h"
#include "../models/Appeal.h"

class DatabaseManager
{
private:
    sqlite3* db;
    std::string dbPath;
    bool connected;

    //helper methods
    bool executeSQL(const std::string& sql);
    std::string escapeString(const std::string& input);
    std::time_t parseTimestamp(const unsigned char* text);
    std::string formatTimestamp(std::time_t time);

public:
    DatabaseManager(const std::string& path);
    ~DatabaseManager();

    //connection management
    bool connect();
    void disconnect();
    bool isConnected() const
    { return connected; }

    //initialize database
    bool initializeSchema();

    //transaction management
    bool beginTransaction();
    bool commitTransaction();
    bool rollbackTransaction();

    //vehicle operations
    int insertVehicle(const Vehicle& vehicle);
    Vehicle getVehicleById(int vehicleId);
    Vehicle getVehicleByPlate(const std::string& licensePlate);
    bool updateVehicle(const Vehicle& vehicle);
    std::vector<Vehicle> getAllVehicles();

    //citation operations
    int insertCitation(const Citation& citation);
    Citation getCitationById(int citationId);
    Citation getCitationByNumber(const std::string& citationNumber);
    std::vector<Citation> getCitationsByVehicleId(int vehicleId);
    std::vector<Citation> getCitationsByPlate(const std::string& licensePlate);
    std::vector<Citation> getCitationsByStatus(Citation::Status status);
    std::vector<Citation> getAllCitations();
    bool updateCitation(const Citation& citation);
    bool updateCitationStatus(int citationId, Citation::Status status);

    //payment operations
    int insertPayment(const Payment& payment);
    Payment getPaymentById(int paymentId);
    std::vector<Payment> getPaymentsByCitationId(int citationId);

    //appeal operations
    int insertAppeal(const Appeal& appeal);
    Appeal getAppealById(int appealId);
    std::vector<Appeal> getAppealsByCitationId(int citationId);
    std::vector<Appeal> getAppealsByStatus(Appeal::Status status);
    bool updateAppeal(const Appeal& appeal);

    //reporting queries
    double getTotalRevenue();
    double getOutstandingAmount();
    int getOutstandingCount();
    std::vector<std::pair<std::string, int>> getViolationTypeCounts();

    //direct database access (for custom queries)
    sqlite3* getDatabase()
    { return db; }
};

#endif //DATABASE_MANAGER_H
