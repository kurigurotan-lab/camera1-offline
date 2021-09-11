#ifndef SPLIT_H
#define SPLIT_H

/*
  Feb 8, 2019
  Author: just copied from somewhere https://www.sejuku.net/blog/49378
  modified by Katagiri (bug fixed)

  You can use, for example,

  int main() {
    std::string str = "samurai,engineer,programmer,se";
    char del = ',';
 
    for (const auto subStr : split(str, del)) {
        std::cout << subStr << '\n';
    }
 
    return 0;
}
  [katagiri@heag05 katagiri_offline]$ g++ test_split.cc -std=c++1y -o test_split.o split.o
  -std=c++1y option is for gcc 4.8-4.9
 */

#include <string>
#include <vector>

std::vector<std::string> split(std::string str, char del);

#endif
