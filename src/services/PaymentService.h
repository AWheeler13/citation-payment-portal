#ifndef PAYMENT_SERVICE_H
#define PAYMENT_SERVICE_H

#include <string>
#include <vector>
#include "../database/DatabaseManager.h"
#include "../models/Payment.h"
#include "../models/Citation.h"

class PaymentService
{
private:
    DatabaseManager* db;

    //helper to generate transaction ID
    std::string generateTransactionId();

public:
    PaymentService(DatabaseManager* database);

    //process payment
    Payment processPayment(int citationId, double amount, Payment::Method method);
    Payment processPayment(const std::string& citationNumber, double amount, Payment::Method method);

    //calculate total due (including late fees)
    double calculateTotalDue(int citationId);
    double calculateTotalDue(const std::string& citationNumber);

    //get payment history
    std::vector<Payment> getPaymentHistory(int citationId);
    std::vector<Payment> getPaymentHistory(const std::string& citationNumber);

    //calculate late fee for a citation
    double calculateLateFee(const Citation& citation);
};

#endif //PAYMENT_SERVICE_H
