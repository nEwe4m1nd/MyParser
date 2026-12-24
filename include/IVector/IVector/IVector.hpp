#ifndef IVECTOR_H
#define IVECTOR_H

template <typename T>
class IVector {
public:
    using size_type = decltype(sizeof(0));
    using iterator = T*;
    using const_iterator = const T*;

private:
    T* data_;
    size_type size_;
    size_type capacity_;

public:
    IVector() noexcept : data_(nullptr), size_(0), capacity_(0) {}

    explicit IVector(size_type new_sz) : data_(nullptr), size_(new_sz), capacity_(0) {
        if (new_sz > 0) {
            capacity_ = size_ + 16;
            data_ = new T[capacity_];
        }
    }

    ~IVector() noexcept { delete[] data_; }

    IVector(const IVector&) = delete;
    IVector(IVector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    IVector& operator=(const IVector&) = delete;
    IVector& operator=(IVector&& other) noexcept {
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

    void push_back(const T& value) {
        if (size_ == capacity_) grow();
        data_[size_++] = value;
    }

    T& operator[](size_type i) noexcept { return data_[i]; }
    const T& operator[](size_type i) const noexcept { return data_[i]; }

    size_type size() const noexcept { return size_; }

    iterator begin() noexcept { return data_; }
    iterator end() noexcept { return data_ + size_; }

    const_iterator begin() const noexcept { return data_; }
    const_iterator end() const noexcept { return data_ + size_; }

    void swap(IVector& other) noexcept {
        T* tmp_data = data_;
        size_type tmp_size = size_;
        size_type tmp_cap = capacity_;

        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_ = tmp_data;
        other.size_ = tmp_size;
        other.capacity_ = tmp_cap;
    }

private:

    void grow() {
        size_type newCap = (capacity_ == 0) ? 16 : capacity_ * 2;
        T* nd = new T[newCap];
        for (size_type i = 0; i < size_; i++) { nd[i] = data_[i]; }
        delete[] data_;
        data_ = nd;
        capacity_ = newCap;
    }

};

#endif
