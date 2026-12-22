#pragma once
#include <memory>
#include <vector>

template <typename T>
class ReadRepository
{
public:
    virtual ~ReadRepository() = default;

    virtual std::shared_ptr<const T> find(int id) const = 0;
    virtual std::vector<std::shared_ptr<const T>> all() const = 0;
};

template <typename T>
class Repository : public ReadRepository<T>
{
public:
    virtual bool insert(std::shared_ptr<const T> record) = 0;
    virtual bool update(std::shared_ptr<const T> record) = 0;
    virtual bool remove(int id) = 0;
};
