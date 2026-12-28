#include <map>
#include <vector>
#include <string>
#include "./types.hpp"

// Append a word to the vertex list as line segments.
// Each letter is on a 2x4 grid; every 4 digits = one segment (x1 y1 x2 y2).
Label add_label(std::vector<float>& v, const std::string& word) {
  static const std::map<char, std::string> font = {
      {'C', "240404000020"}, {'D', "000404141423232121101000"},
      {'E', "0004042402120020"}, {'H', "000420240222"},
      {'I', "042414100020"}, {'L', "04000020"},
      {'M', "0004041212242420"}, {'N', "000404202024"},
      {'O', "0004042424202000"}, {'R', "00040424242222021220"},
      {'S', "24040402022222202000"}, {'U', "040000202024"}
  };

  // Align letters.
  float width = word.size() * 3.0f - 1.0f;
  int first = static_cast<int>(v.size() / 2);
  float left = -width / 2;
  for (char c : word) {
      const std::string& g = font.at(c);
      for (std::size_t i = 0; i < g.size(); i += 2) {
          v.push_back(left + (g[i] - '0'));
          v.push_back(g[i + 1] - '0');
      }
      left += 3.0f;
  }

  return {
    first,
    static_cast<int>(v.size() / 2) - first,
    width
  };
}
