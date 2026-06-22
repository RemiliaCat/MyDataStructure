#pragma once

#include <cstring>

class String {
private:
    char *raw_str = nullptr;
    size_t __length__ = 0;

public:
    String() : raw_str(new char[1]{'\0'}), __length__(0) {};

    String(const String &other) {
        __length__ = other.__length__;
        raw_str = new char[__length__ + 1];
        size_t offset = 0;
        std::strcpy(raw_str, other.raw_str);
    }

    ~String() { delete[] raw_str; }

    size_t length() const { return __length__; }

    size_t size() const { return __length__; }

    String &operator=(char *str) {
        if (str == nullptr) {
            delete[] raw_str;
            raw_str = new char[1]{'\0'};
            __length__ = 0;
            return *this;
        }

        size_t new_len = std::strlen(str);
        char *new_raw_str = new char[new_len + 1];
        std::strcpy(new_raw_str, str);
        delete[] raw_str;
        raw_str = new_raw_str;
        __length__ = new_len;
        return *this;
    }

    String &operator=(const String &other) {
        if (this == &other) {
            return *this;
        }
        return *this = other.raw_str;
    }

    char operator[](size_t index) { return raw_str[index]; }

    const char *c_str() { return raw_str; }

    bool empty() { return __length__ == 0; }
};
