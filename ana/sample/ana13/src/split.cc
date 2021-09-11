#include "split.h"
#include <iostream>
#include <string>
#include <vector>
 
std::vector<std::string> split(std::string str, char del) {
  int first = 0;
  int last = str.find_first_of(del);
 
  std::vector<std::string> result;

  if (last == (int)std::string::npos) {
    result.push_back(str);
    return result;
  }

  while (first < (int)str.size()) {
    std::string subStr(str, first, last - first);
 
    result.push_back(subStr);
 
    first = last + 1;
    last = str.find_first_of(del, first);
 
    if (last == (int)std::string::npos) {
      last = str.size();
    }
  }
 
  return result;
}
