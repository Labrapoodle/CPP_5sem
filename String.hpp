#pragma once
#include <cstddef>

class String {
public:
    String();
    String(const char* s);
    ~String();

    String(const String& s);
    String(String&& s) noexcept;

    String& operator=(const String& s);
    String& operator=(String&& s) noexcept;

    const char* c_str() const { return str_ ? str_ : ""; }
    char& at(std::size_t idx);
    const char& at(std::size_t idx) const;
    std::size_t size() const { return length_; }

private:
    char* str_ = nullptr;
    std::size_t length_ = 0;
};