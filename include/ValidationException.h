#ifndef VALIDATION_EXCEPTION_H
#define VALIDATION_EXCEPTION_H

#include<stdexcept>

class ValidationException : public std::runtime_error {
public:
    ValidationException(
        const std::string& message
    ) : std::runtime_error(message) {

    }
};

#endif