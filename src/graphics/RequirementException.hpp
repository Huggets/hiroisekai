#pragma once
#include <exception>
#include <string>

namespace hrsk::graphics {
    class RequirementException : public std::exception {
    public:
        explicit RequirementException(const char *message);

        [[nodiscard]] const char *what() const noexcept override;

    private:
        std::string message_;
    };
} // hrsk::graphics
