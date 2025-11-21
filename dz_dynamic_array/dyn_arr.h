#ifndef DYN_ARR_H
#define DYN_ARR_H

#include <cstdint>

class DynamicArray {
private:
  float* data;
  std::int64_t size = -1;
  std::int64_t capacity;

  bool isEmpty() {
    return size == -1;
  }

public:
  DynamicArray();
  DynamicArray(std::int64_t capacity);
  DynamicArray(DynamicArray& other);
  ~DynamicArray();

  void push_back(float x);
  float add(std::int64_t idx1, std::int64_t idx2);
  float max();
  float min();
  void clear();
  void reinitialize();
  void printData();
  void push_front(float x);
  float front();
  float back();
  void insert(std::int64_t ind, float val);
  void delet(std::int64_t ind);
  void erase_after(std::int64_t ind);
  void increase_capacity(std::int64_t newCap);
  void decrease_capacity(std::int64_t newCap);

  float operator[](std::int64_t ind);
  float operator()();
};

#endif
