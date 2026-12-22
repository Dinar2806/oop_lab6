#pragma once
#include "repository.h"
#include <algorithm>
#include <iterator>
#include <map>
#include <stdexcept>
#include <utility>

template <typename T>
class MapRepository : public Repository<T>
{
private:
    std::map<int, std::shared_ptr<const T>> data_;

public:
    bool insert(std::shared_ptr<const T> record) override
    {
        if (!record) throw std::invalid_argument("Пустая запись");
        int id = record->id();
        return data_.emplace(id, std::move(record)).second;
    }

    bool update(std::shared_ptr<const T> record) override
    {
        if (!record) throw std::invalid_argument("Пустая запись");
        auto it = data_.find(record->id());
        if (it == data_.end()) return false;
        it->second = std::move(record);
        return true;
    }

    bool remove(int id) override
    {
        return data_.erase(id) != 0;
    }

    std::shared_ptr<const T> find(int id) const override
    {
        auto it = data_.find(id);
        if (it == data_.end()) return nullptr;
        return it->second;
    }

    std::vector<std::shared_ptr<const T>> all() const override
    {
        std::vector<std::shared_ptr<const T>> result;
        result.reserve(data_.size());
        std::transform(data_.begin(), data_.end(), std::back_inserter(result),
                       [](const auto& entry) { return entry.second; });
        return result;
    }
};
