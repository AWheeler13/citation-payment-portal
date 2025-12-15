#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include "database/DatabaseManager.h"
#include "services/CitationService.h"
#include "services/PaymentService.h"
#include "services/AppealService.h"

void printHeader(const std::string& title)
{
    std::cout << "\n========================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "========================================\n";
}

void printMenu()
{
    printHeader("PARKING CITATION MANAGEMENT SYSTEM");
    std::cout << "\n1.  Issue Citation (Officer)";
    std::cout << "\n2.  Lookup Citations by License Plate (Citizen)";
    std::cout << "\n3.  View Citation Details";
    std::cout << "\n4.  Process Payment";
    std::cout << "\n5.  Submit Appeal";
    std::cout << "\n6.  View Pending Appeals (Admin)";
    std::cout << "\n7.  Review Appeal (Admin)";
    std::cout << "\n8.  View All Citations";
    std::cout << "\n9.  View Overdue Citations";
    std::cout << "\n10. Generate Reports";
    std::cout << "\n0.  Exit";
    std::cout << "\n\nEnter choice: ";
}

std::string formatTime(std::time_t timestamp)
{
    if (timestamp == 0) return "N/A";
    std::tm* tm = std::localtime(&timestamp);
    char buffer[100];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm);
    return std::string(buffer);
}

void issueCitation(CitationService& citationService)
{
    printHeader("Issue New Citation");

    std::string licensePlate, state, violationType, location, officerBadge, notes;
    double fineAmount;

    std::cout << "Enter license plate: ";
    std::cin >> licensePlate;
    std::cout << "Enter state (2 letters): ";
    std::cin >> state;
    std::cin.ignore();

    std::cout << "\nViolation Types:";
    std::cout << "\n1. Expired Meter ($25)";
    std::cout << "\n2. No Parking Zone ($50)";
    std::cout << "\n3. Handicap Violation ($250)";
    std::cout << "\n4. Fire Hydrant ($100)";
    std::cout << "\n5. Street Cleaning ($35)";
    std::cout << "\nSelect violation type (1-5): ";

    int violationChoice;
    std::cin >> violationChoice;
    std::cin.ignore();

    switch (violationChoice)
    {
        case 1: violationType = "Expired Meter"; fineAmount = 25.0; break;
        case 2: violationType = "No Parking Zone"; fineAmount = 50.0; break;
        case 3: violationType = "Handicap Violation"; fineAmount = 250.0; break;
        case 4: violationType = "Fire Hydrant"; fineAmount = 100.0; break;
        case 5: violationType = "Street Cleaning"; fineAmount = 35.0; break;
        default: violationType = "General Violation"; fineAmount = 40.0; break;
    }

    std::cout << "Enter location: ";
    std::getline(std::cin, location);
    std::cout << "Enter officer badge number: ";
    std::getline(std::cin, officerBadge);
    std::cout << "Enter notes (optional): ";
    std::getline(std::cin, notes);

    Citation citation = citationService.issueCitation(licensePlate, state, violationType,
                                                     location, fineAmount, officerBadge, notes);

    std::cout << "\n*** CITATION ISSUED SUCCESSFULLY ***\n";
    std::cout << "Citation Number: " << citation.getCitationNumber() << "\n";
    std::cout << "Fine Amount: $" << std::fixed << std::setprecision(2) << fineAmount << "\n";
    std::cout << "Pay within 30 days to avoid late fees.\n";
}

