#ifndef CALENDAR_CORE_MYVECTOR_HPP
#define CALENDAR_CORE_MYVECTOR_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class MyVector {
private:
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

    void reallocate(size_t newCapacity) {
        T* newData = new T[newCapacity];
        for (size_t i = 0; i < size_; ++i) {
            newData[i] = std::move(data_[i]);
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

public:
    using iterator = T*;
    using const_iterator = const T*;

    MyVector() = default;

    MyVector(const MyVector& other) : size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data_ = new T[capacity_];
            for (size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
    }

    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            delete[] data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            data_ = capacity_ > 0 ? new T[capacity_] : nullptr;
            for (size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
        return *this;
    }

    MyVector(MyVector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    MyVector& operator=(MyVector&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    ~MyVector() {
        delete[] data_;
    }

    void push_back(const T& value) {
        if (size_ == capacity_) {
            reallocate(capacity_ == 0 ? 4 : capacity_ * 2);
        }
        data_[size_++] = value;
    }

    void pop_back() {
        if (size_ > 0) {
            --size_;
        }
    }

    iterator erase(iterator pos) {
        if (pos < begin() || pos >= end()) {
            throw std::out_of_range("Iterator out of range in MyVector::erase");
        }
        size_t index = static_cast<size_t>(pos - begin());
        for (size_t i = index; i + 1 < size_; ++i) {
            data_[i] = std::move(data_[i + 1]);
        }
        --size_;
        return begin() + index;
    }

    void removeAt(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range in MyVector::removeAt");
        }
        erase(begin() + index);
    }

    T& get(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range in MyVector::get");
        }
        return data_[index];
    }

    const T& get(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range in MyVector::get");
        }
        return data_[index];
    }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

    int find(const T& value) const {
        for (size_t i = 0; i < size_; ++i) {
            if (data_[i] == value) return static_cast<int>(i);
        }
        return -1;
    }

    [[nodiscard]] bool isEmpty() const { return size_ == 0; }
    [[nodiscard]] bool empty() const { return size_ == 0; }
    [[nodiscard]] size_t size() const { return size_; }

    void clear() { size_ = 0; }

    iterator begin() { return data_; }
    iterator end() { return data_ + size_; }
    const_iterator begin() const { return data_; }
    const_iterator end() const { return data_ + size_; }
};

#endif // CALENDAR_CORE_MYVECTOR_HPP
