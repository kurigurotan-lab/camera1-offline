/*
Author: Hideaki Katagiri 
Last update: 14/10/2021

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

void gI::FiberCamera1::ChannelToIxIz(Int_t ch, Int_t &ix, Int_t &iz) {
  static const Int_t channel_ix[64] = { // NChannel cannot be used
    // X
    1,0,0,1,1,0,0,1,
    2,3,3,2,2,3,3,2,
    5,4,4,5,5,4,4,5,
    6,7,7,6,6,7,7,6,
    // Y
    2,3,3,2,2,3,3,2,
    1,0,0,1,1,0,0,1,
    6,7,7,6,6,7,7,6,
    5,4,4,5,5,4,4,5
  }; 
  static const Int_t channel_iz[64] = {
    // X
    7,7,5,5,3,3,1,1,
    7,7,5,5,3,3,1,1,
    7,7,5,5,3,3,1,1,
    7,7,5,5,3,3,1,1,
    // Y
    6,6,4,4,2,2,0,0,
    6,6,4,4,2,2,0,0,
    6,6,4,4,2,2,0,0,
    6,6,4,4,2,2,0,0
  };
  ix = channel_ix[ch];
  iz = channel_iz[ch];
}

Int_t gI::FiberCamera1::NHitChannel(TString opt_xy){
  Int_t n=0;
  for (Int_t ich=0;ich<NChannel();ich++) {
    if ( (opt_xy == "X") && !IsX(ich) ) continue;
    if ( (opt_xy == "Y") && !IsY(ich) ) continue;    
    if (IsHitChannel(ich)) n++; // Bool_t
  }
  return n;
}

Double_t gI::FiberCamera1::SumPe(TString opt, TString opt_xy){
  Double_t sumpe=0.;
  for (Int_t ich=0;ich<NChannel();ich++) {
    if ( (opt == "HitOnly") && !IsHitChannel(ich)) continue;
    if ( (opt_xy == "X") && !IsX(ich) ) continue;
    if ( (opt_xy == "Y") && !IsY(ich) ) continue;
    sumpe += fPe->at(ich);
  }
  return sumpe;
}

void gI::FiberCamera1::CreateRawImage(TH2D *himage_x,TH2D *himage_y,TString name_prefix, TString opt){
  himage_x=new TH2D(name_prefix+"_x",name_prefix+"_x",8,-0.5,7.5,8,-0.5,7.5);
  himage_y=new TH2D(name_prefix+"_y",name_prefix+"_y",8,-0.5,7.5,8,-0.5,7.5);
  for (Int_t ich=0;ich < NChannel() ; ich++) {
    if (! (opt=="HitOnly" && !IsHitChannel(ich))) {
      Int_t ix,iz;
      ChannelToIxIz(ich,ix,iz);
      Double_t x=(Double_t) ix;
      Double_t z=(Double_t) iz;
      if (IsX(ich)) himage_x->Fill(x,z,fPe->at(ich));
      if (IsY(ich)) himage_y->Fill(x,z,fPe->at(ich));
    }
  }
}

void gI::FiberCamera1::MakeHitChannel(Double_t threshold){
  fHitChannel.clear();
  for (Int_t ich=0;ich<NChannel();ich++)
    fHitChannel.push_back( fPe->at(ich) > threshold) ;
  fIsMakeHitChannel=kTRUE;
}