void lookupCitationsByPlate(CitationService& citationService, PaymentService& paymentService)
{
    printHeader("Lookup Citations by License Plate");

    std::string licensePlate;
    std::cout << "Enter license plate: ";
    std::cin >> licensePlate;

    auto details = citationService.getCitationDetailsByPlate(licensePlate);

    if (details.empty())
    {
        std::cout << "\nNo citations found for license plate: " << licensePlate << "\n";
        return;
    }

    std::cout << "\nFound " << details.size() << " citation(s):\n";
    std::cout << std::string(100, '-') << "\n";

    for (const auto& detail : details)
    {
        const Citation& c = detail.citation;
        std::cout << "\nCitation #: " << c.getCitationNumber();
        std::cout << "\nViolation: " << c.getViolationType();
        std::cout << "\nDate: " << formatTime(c.getViolationDate());
        std::cout << "\nLocation: " << c.getLocation();
        std::cout << "\nOriginal Fine: $" << std::fixed << std::setprecision(2) << c.getFineAmount();

        double totalDue = c.calculateTotalDue();
        std::cout << "\nTotal Due: $" << std::fixed << std::setprecision(2) << totalDue;

        if (totalDue > c.getFineAmount())
        {
            std::cout << " (includes late fee)";
        }

        std::cout << "\nStatus: " << c.getStatusString();

        if (c.isOverdue() && c.getStatus() == Citation::Status::UNPAID)
        {
            std::cout << " - OVERDUE!";
        }

        std::cout << "\n" << std::string(100, '-') << "\n";
    }
}

void viewCitationDetails(CitationService& citationService)
{
    printHeader("View Citation Details");

    std::string citationNumber;
    std::cout << "Enter citation number: ";
    std::cin >> citationNumber;

    auto detail = citationService.getCitationDetails(citationNumber);

    if (detail.citation.getCitationId() == 0)
    {
        std::cout << "\nCitation not found!\n";
        return;
    }

    const Citation& c = detail.citation;
    const Vehicle& v = detail.vehicle;

    std::cout << "\n*** CITATION DETAILS ***\n";
    std::cout << "\nCitation Number: " << c.getCitationNumber();
    std::cout << "\nViolation Type: " << c.getViolationType();
    std::cout << "\nViolation Date: " << formatTime(c.getViolationDate());
    std::cout << "\nLocation: " << c.getLocation();
    std::cout << "\nOfficer Badge: " << c.getOfficerBadge();
    std::cout << "\nNotes: " << (c.getNotes().empty() ? "None" : c.getNotes());

    std::cout << "\n\n*** VEHICLE INFORMATION ***\n";
    std::cout << "\nLicense Plate: " << v.getLicensePlate() << " (" << v.getState() << ")";
    std::cout << "\nVehicle: " << v.getColor() << " " << v.getMake() << " " << v.getModel();
    std::cout << "\nOwner: " << v.getOwnerName();

    std::cout << "\n\n*** PAYMENT INFORMATION ***\n";
    std::cout << "\nOriginal Fine: $" << std::fixed << std::setprecision(2) << c.getFineAmount();
    std::cout << "\nTotal Due: $" << std::fixed << std::setprecision(2) << c.calculateTotalDue();
    std::cout << "\nStatus: " << c.getStatusString();

    if (c.isOverdue())
    {
        std::cout << "\n*** WARNING: This citation is OVERDUE! ***";
    }

    std::cout << "\n";
}

void processPayment(PaymentService& paymentService)
{
    printHeader("Process Payment");

    std::string citationNumber;
    std::cout << "Enter citation number: ";
    std::cin >> citationNumber;

    double totalDue = paymentService.calculateTotalDue(citationNumber);

    if (totalDue == 0.0)
    {
        std::cout << "\nCitation not found or already paid!\n";
        return;
    }

    std::cout << "\nTotal Amount Due: $" << std::fixed << std::setprecision(2) << totalDue;

    std::cout << "\n\nPayment Methods:";
    std::cout << "\n1. Cash";
    std::cout << "\n2. Credit/Debit Card";
    std::cout << "\n3. Check";
    std::cout << "\n4. Online";
    std::cout << "\nSelect payment method (1-4): ";

    int methodChoice;
    std::cin >> methodChoice;

    Payment::Method method;
    switch (methodChoice)
    {
        case 1: method = Payment::Method::CASH; break;
        case 2: method = Payment::Method::CARD; break;
        case 3: method = Payment::Method::CHECK; break;
        case 4: method = Payment::Method::ONLINE; break;
        default: method = Payment::Method::CASH; break;
    }

    Payment payment = paymentService.processPayment(citationNumber, totalDue, method);

    if (payment.getPaymentId() == 0)
    {
        std::cout << "\nPayment processing failed!\n";
        return;
    }

    std::cout << "\n*** PAYMENT SUCCESSFUL ***\n";
    std::cout << "Transaction ID: " << payment.getTransactionId() << "\n";
    std::cout << "Amount Paid: $" << std::fixed << std::setprecision(2) << payment.getAmount() << "\n";
    std::cout << "Payment Method: " << payment.getMethodString() << "\n";
    std::cout << "Date: " << formatTime(payment.getPaymentDate()) << "\n";
    std::cout << "\nThank you for your payment!\n";
}

