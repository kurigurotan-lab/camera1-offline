
// g++ erase_vec.cc -std=c++11 

#include <iostream>
#include <numeric>
#include <vector>
#include <algorithm>

int main(){

  int org_data[] = {2,1,0,6,2,6};      // 元データ
  std::vector<int> data(org_data, org_data + 6); 

  while (1){
    std::vector<int>::iterator it = std::find_if(data.begin(),data.end(),[](int x) {return x==2;});
    if 	(it == data.end()) break;
    data.erase(it);
  }
  for (int i=0;i<data.size();i++)
    std::cout << data[i] << " "  ;
  std::cout << std::endl;

  //
  double edeps[] = {2.,1.,12.,13.,9.,5.};      // 元データ
  std::vector<double> fPixelEdep(edeps, edeps + 6); 
  int ids[] = {5,4,3,100,99,1};      // 元データ
  std::vector<int> fHitPixelID(ids, ids + 6); 

  while (true) {
    double hit_threshold=10.;
    std::vector<double>::iterator it =
      std::find_if(fPixelEdep.begin(),fPixelEdep.end(),
                   [hit_threshold](double edep){return edep < hit_threshold;} ); // fHitThreshold or IsAboveThreshold cannot be used directly for lambda      
    if  (it == fPixelEdep.end()) break;
    int index = it - fPixelEdep.begin();
    fPixelEdep.erase(it);
    fHitPixelID.erase(fHitPixelID.begin()+index);
  }

  for (int i=0;i<fHitPixelID.size();i++) {
    std::cout << "Hitpixel " << fHitPixelID[i]
	      << " Edep " << fPixelEdep[i]
	      << std::endl;
  }

}
