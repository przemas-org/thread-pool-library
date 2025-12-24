#include "mylib.h"
#include <vector>
#include <string>

int main() {
    mylib();

    std::vector<std::string> vec;
    vec.push_back("test_package");

    mylib_print_vector(vec);
}