void submitAppeal(AppealService& appealService)
{
    printHeader("Submit Appeal");

    std::string citationNumber;
    std::cout << "Enter citation number: ";
    std::cin >> citationNumber;
    std::cin.ignore();

    std::cout << "Enter reason for appeal: ";
    std::string reason;
    std::getline(std::cin, reason);

    Appeal appeal = appealService.submitAppeal(citationNumber, reason);

    if (appeal.getAppealId() == 0)
    {
        std::cout << "\nAppeal submission failed! Citation may not exist or cannot be appealed.\n";
        return;
    }

    std::cout << "\n*** APPEAL SUBMITTED SUCCESSFULLY ***\n";
    std::cout << "Appeal ID: " << appeal.getAppealId() << "\n";
    std::cout << "Status: PENDING REVIEW\n";
    std::cout << "You will be notified of the decision.\n";
}

void viewPendingAppeals(AppealService& appealService, DatabaseManager& db)
{
    printHeader("Pending Appeals");

    std::vector<Appeal> appeals = appealService.getPendingAppeals();

    if (appeals.empty())
    {
        std::cout << "\nNo pending appeals.\n";
        return;
    }

    std::cout << "\nFound " << appeals.size() << " pending appeal(s):\n";

    for (const auto& appeal : appeals)
    {
        Citation citation = db.getCitationById(appeal.getCitationId());

        std::cout << "\n" << std::string(80, '-');
        std::cout << "\nAppeal ID: " << appeal.getAppealId();
        std::cout << "\nCitation #: " << citation.getCitationNumber();
        std::cout << "\nViolation: " << citation.getViolationType();
        std::cout << "\nFine Amount: $" << std::fixed << std::setprecision(2) << citation.getFineAmount();
        std::cout << "\nAppeal Date: " << formatTime(appeal.getAppealDate());
        std::cout << "\nReason: " << appeal.getReason();
        std::cout << "\n";
    }

    std::cout << std::string(80, '-') << "\n";
}

void reviewAppeal(AppealService& appealService)
{
    printHeader("Review Appeal");

    int appealId;
    std::cout << "Enter appeal ID: ";
    std::cin >> appealId;
    std::cin.ignore();

    std::cout << "\nDecision:";
    std::cout << "\n1. Approve (dismiss citation)";
    std::cout << "\n2. Deny (citation remains)";
    std::cout << "\nEnter choice (1-2): ";

    int decision;
    std::cin >> decision;
    std::cin.ignore();

    std::cout << "Enter reviewer name: ";
    std::string reviewer;
    std::getline(std::cin, reviewer);

    std::cout << "Enter review notes: ";
    std::string notes;
    std::getline(std::cin, notes);

    bool success = appealService.reviewAppeal(appealId, decision == 1, reviewer, notes);

    if (success)
    {
        std::cout << "\n*** APPEAL REVIEWED SUCCESSFULLY ***\n";
        std::cout << "Decision: " << (decision == 1 ? "APPROVED" : "DENIED") << "\n";
    }
    else
    {
        std::cout << "\nAppeal review failed! Appeal may not exist or already reviewed.\n";
    }
}

