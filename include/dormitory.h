#pragma once
#include <iosfwd>
#include <string>

class Dormitory
{
private:
    int id_;
    std::string name_;
    std::string address_;

public:
    Dormitory(int id, std::string name, std::string address);

    int id() const;
    const std::string& name() const;
    const std::string& address() const;

    friend std::ostream& operator<<(std::ostream& os, const Dormitory& dormitory);
};
