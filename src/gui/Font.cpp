#include "Font.h"

namespace gui {

Font::Font(std::string name, const unsigned char size) : name_(std::move(name)), size_(size) {}
} // namespace gui