void viewAllCitations(CitationService& citationService)
{
    printHeader("All Citations");

    std::vector<Citation> citations = citationService.getAllCitations();

    if (citations.empty())
    {
        std::cout << "\nNo citations in the system.\n";
        return;
    }

    std::cout << "\nTotal Citations: " << citations.size() << "\n\n";
    std::cout << std::left << std::setw(20) << "Citation #"
              << std::setw(25) << "Violation"
              << std::setw(10) << "Fine"
              << std::setw(12) << "Status" << "\n";
    std::cout << std::string(67, '-') << "\n";

    for (const auto& c : citations)
    {
        std::cout << std::left << std::setw(20) << c.getCitationNumber()
                  << std::setw(25) << c.getViolationType()
                  << "$" << std::setw(9) << std::fixed << std::setprecision(2) << c.getFineAmount()
                  << std::setw(12) << c.getStatusString() << "\n";
    }
}

void viewOverdueCitations(CitationService& citationService)
{
    printHeader("Overdue Citations");

    std::vector<Citation> citations = citationService.getOverdueCitations();

    if (citations.empty())
    {
        std::cout << "\nNo overdue citations.\n";
        return;
    }

    std::cout << "\nOverdue Citations: " << citations.size() << "\n\n";
    std::cout << std::left << std::setw(20) << "Citation #"
              << std::setw(25) << "Violation"
              << std::setw(12) << "Original"
              << std::setw(12) << "Total Due" << "\n";
    std::cout << std::string(69, '-') << "\n";

    for (const auto& c : citations)
    {
        std::cout << std::left << std::setw(20) << c.getCitationNumber()
                  << std::setw(25) << c.getViolationType()
                  << "$" << std::setw(11) << std::fixed << std::setprecision(2) << c.getFineAmount()
                  << "$" << std::setw(11) << std::fixed << std::setprecision(2) << c.calculateTotalDue() << "\n";
    }
}

void generateReports(DatabaseManager& db)
{
    printHeader("System Reports");

    std::cout << "\n*** FINANCIAL SUMMARY ***\n";
    std::cout << "Total Revenue Collected: $" << std::fixed << std::setprecision(2) << db.getTotalRevenue() << "\n";
    std::cout << "Outstanding Amount: $" << std::fixed << std::setprecision(2) << db.getOutstandingAmount() << "\n";
    std::cout << "Outstanding Citations: " << db.getOutstandingCount() << "\n";

    std::cout << "\n*** VIOLATION BREAKDOWN ***\n";
    auto violationCounts = db.getViolationTypeCounts();

    if (violationCounts.empty())
    {
        std::cout << "No violations recorded.\n";
    }
    else
    {
        std::cout << std::left << std::setw(30) << "Violation Type" << std::setw(10) << "Count" << "\n";
        std::cout << std::string(40, '-') << "\n";
        for (const auto& pair : violationCounts)
        {
            std::cout << std::left << std::setw(30) << pair.first << std::setw(10) << pair.second << "\n";
        }
    }
}

int main()
{
    //initialize database
    DatabaseManager db("data/citations.db");

    if (!db.connect())
    {
        std::cerr << "Failed to connect to database!\n";
        return 1;
    }

    //initialize schema (creates tables if they don't exist)
    if (!db.initializeSchema())
    {
        std::cerr << "Failed to initialize database schema!\n";
        return 1;
    }

    //create service instances
    CitationService citationService(&db);
    PaymentService paymentService(&db);
    AppealService appealService(&db);

    int choice;
    do
    {
        printMenu();
        std::cin >> choice;

        switch (choice)
        {
            case 1:
                issueCitation(citationService);
                break;
            case 2:
                lookupCitationsByPlate(citationService, paymentService);
                break;
            case 3:
                viewCitationDetails(citationService);
                break;
            case 4:
                processPayment(paymentService);
                break;
            case 5:
                submitAppeal(appealService);
                break;
            case 6:
                viewPendingAppeals(appealService, db);
                break;
            case 7:
                reviewAppeal(appealService);
                break;
            case 8:
                viewAllCitations(citationService);
                break;
            case 9:
                viewOverdueCitations(citationService);
                break;
            case 10:
                generateReports(db);
                break;
            case 0:
                std::cout << "\nThank you for using the Parking Citation Management System!\n";
                break;
            default:
                std::cout << "\nInvalid choice. Please try again.\n";
        }

        if (choice != 0)
        {
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }

    } while (choice != 0);

    db.disconnect();
    return 0;
}
