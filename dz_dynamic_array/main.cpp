#include "dyn_arr.h"
#include <iostream>

int main() {
  DynamicArray arr;
  arr.push_back(3);
  arr.push_back(4);
  arr.push_back(5);
  arr.printData();
  std::cout << arr.min() << std::endl;
  std::cout << arr.max() << std::endl;
  std::cout << arr.add(0, 2) << std::endl;
  arr.push_front(12);
  arr.printData();
  arr.decrease_capacity(2);
  arr.printData();
  std::cout << arr[0] << std::endl;
  std::cout << arr.back() << std::endl;
  return 0;
}
