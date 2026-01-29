#include "RequirementException.hpp"

namespace hrsk::graphics {
    RequirementException::RequirementException(const char *message) : message_(message) {
    }

    const char *RequirementException::what() const noexcept {
        return message_.c_str();
    }
} // hrsk::graphics