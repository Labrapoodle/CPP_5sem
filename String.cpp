#include "String.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>

String::~String() { delete[] str_; }

String::String() {
    length_ = 0;
    str_ = new char[1];
    *str_ = '\0';
}

String::String(const char* s) : length_(std::strlen(s)) {
    str_ = new char[length_ + 1];
    std::copy(s, s + length_ + 1, str_);
}

String::String(const String& s) {
    length_ = s.size();
    str_ = new char[length_ + 1];
    std::copy(s.c_str(), s.c_str() + length_ + 1, str_);
}

String::String(String&& s) noexcept {
    length_ = s.size();
    str_ = s.str_;

    s.length_ = 0;
    s.str_ = nullptr;
}

String& String::operator=(const String& s) {
    if (this == &s) return *this;

    char* new_str = new char[s.length_ + 1];
    std::copy(s.c_str(), s.c_str() + s.length_ + 1, new_str);

    delete[] str_;
    str_ = new_str;
    length_ = s.length_;

    return *this;
}

String& String::operator=(String&& s) noexcept {
    if (this == &s) return *this;

    delete[] str_;
    str_ = s.str_;
    length_ = s.length_;

    s.length_ = 0;
    s.str_ = nullptr;
    return *this;
}

char& String::at(std::size_t idx) {
    if (idx >= length_) throw std::out_of_range("Out of range");
    return str_[idx];
}

const char& String::at(std::size_t idx) const {
    if (idx >= length_) throw std::out_of_range("Out of range");
    return str_[idx];
}
