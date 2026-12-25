/**
 * @file MyVector.hpp
 * @brief Шаблонный динамический массив MyVector.
 */

#ifndef CALENDAR_CORE_MYVECTOR_HPP
#define CALENDAR_CORE_MYVECTOR_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>

/**
 * @brief Пользовательская реализация динамического массива с автоматическим расширением памяти.
 * @tparam T Тип хранимых элементов.
 */
template <typename T>
class MyVector {
private:
    T* data_ = nullptr;    ///< Указатель на выделенный буфер элементов.
    size_t size_ = 0;      ///< Текущее количество элементов.
    size_t capacity_ = 0;  ///< Текущая вместимость буфера.

    /**
     * @brief Перевыделяет память под новую вместимость и перемещает существующие элементы.
     * @param newCapacity Новая вместимость массива.
     */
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

    /** @brief Конструктор по умолчанию (создает пустой вектор). */
    MyVector() = default;

    /** @brief Конструктор копирования. */
    MyVector(const MyVector& other) : size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data_ = new T[capacity_];
            for (size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
    }

    /** @brief Оператор копирующего присваивания. */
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

    /** @brief Конструктор перемещения. */
    MyVector(MyVector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    /** @brief Оператор перемещающего присваивания. */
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

    /** @brief Деструктор, освобождающий выделенную память. */
    ~MyVector() {
        delete[] data_;
    }

    /**
     * @brief Добавляет элемент в конец массива.
     * @param value Значение для добавления.
     */
    void push_back(const T& value) {
        if (size_ == capacity_) {
            reallocate(capacity_ == 0 ? 4 : capacity_ * 2);
        }
        data_[size_++] = value;
    }

    /** @brief Удаляет последний элемент массива, если он не пуст. */
    void pop_back() {
        if (size_ > 0) {
            --size_;
        }
    }

    /**
     * @brief Удаляет элемент по итератору со сдвигом последующих элементов.
     * @param pos Итератор на удаляемый элемент.
     * @return Итератор на элемент, следующий за удаленным.
     * @throws std::out_of_range Если итератор выходит за границы [begin(), end()).
     */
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

    /**
     * @brief Удаляет элемент по индексу.
     * @param index Индекс удаляемого элемента.
     * @throws std::out_of_range Если index >= size().
     */
    void removeAt(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range in MyVector::removeAt");
        }
        erase(begin() + index);
    }

    /**
     * @brief Возвращает ссылку на элемент с проверкой границ.
     * @param index Индекс элемента.
     * @throws std::out_of_range Если index >= size().
     */
    T& get(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range in MyVector::get");
        }
        return data_[index];
    }

    /**
     * @brief Возвращает константную ссылку на элемент с проверкой границ.
     * @param index Индекс элемента.
     * @throws std::out_of_range Если index >= size().
     */
    const T& get(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range in MyVector::get");
        }
        return data_[index];
    }

    /** @brief Оператор доступа по индексу без проверки границ. */
    T& operator[](size_t index) { return data_[index]; }

    /** @brief Константный оператор доступа по индексу без проверки границ. */
    const T& operator[](size_t index) const { return data_[index]; }

    /**
     * @brief Ищет первое вхождение элемента в массиве.
     * @param value Искомое значение.
     * @return Индекс элемента или -1, если элемент не найден.
     */
    int find(const T& value) const {
        for (size_t i = 0; i < size_; ++i) {
            if (data_[i] == value) return static_cast<int>(i);
        }
        return -1;
    }

    /** @brief Проверяет, пуст ли массив. */
    [[nodiscard]] bool isEmpty() const { return size_ == 0; }

    /** @brief Проверяет, пуст ли массив (совместимость со STL). */
    [[nodiscard]] bool empty() const { return size_ == 0; }

    /** @brief Возвращает текущее количество элементов. */
    [[nodiscard]] size_t size() const { return size_; }

    /** @brief Очищает массив без освобождения выделенной памяти. */
    void clear() { size_ = 0; }

    /** @brief Возвращает итератор на начало массива. */
    iterator begin() { return data_; }

    /** @brief Возвращает итератор на конец массива. */
    iterator end() { return data_ + size_; }

    /** @brief Возвращает константный итератор на начало массива. */
    const_iterator begin() const { return data_; }

    /** @brief Возвращает константный итератор на конец массива. */
    const_iterator end() const { return data_ + size_; }
};

#endif // CALENDAR_CORE_MYVECTOR_HPP
