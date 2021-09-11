#ifndef gI_EASIROC_Included
#define gI_EASIROC_Included

/*
 EASIROC.h
 author: H. Katagiri (Ibaraki Univ.)
 originally provided by Open-It. Perhaps Kimijima-kun (Ibaraki, graduated in 2019) modified them slightly.
 Ver.: 1.0 (Sep 4, 2021)

 constants and functions to manipulate low level data from EASIROC
 data is assumed to contain expected information when using functions to get information. data is obtained word by word by getOneWord function. So you have to know the data structure which is described in EASIROC users manual, for example.

http://openit.kek.jp/project/MPPC-Readout-Module/public/
Perhaps Nakamura-san of KEK now maintains EASIROC.

 You can use the short names by using "using namespace gI::EASIROC;" in your code.
                                                                               
References:                                                                     - EASIROC specifications (Open-IT; password required) https://openit.kek.jp/project/mppc-readout-sitcp/member/muo4in    

*/

#include<iostream>
#include<fstream>
#include<cstdlib>
#include<vector>

#include "Rtypes.h"

namespace gI {
  namespace EASIROC {

    const Int_t MaxChannelPerChip=32;
    const Int_t MaxChip=2;
    const Int_t MaxChannel=MaxChannelPerChip*MaxChip;

    Bool_t ReadADC(std::ifstream &ifs,std::vector<Double_t> &adc);
    // low level accessories
    void GetOneWord(std::ifstream &ifs, int &data);
    Int_t Channel(int &data, int chip);
    Int_t ADC(int &data);
    Int_t ChipID(int &data);
  }
}
#endif
