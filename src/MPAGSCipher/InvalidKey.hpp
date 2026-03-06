#ifndef MPAGSCIPHER_INVALIDKEY_HPP
#define MPAGSCIPHER_INVALIDKEY_HPP

#include <stdexcept>
#include <string>

class InvalidKey : public std::runtime_error
{
public:
    // Constructor takes a custom message describing the reason
    explicit InvalidKey(const std::string& message)
        : std::runtime_error("Invalid key: " + message) {}
};

#endif