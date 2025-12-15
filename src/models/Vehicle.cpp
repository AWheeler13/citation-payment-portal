#include "Vehicle.h"
#include <sstream>
#include <algorithm>

Vehicle::Vehicle() : vehicleId(0), createdAt(0) {}

Vehicle::Vehicle(int id, const std::string& plate, const std::string& state,
                 const std::string& make, const std::string& model,
                 const std::string& color, const std::string& ownerName,
                 const std::string& ownerEmail, const std::string& ownerPhone)
    : vehicleId(id), licensePlate(plate), state(state), make(make),
      model(model), color(color), ownerName(ownerName),
      ownerEmail(ownerEmail), ownerPhone(ownerPhone)
{
    createdAt = std::time(nullptr);
}

std::string Vehicle::getDisplayInfo() const
{
    std::stringstream ss;
    ss << licensePlate << " (" << state << ") - "
       << color << " " << make << " " << model << "\n"
       << "Owner: " << ownerName;
    return ss.str();
}

bool Vehicle::validate() const
{
    //license plate must not be empty and should be uppercase alphanumeric
    if (licensePlate.empty() || licensePlate.length() > 10)
    {
        return false;
    }

    //state must be exactly 2 characters
    if (state.length() != 2)
    {
        return false;
    }

    //owner name is required
    if (ownerName.empty())
    {
        return false;
    }

    //basic email validation if provided
    if (!ownerEmail.empty())
    {
        if (ownerEmail.find('@') == std::string::npos)
        {
            return false;
        }
    }

    return true;
}
