#include "PaymentService.h"
#include <sstream>
#include <iomanip>
#include <random>

PaymentService::PaymentService(DatabaseManager* database) : db(database) {}

std::string PaymentService::generateTransactionId()
{
    //generate transaction ID in format: TXN-TIMESTAMP-RANDOM
    std::time_t now = std::time(nullptr);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1000, 9999);

    std::stringstream ss;
    ss << "TXN-" << now << "-" << dis(gen);
    return ss.str();
}

Payment PaymentService::processPayment(int citationId, double amount, Payment::Method method)
{
    Citation citation = db->getCitationById(citationId);

    if (citation.getCitationId() == 0)
    {
        //citation not found, return empty payment
        return Payment();
    }

    //check if citation is in a payable status
    if (citation.getStatus() == Citation::Status::PAID ||
        citation.getStatus() == Citation::Status::DISMISSED)
    {
        //already paid or dismissed
        return Payment();
    }

    //create payment record
    Payment payment;
    payment.setCitationId(citationId);
    payment.setAmount(amount);
    payment.setMethod(method);
    payment.setTransactionId(generateTransactionId());
    payment.setPaymentDate(std::time(nullptr));

    //insert payment into database
    int paymentId = db->insertPayment(payment);
    payment.setPaymentId(paymentId);

    //update citation status to PAID
    citation.updateStatus(Citation::Status::PAID);
    db->updateCitation(citation);

    return payment;
}

Payment PaymentService::processPayment(const std::string& citationNumber, double amount, Payment::Method method)
{
    Citation citation = db->getCitationByNumber(citationNumber);

    if (citation.getCitationId() == 0)
    {
        return Payment();
    }

    return processPayment(citation.getCitationId(), amount, method);
}

double PaymentService::calculateTotalDue(int citationId)
{
    Citation citation = db->getCitationById(citationId);

    if (citation.getCitationId() == 0)
    {
        return 0.0;
    }

    return citation.calculateTotalDue();
}

double PaymentService::calculateTotalDue(const std::string& citationNumber)
{
    Citation citation = db->getCitationByNumber(citationNumber);

    if (citation.getCitationId() == 0)
    {
        return 0.0;
    }

    return citation.calculateTotalDue();
}

std::vector<Payment> PaymentService::getPaymentHistory(int citationId)
{
    return db->getPaymentsByCitationId(citationId);
}

std::vector<Payment> PaymentService::getPaymentHistory(const std::string& citationNumber)
{
    Citation citation = db->getCitationByNumber(citationNumber);

    if (citation.getCitationId() == 0)
    {
        return std::vector<Payment>();
    }

    return db->getPaymentsByCitationId(citation.getCitationId());
}

double PaymentService::calculateLateFee(const Citation& citation)
{
    double totalDue = citation.calculateTotalDue();
    double baseFine = citation.getFineAmount();
    return totalDue - baseFine;
}
