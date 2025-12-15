#include <iostream>
#include "../../external/crow/crow_all.h"
#include "RestAPI.h"
#include "../database/DatabaseManager.h"
#include "../services/CitationService.h"
#include "../services/PaymentService.h"
#include "../services/AppealService.h"

int main()
{
    std::cout << "========================================\n";
    std::cout << "  Parking Citation Management System\n";
    std::cout << "  REST API Server\n";
    std::cout << "========================================\n\n";

    //initialize database
    DatabaseManager db("data/citations.db");

    if (!db.connect())
    {
        std::cerr << "Failed to connect to database!\n";
        return 1;
    }

    std::cout << "Database connected\n";

    //initialize schema if needed
    if (!db.initializeSchema())
    {
        std::cerr << "Failed to initialize database schema!\n";
        return 1;
    }

    std::cout << "Database schema initialized\n";

    //create service instances
    CitationService citationService(&db);
    PaymentService paymentService(&db);
    AppealService appealService(&db);

    std::cout << "Services initialized\n\n";

    //create Crow app
    crow::SimpleApp app;

    //setup REST API routes
    RestAPI api(&db, &citationService, &paymentService, &appealService);
    api.setupRoutes(app);

    std::cout << "========================================\n";
    std::cout << "  API Server Starting\n";
    std::cout << "========================================\n";
    std::cout << "  URL: http://localhost:8080\n";
    std::cout << "  Health Check: http://localhost:8080/api/health\n";
    std::cout << "  CORS Enabled for: http://localhost:3000\n";
    std::cout << "========================================\n\n";
    std::cout << "Press Ctrl+C to stop the server\n\n";

    //run server
    app.port(8080).multithreaded().run();

    //cleanup
    db.disconnect();
    return 0;
}
