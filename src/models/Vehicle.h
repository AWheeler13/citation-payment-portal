#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <ctime>

class Vehicle
{
private:
    int vehicleId;
    std::string licensePlate;
    std::string state;
    std::string make;
    std::string model;
    std::string color;
    std::string ownerName;
    std::string ownerEmail;
    std::string ownerPhone;
    std::time_t createdAt;

public:
    //constructors
    Vehicle();
    Vehicle(int id, const std::string& plate, const std::string& state,
            const std::string& make, const std::string& model,
            const std::string& color, const std::string& ownerName,
            const std::string& ownerEmail, const std::string& ownerPhone);

    //getters
    int getVehicleId() const
    { return vehicleId; }
    std::string getLicensePlate() const
    { return licensePlate; }
    std::string getState() const
    { return state; }
    std::string getMake() const
    { return make; }
    std::string getModel() const
    { return model; }
    std::string getColor() const
    { return color; }
    std::string getOwnerName() const
    { return ownerName; }
    std::string getOwnerEmail() const
    { return ownerEmail; }
    std::string getOwnerPhone() const
    { return ownerPhone; }
    std::time_t getCreatedAt() const
    { return createdAt; }

    //setters
    void setVehicleId(int id)
    { vehicleId = id; }
    void setLicensePlate(const std::string& plate)
    { licensePlate = plate; }
    void setState(const std::string& st)
    { state = st; }
    void setMake(const std::string& mk)
    { make = mk; }
    void setModel(const std::string& mdl)
    { model = mdl; }
    void setColor(const std::string& clr)
    { color = clr; }
    void setOwnerName(const std::string& name)
    { ownerName = name; }
    void setOwnerEmail(const std::string& email)
    { ownerEmail = email; }
    void setOwnerPhone(const std::string& phone)
    { ownerPhone = phone; }
    void setCreatedAt(std::time_t time)
    { createdAt = time; }

    //utility methods
    std::string getDisplayInfo() const;
    bool validate() const;
};

#endif //VEHICLE_H
