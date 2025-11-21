#include "dyn_arr.h"
#include <iostream>

int main() {
  DynamicArray arr;
  arr.push_back(4);
  arr.push_back(34);
  arr.push_back(22);
  arr.push_back(1);
  arr.printData();
  
  arr.push_front(12);
  arr.front();
  arr.back();
  arr.insert(5, 123);
  arr.delet(1);
  arr.decrease_capacity(200);


  arr.printData();
  return 0;
}
