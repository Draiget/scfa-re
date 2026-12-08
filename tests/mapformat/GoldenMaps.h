// Where the golden map files are. The .fmap files are not in git: CTest's `mapformat_golden_maps` fixture writes them
// with tools/mapformat/make_golden.py and names the folder in MAPFORMAT_GOLDEN_DIR. The expected text (.dump.txt,
// .simhash, scatter_expected.txt) stays in tests/mapformat/golden/, relative to the working directory.
#pragma once

#include <cstdlib>
#include <string>

inline std::string GoldenMapPath(
  const std::string& file
)
{
  const char* const dir = std::getenv("MAPFORMAT_GOLDEN_DIR");
  return (dir != nullptr && dir[0] != '\0' ? std::string(dir) : std::string("golden")) + "/" + file;
}
