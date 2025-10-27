#pragma once

#include <stdexcept>
#include <iostream>

template<typename  T>
class Vector {
public:
    Vector() = default;

    explicit Vector(size_t count) : size_(count), data(static_cast<T*>(::operator new(count * sizeof(T)))){

        for (size_t i = 0; i < count; i++) {
            std::construct_at(&data[i]);
        }

    };

    Vector(const Vector& other) : data(nullptr), size_(other.size_) {

        if (size_ > 0) {
            data = static_cast<T*>(::operator new(size_ * sizeof(T)));

            size_t i = 0;
            try {
                for (;i < size_; ++i) {
                    std::construct_at(&data[i], other.data[i]);
                }
            }
            catch (...) {
                for (size_t j = 0; j < i; ++j) {
                    std::destroy_at(&data[j]);
                }
                ::operator delete(data);

                throw;
            }
        }

    };
    Vector(Vector&& other) noexcept {
        this->data = other.data;
        this->size_ = other.size_;
        other.size_ = 0;
        other.data = nullptr;
    };

    ~Vector() {
        if (data != nullptr) {
            for (size_t i = 0; i < size_; ++i) std::destroy_at(&data[i]);
            ::operator delete(data);
            data = nullptr;
            size_ = 0;
        }

    };

    Vector& operator=(const Vector& other) {
        if (this == &other) {
            return *this;
        }

        // Уничтожаем старые элементы
        for (size_t i = 0; i < size_; ++i) {
            std::destroy_at(&data[i]);
        }
        ::operator delete(data);

        size_ = other.size_;
        data = nullptr;

        if (size_ > 0) {
            data = static_cast<T*>(::operator new(size_ * sizeof(T)));
            for (size_t i = 0; i < size_; ++i) {
                std::construct_at(&data[i], other.data[i]);
            }
        }

        return *this;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this ==&other) return *this;

        data = other.data;
        size_ = other.size_;
        other.size_ = 0;
        other.data = nullptr;

        return *this;
    };

    size_t size() const noexcept {
        return size_;
    };

    T& at(size_t index) {
        if (index >= size_) throw std::out_of_range("");
        return data[index];
    };

    void push_back(const T& value) {
        size_t new_size = size_+1;
        T* new_data = static_cast<T*>(::operator new(sizeof(T)*new_size));

        for (size_t i = 0; i < size_; ++i) {
            std::construct_at(&new_data[i], std::move_if_noexcept(data[i]));
        }
        std::construct_at(&new_data[size_], value);

        for (size_t i = 0; i < size_; ++i) {
            std::destroy_at(&data[i]);
        }
        ::operator delete(data);

        data = new_data;
        size_ = new_size;
    }

    T& operator[](size_t index) {return data[index];}
    const T& operator[](size_t index) const {return data[index];}

    Vector(std::initializer_list<T> init) : size_(init.size()), data(static_cast<T*>(::operator new(init.size() * sizeof(T)))) {
        size_t i = 0;
        for (const auto& el : init) {
            std::construct_at(&data[i], el);
            i++;
        }
    }

private:
    T* data = nullptr;
    size_t size_ = 0;
};