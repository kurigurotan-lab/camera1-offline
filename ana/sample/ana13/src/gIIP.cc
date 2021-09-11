/*
Author: Hideaki Katagiri 03/01/2021
Modified 15/01/2021

gIIP
Encapsulate gI::IP routines.

*/

#include <iostream>
#include "gIIP.h"

#include "Rtypes.h"

/* 
   Unit of energy : MeV
   Angle : degree for arguments
   Length : cm (not the same as Geant4 (mm))
*/

#include <iterator>

void gI::IP::SetIP(const IP &ip){ 
  Clear();
  fNint = ip.Nint();
  std::copy(ip.GetPos()->begin(), ip.GetPos()->end(), std::back_inserter(fXint));
  std::copy(ip.GetEdep()->begin(), ip.GetEdep()->end(), std::back_inserter(fEdep));
}

Bool_t gI::IP::IsWithinRange(Int_t index){ 
  if  ( index >= 0 && index < Nint() ) 
    return true;
  else {
    std::cout << "Warning in InWithinRange in gIIP.cc: the argument index "
	      << index << "is out of range [0,"
	      << Nint()-1 << "]" << std::endl;
    return false;
  }
}

