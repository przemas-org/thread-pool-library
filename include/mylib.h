#pragma once

#include <vector>
#include <string>


#ifdef _WIN32
  #define MYLIB_EXPORT __declspec(dllexport)
#else
  #define MYLIB_EXPORT
#endif

MYLIB_EXPORT void mylib();
MYLIB_EXPORT void mylib_print_vector(const std::vector<std::string> &strings);
