#include "list.hpp"
#include <iostream>

int main() {
    sjtu::list<int> myList, otherList;
    int ans = 0;

    std::cout << "Test 1: pop_back on empty list\n";
    try{ myList.pop_back(); } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    std::cout << "Test 2: pop_front on empty list\n";
    try{ myList.pop_front(); } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    std::cout << "Test 3: front on empty list\n";
    try{ myList.front(); } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    std::cout << "Test 4: back on empty list\n";
    try{ myList.back(); } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    sjtu::list<int>::iterator it = myList.end(), oit = otherList.end();

    std::cout << "Test 5: *it where it=end()\n";
    try{ *it; } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    std::cout << "Test 6: it-- \n";
    try{ it--; } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    std::cout << "Test 7: it++ \n";
    try{ it++; } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    std::cout << "Test 8: erase(it)\n";
    try{ myList.erase(it); } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    std::cout << "Test 9: insert(oit, 0)\n";
    try{ myList.insert(oit, 0); } catch (...) { ans++; std::cout << "  Exception caught\n"; }

    std::cout << "\nTotal exceptions caught: " << ans << " (expected: 9)\n";
    return 0;
}
