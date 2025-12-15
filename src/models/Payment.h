#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>
#include <ctime>

class Payment
{
public:
    enum class Method
    {
        CASH,
        CARD,
        CHECK,
        ONLINE
    };

private:
    int paymentId;
    int citationId;
    double amount;
    std::time_t paymentDate;
    Method method;
    std::string transactionId;

public:
    //constructors
    Payment();
    Payment(int id, int citationId, double amount, Method method,
            const std::string& transactionId);

    //getters
    int getPaymentId() const
    { return paymentId; }
    int getCitationId() const
    { return citationId; }
    double getAmount() const
    { return amount; }
    std::time_t getPaymentDate() const
    { return paymentDate; }
    Method getMethod() const
    { return method; }
    std::string getTransactionId() const
    { return transactionId; }

    //setters
    void setPaymentId(int id)
    { paymentId = id; }
    void setCitationId(int id)
    { citationId = id; }
    void setAmount(double amt)
    { amount = amt; }
    void setPaymentDate(std::time_t date)
    { paymentDate = date; }
    void setMethod(Method m)
    { method = m; }
    void setTransactionId(const std::string& id)
    { transactionId = id; }

    //utility methods
    std::string getMethodString() const;
    static std::string methodToString(Method method);
    static Method stringToMethod(const std::string& methodStr);
    bool processPayment();
};

#endif //PAYMENT_H
