#include "Payment.h"

Payment::Payment()
    : paymentId(0), citationId(0), amount(0.0), paymentDate(0),
      method(Method::CASH) {}

Payment::Payment(int id, int citationId, double amount, Method method,
                 const std::string& transactionId)
    : paymentId(id), citationId(citationId), amount(amount),
      method(method), transactionId(transactionId)
{
    paymentDate = std::time(nullptr);
}

std::string Payment::getMethodString() const
{
    return methodToString(method);
}

std::string Payment::methodToString(Method method)
{
    switch (method)
    {
        case Method::CASH: return "CASH";
        case Method::CARD: return "CARD";
        case Method::CHECK: return "CHECK";
        case Method::ONLINE: return "ONLINE";
        default: return "UNKNOWN";
    }
}

Payment::Method Payment::stringToMethod(const std::string& methodStr)
{
    if (methodStr == "CASH") return Method::CASH;
    if (methodStr == "CARD") return Method::CARD;
    if (methodStr == "CHECK") return Method::CHECK;
    if (methodStr == "ONLINE") return Method::ONLINE;
    return Method::CASH; //default
}

bool Payment::processPayment()
{
    //in a real system, this would integrate with payment gateway
    //for now, we'll just validate that the amount is positive
    return amount > 0.0;
}
