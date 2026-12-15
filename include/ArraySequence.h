#ifndef SEM3_ARRAYSEQUENCE_H
#define SEM3_ARRAYSEQUENCE_H
#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class ArraySequence {
private:
    std::unique_ptr<T[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void Reserve(std::size_t newCapacity) {
        if (newCapacity <= capacity_)
            return;

        auto newData = std::make_unique<T[]>(newCapacity);

        for (std::size_t i = 0; i < size_; ++i)
            newData[i] = data_[i];

        data_ = std::move(newData);
        capacity_ = newCapacity;
    }

public:
    ArraySequence() = default;

    ArraySequence(const ArraySequence& other) {
        Reserve(other.capacity_);

        for (std::size_t i = 0; i < other.size_; ++i)
            data_[i] = other.data_[i];

        size_ = other.size_;
    }

    ArraySequence(ArraySequence&& other) noexcept
        : data_(std::move(other.data_)),
          size_(std::exchange(other.size_, 0)),
          capacity_(std::exchange(other.capacity_, 0)) {}

    ArraySequence& operator=(ArraySequence other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);

        return *this;
    }

    std::size_t GetLength() const {
        return size_;
    }

    std::size_t GetCapacity() const {
        return capacity_;
    }

    bool IsEmpty() const {
        return size_ == 0;
    }

    void Append(T value) {
        if (size_ == capacity_)
            Reserve(capacity_ == 0 ? 1 : capacity_ * 2);

        data_[size_] = std::move(value);
        ++size_;
    }

    T& Get(std::size_t index) {
        if (index >= size_)
            throw std::out_of_range("Invalid index");

        return data_[index];
    }

    const T& Get(std::size_t index) const {
        if (index >= size_)
            throw std::out_of_range("Invalid index");

        return data_[index];
    }

    T& operator[](std::size_t index) {
        return Get(index);
    }

    const T& operator[](std::size_t index) const {
        return Get(index);
    }

    void Clear() {
        data_.reset();
        size_ = 0;
        capacity_ = 0;
    }
};
#endif //SEM3_ARRAYSEQUENCE_H
