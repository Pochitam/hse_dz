#include "dyn_arr.h"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>

DynamicArray::DynamicArray() {
  this->capacity = 8;
  this->data = new float[this->capacity];
}

DynamicArray::DynamicArray(std::int64_t capacity) {
  // check if user is dumb
  if (capacity < 1) {
    throw std::invalid_argument("stupid user"); // https://en.cppreference.com/w/cpp/error/exception.html
    // std::exception like an animal
    // std::invalid_argument like a dog (heir of animal)
  }
  this->capacity = capacity;
  this->data = new float[this->capacity];
}

DynamicArray::DynamicArray(DynamicArray& other) {
  this->size = other.size;
  this->capacity = other.capacity;
  this->data = new float[this->capacity]; // (*this).data

  for (int i = 0; i <= size; ++i) {
    this->data[i] = other.data[i];
  }
}

DynamicArray::~DynamicArray() {
  // deallocate if allocated
  if (this->data) {
    delete[] this->data;
  }
}

void DynamicArray::push_back(float x) {
  // reallocate memory
  // increase capacity
  // copy data
  // dealloc old
  // assign new to old
  if (size + 1 >= capacity) {
    std::int64_t newCapacity = capacity * 2;
    float* tempArray = new float[newCapacity];
    for (int i = 0; i < capacity; ++i) {
      tempArray[i] = data[i];
    }
    delete[] data;
    data = tempArray;
    capacity = newCapacity;
  }
  data[++size] = x;
  // data[size + 1] = x;
  // ++size;
}

void DynamicArray::push_front(float x){
  if (size+1 >= capacity){
    std::int64_t newCapacity = capacity*2;
    float* tempArray = new float[newCapacity];
    tempArray[0] = x;
    for (int i=1; i<=capacity; ++i){
      tempArray[i] = data[i-1];
    }
    delete[] data;
    data = tempArray;
    capacity = newCapacity;
  }
  else{
    float* tempArray = new float[capacity];
    for(int i=1; i<=size+1; ++i){
      tempArray[i] = data[i-1];
    }
    tempArray[0] = x;
    delete[] data;
    data = tempArray;
  }
  ++size;
}

float DynamicArray::add(std::int64_t idx1, std::int64_t idx2) {
  if (idx1 > size || idx2 > size || idx1 < 0 || idx2 < 0) {
    throw std::invalid_argument("idx1 or idx2 out of range");
  }
  return data[idx1] + data[idx2];
}

float DynamicArray::max() {
  if (isEmpty()) {
    throw std::invalid_argument("Empty array");
  }
  float currentMax = -1e+38; // -1 * 10^38
  // float currentMax = std::numeric_limits<float>::lowest();
  for (int i = 0; i <= size; ++i) {
    if (data[i] >= currentMax) {
      currentMax = data[i];
    }
  }
  return currentMax;
}

float DynamicArray::min() {
  if (isEmpty()) {
    throw std::invalid_argument("Empty array");
  }
  float currentMin = 1e+38; // -1 * 10^38
  // float currentMin = std::numeric_limits<float>::max();
  for (int i = 0; i <= size; ++i) {
    if (data[i] <= currentMin) {
      currentMin = data[i];
    }
  }
  return currentMin;
}

void DynamicArray::clear() {
  if (this->data) {
    delete[] this->data;
    this->data = nullptr;
  }
  size = -1;
  capacity = 8;
}

void DynamicArray::reinitialize() {
  clear();
  data = new float[capacity](); // init with zeros
}

void DynamicArray::printData() {
  if (isEmpty()) {
    return;
  }
  for (int i = 0; i <= size; ++i) {
    std::cout << data[i] << " ";
  }
  std::cout << std::endl;
}

float DynamicArray::front(){
  return data[0];
}

float DynamicArray::back(){
  return data[size];
}

void DynamicArray::insert(std::int64_t ind, float val){
  if (ind>size+1 || ind<0){
    throw std::invalid_argument("index out of range");
  }
  else if (size+1>=capacity){
    std::int64_t newCapacity = capacity*2;
    float* tempArray = new float[newCapacity];
    for(int i=0; i<size; ++i){
      if (i==ind){ tempArray[i] = val;}
      else if (i>ind){ 
        tempArray[i] = data[i-1];
      }
      else{ tempArray[i] = data[i];}
    }
    delete[] data;
    data = tempArray;
    capacity = newCapacity;
  }
  else{
    for (int i=size+1; i>ind; --i){
      data[i] = data[i-1];
    }
    data[ind] = val;
  }
  ++size;
}

void DynamicArray::delet(std::int64_t ind){
  if (ind>size || ind<0){
    throw std::invalid_argument("index out of range");
  }
  for (int i=ind; i<=size; ++i){
    data[i] = data[i+1];
  } 
  --size;
}

void DynamicArray::erase_after(std::int64_t ind){
  if (ind>size || ind<0){
    throw std::invalid_argument("index out of range");
  }
  float* tempArray = new float[capacity];
  for (int i=0; i<=ind; ++i){
    tempArray[i] = data[i];
  }
  size = ind;
  delete[] data;
  data = tempArray;
}

void DynamicArray::increase_capacity(std::int64_t newCap){
  if (newCap<=capacity){
    throw std::invalid_argument("new capacity less than old capacity or matches");
  }  
  capacity = newCap;
  float* tempArray = new float[capacity];
  for (int i=0; i<=size; ++i){
    tempArray[i] = data[i];
  }
  delete[] data;
  data = tempArray;
}

void DynamicArray::decrease_capacity(std::int64_t newCap){
  capacity = newCap;
  float* tempArray = new float[capacity];
  if (size>newCap){
    size = newCap-1;
  }
  for (int i=0; i<=size; ++i){
    tempArray[i] = data[i];
  }
  delete[] data;
  data = tempArray;
}

float DynamicArray::operator[](std::int64_t idx) {
  if (isEmpty() || idx < 0 || idx > size) {
    throw std::invalid_argument("Out of range");
  }
  // return data[size - idx]; // Arabic operator[]
  return data[idx];     // European operator[]
}

float DynamicArray::operator()() {
  if (isEmpty()) {
    return 0;
  }
  float sum = 0;
  for (int i = 0; i <= size; ++i) {
    sum += data[i];
  }
  return sum;
}

