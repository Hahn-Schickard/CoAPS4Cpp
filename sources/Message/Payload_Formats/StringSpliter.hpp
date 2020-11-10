#ifndef __UTILITY_STRING_SPLITER_HPP
#define __UTILITY_STRING_SPLITER_HPP

#include <sstream>
#include <string>
#include <vector>

namespace utility {
/**
 * @brief Splits a given string into substrings by a given delimiter without
 * modifying the original string.
 *
 * @param s - input string
 * @param delimiter - character that marks the splitting point
 * @return std::std::vector<std::string>
 */
std::vector<std::string> split(const std::string &s, char delimiter) {
  std::vector<std::string> tokens;
  std::string token;
  std::istringstream tokenStream(s);
  while (getline(tokenStream, token, delimiter)) {
    tokens.push_back(token);
  }
  return tokens;
}
} // namespace utility

#endif //__UTILITY_STRING_SPLITER_HPP