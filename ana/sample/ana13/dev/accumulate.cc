#include <iostream>
#include <numeric>
#include <vector>

int main(){

  //  double org[]={3.} ;  
  //std::vector<double> prob_i(org, org + 1); 
  std::vector<double> prob_i(2);
  prob_i[0]=0.3;
  prob_i[1]=0.5;

  std::cout << "size = " << prob_i.size() << std::endl;

  int org_data[] = {2,1,0};      // 元データ
  std::vector<int> data(org_data, org_data + 3); 

  std::cout << std::accumulate(prob_i.begin(), prob_i.end(), 1, std::multiplies<double>()) << std::endl;   

  std::cout << std::accumulate(prob_i.begin(), prob_i.end(), 0.) << std::endl;   

}
