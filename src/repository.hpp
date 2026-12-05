#pragma once

#include <cstddef>
#include <map>
#include <memory>
#include <vector>
#include <stdexcept>
#include <utility>


template <typename T>
class IRepositoryReader{
    public:
    virtual ~IRepositoryReader() = default;
    virtual const T& get(std::size_t id) const = 0;
    virtual std::vector<const T*> get_all() const = 0;
    virtual std::size_t size() const noexcept = 0;
};

template <typename T>
class IRepositoryWriter{
    public:
    virtual ~IRepositoryWriter() = default;
    virtual void add(std::unique_ptr<T> entity) = 0;
    virtual void remove(std::size_t id) = 0;
    virtual T& get_for_update(std::size_t id) = 0;

};

template <typename T>
class MapRepository : public IRepositoryWriter<T>, public IRepositoryReader<T> {
private:
    std::map<std::size_t, std::unique_ptr<T>> data_;

public:
    void add(std::unique_ptr<T> entity) override{
        if (!entity) throw std::invalid_argument("Invalid value of entity");
        std::size_t id = entity->get_id();
        auto [it,inserted] = data_.try_emplace(id, std::move(entity));
        if (!inserted) throw std::invalid_argument("Id exists");
    }

    void remove(std::size_t id) override{
        if (!data_.erase(id)) throw std::out_of_range("ID not found");

    }
    T& get_for_update(std::size_t id) override{
        return *data_.at(id);
    }
    const T& get(std::size_t id) const override{
        return *data_.at(id);
    }
    std::vector<const T*> get_all() const override{
        std::vector<const T*> v;
        v.reserve(data_.size());
        for (const auto& [id,entity] : data_){
            v.push_back(entity.get());
        }
        return v;

    }
    std::size_t size() const noexcept override {return data_.size();}

};