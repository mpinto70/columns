#include "utiltest.h"

namespace mck {

std::string create_message(std::source_location local) {
    return std::string(local.file_name()) + "(" + std::to_string(local.line()) + ")";
}
} // namespace mck
