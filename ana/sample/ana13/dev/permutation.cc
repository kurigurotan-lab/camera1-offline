#include <iostream>
#include <vector>
#include "../gImath.h"

// (icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1/ana4/dev % g++ -std=c++11 `root-config --cflags --glibs`  -c permutation.cc

// g++ -o permutation permutation.o ../gImath.o `root-config --cflags --glibs` 

int main() {
  gI::Math::ForeachPermutation(
			       4, 2, [](std::vector<int> indexes) { std::cout << indexes[0] << ',' << indexes[1] << std::endl; });

  std::cout << std::endl;

  gI::Math::ForeachPermutation(
			       4, [](std::vector<int> indexes) 
			       {
				 std::cout << indexes[0] << ',' << indexes[1] << "," << indexes[2] << ',' << indexes[3] << std::endl; });

}
