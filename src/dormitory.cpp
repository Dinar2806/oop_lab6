#include "dormitory.h"
#include <ostream>
#include <stdexcept>
#include <utility>

Dormitory::Dormitory(int id, std::string name, std::string address)
    : id_(id), name_(std::move(name)), address_(std::move(address))
{
    if (id_ <= 0 || name_.empty() || address_.empty())
    {
        throw std::invalid_argument("Укажите положительный ID, название и адрес");
    }
}

int Dormitory::id() const
{
    return id_;
}

const std::string& Dormitory::name() const
{
    return name_;
}

const std::string& Dormitory::address() const
{
    return address_;
}

std::ostream& operator<<(std::ostream& os, const Dormitory& dormitory)
{
    return os << dormitory.id_ << ' ' << dormitory.name_ << " | " << dormitory.address_;
}
