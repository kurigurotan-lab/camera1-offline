/*
Author: Hideaki Katagiri 22/3/2021

Encapsulate gI::FiberCamera1 routines.

*/

#include <iostream>
#include <vector>

#include "TH2D.h"

#include "gIfiber_camera1.h"
#include "Rtypes.h"

void gI::FiberCamera1::SetBranch(TTree *tree){
  fTree=tree; 
  //// set branches            
  fPe = 0;
  fTree->SetBranchAddress("pe",&fPe);
}

void gI::FiberCamera1::ChannelToIxIy(Int_t ch, Int_t &ix, Int_t &iy) {
  static const Int_t channel_ix[64] = {
  0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0
  }; 
  static const Int_t channel_iy[64] = {
    0,0,0,0,0,0,0,0,
      0,0,0,0,0,0,0,0,
      0,0,0,0,0,0,0,0,
      0,0,0,0,0,0,0,0,
      
      0,0,0,0,0,0,0,0,
      0,0,0,0,0,0,0,0,
      0,0,0,0,0,0,0,0,
      0,0,0,0,0,0,0,0
  };
  ix = channel_ix[ch];
  iy = channel_iy[ch];
}

void gI::FiberCamera1::CreateRawImage(TH2D *himage_x,TH2D *himage_y,TString name_prefix){

  himage_x=new TH2D(name_prefix+"_x",name_prefix+"_x",4,-0.5,3.5,8,-0.5,7.5);
  himage_y=new TH2D(name_prefix+"_y",name_prefix+"_y",4,-0.5,3.5,8,-0.5,7.5);
  for (Int_t ich=0;ich < 64 ; ich++) {
    Int_t ix,iy;    
    ChannelToIxIy(ich,ix,iy);
    Double_t x=(Double_t) ix;
    Double_t y=(Double_t) iy;
    if (IsX(ich)) himage_x->Fill(x,y,fPe->at(ich));
    if (IsY(ich)) himage_y->Fill(x,y,fPe->at(ich));
  }
}
