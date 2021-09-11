#include <iostream>
#include <numeric>
#include <vector>

int main(){

  int org_data[] = {2,1,0,6};      // 元データ
  std::vector<int> data(org_data, org_data + 4); 
  std::vector<int> data2 = data;

  std::cout << "Comp1(bool) " << (data2 == data) << std::endl;

  std::vector<int> data3;
  data3.assign(&data[0],&data[2]);
  for (int i=0;i<data3.size();i++)
    std::cout << data3[i] << " "  ;
}
