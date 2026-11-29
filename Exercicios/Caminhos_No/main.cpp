#include <iostream>
#include <string>
#include "Tree.h"
using namespace std;

int main() {
    std::string serial;
    std::getline(std::cin, serial);
    int value;
    std::cin >> value;

    Tree tree(serial);
    std::cout << tree.find_path(value) << std::endl;
    return 0;
}