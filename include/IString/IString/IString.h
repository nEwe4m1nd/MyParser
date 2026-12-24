#pragma once
#include <cstddef>
#include <iostream>

class IString {
private:
    using size_type = decltype(sizeof(0));
    char* data = nullptr;
    size_type sz = 0;

public:
    using size_type = decltype(sizeof(0));
    IString() noexcept = default;
    IString(size_type size, char ch);
    IString(const char* c_str);
    IString(const IString& other);
    IString(IString&& other) noexcept;

    ~IString() noexcept;

    IString& operator=(const IString& other);
    IString& operator=(IString&& other) noexcept;

    void swap(IString& other) noexcept;
    const char* c_str() const noexcept { return data ? data : ""; }
    size_type length() const noexcept { return sz; }
    bool empty() const noexcept { return sz == 0; }

    char& operator[](size_type index) noexcept { return data[index]; }
    const char& operator[](size_type index) const noexcept { return data[index]; }

    void append(const IString& other);
    IString substr(size_type start, size_type count) const;

    IString& operator+=(const IString& other);
    IString operator+(const IString& other) const;

    bool operator==(const IString& other) const noexcept;
    bool operator!=(const IString& other) const noexcept;
    bool operator<(const IString& other) const noexcept;
    bool operator>(const IString& other) const noexcept;
    bool operator<=(const IString& other) const noexcept;
    bool operator>=(const IString& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const IString& str);
    friend std::istream& operator>>(std::istream& is, IString& str);
};
