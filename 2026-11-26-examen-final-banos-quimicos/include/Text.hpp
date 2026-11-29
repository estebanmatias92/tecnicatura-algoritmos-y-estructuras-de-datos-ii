#pragma once

#include <string>
#include <vector>

namespace qbgotec {

std::string trim(const std::string& text);
std::vector<std::string> split(const std::string& text, char delimiter);

}  // namespace qbgotec
