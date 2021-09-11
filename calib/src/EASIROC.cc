/* 
 EASIROC.cc
 author: H. Katagiri (Ibaraki Univ.)
 originally provided by Open-It
 Ver.: 1.0 (Sep 4, 2021) 
*/

#include "EASIROC.h"

#include<iostream>
#include<fstream>
#include<cstdlib>
#include<vector>

void gI::EASIROC::GetOneWord(std::ifstream &ifs, int &data){
  ifs.read((char*)&data, sizeof(int));
}

Int_t gI::EASIROC::Channel(int &data, int chip) {
  return ((data >> 16) & 0xff) + chip * MaxChannelPerChip; // () is needed                                               
}

Int_t gI::EASIROC::ADC(int &data){
  return data & 0xfff;
}

Int_t gI::EASIROC::ChipID(int &data){
  int chip_id = (data >> 24) & 0xff; // identification of chip and ADC/TDC                                               
  if(0x81 == chip_id) return 0;
  else if(0x60 == chip_id) return 1;
  else if(0xcc == chip_id) // Mar 18, 2021, there is no 0xcc data                                                        
    std::cout << "Unxepected error. This event includes TDC data?" << std::endl;
  else
    std::cout <<"Unexpected error. Identification of chip fails." << std::endl;

  exit(EXIT_FAILURE);
}


Bool_t gI::EASIROC::ReadADC(std::ifstream &ifs, std::vector<Double_t> &adc){
  adc.clear();
  int data; // 1 word = 32bits                                                                                          
  GetOneWord(ifs, data); // read header1, see EASIROC module user guide 2.5 
  if (! (unsigned int)data == 0xffffea0c) return kFALSE;  // 0xffffea0c is the magic word.
  // read header2                     
  GetOneWord(ifs, data);
  int NofWord = data & 0xffff; // number of words in this event              
  if (NofWord != MaxChannel) return kFALSE; // NofWord is 0 for final event 
  // read header3
  GetOneWord(ifs, data);
  //      int event_counter = (int)data;    
  //      std::cout << "Event counter is " << event_counter << std::endl; // not validated (Katagiri)
  // main data                  
  adc.resize(MaxChannel);
  for(int i = 0; i<NofWord; ++i){
    GetOneWord(ifs, data);
    int chip_id=ChipID(data);
    int ch = Channel(data, chip_id);
    adc[ch]=(Double_t)ADC(data);
  }
  return kTRUE;
}

