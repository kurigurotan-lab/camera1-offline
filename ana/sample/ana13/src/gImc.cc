/*
Author: Hideaki Katagiri 08/04/2019
Modified 13/01/2021

gImc
Encapsulate gI::MC routines.

*/

#include <iostream>
#include "gImc.h"
#include "gImath.h"

#include "Rtypes.h"

using gI::Math::mm_to_cm ;
/* 
   Unit of energy : MeV
   Angle : degree for arguments
   Length : cm (not the same as Geant4 (mm))
*/

void gI::MC::SetBranch(TTree *tree){
  fMCtree=tree; // 
  //// set branches            
  tree->SetBranchAddress("edep",edepTotal);

  // scatterer
  ftrackPosX = 0;
  tree->SetBranchAddress("trackPosX",&ftrackPosX);
  ftrackPosY = 0;
  tree->SetBranchAddress("trackPosY",&ftrackPosY);
  ftrackPosZ = 0;
  tree->SetBranchAddress("trackPosZ",&ftrackPosZ);
  ftrackEdep = 0;
  tree->SetBranchAddress("trackEdep",&ftrackEdep);
  ftrackID = 0;
  tree->SetBranchAddress("trackID",&ftrackID);

  fcomptonScatPosX = 0; // required for vector for some reason. If not, segmentation fault is invoked while running.
  tree->SetBranchAddress("vertexComptonX",&fcomptonScatPosX);
  fcomptonScatPosY = 0;
  tree->SetBranchAddress("vertexComptonY",&fcomptonScatPosY);
  fcomptonScatPosZ = 0;
  tree->SetBranchAddress("vertexComptonZ",&fcomptonScatPosZ);

  fcomptonScatPx = 0;
  tree->SetBranchAddress("comptonPx",&fcomptonScatPx);
  fcomptonScatPy = 0;
  tree->SetBranchAddress("comptonPy",&fcomptonScatPy);
  fcomptonScatPz = 0;
  tree->SetBranchAddress("comptonPz",&fcomptonScatPz);

  fphotoAbsPosX = 0;
  tree->SetBranchAddress("photoAbsX",&fphotoAbsPosX);
  fphotoAbsPosY = 0;
  tree->SetBranchAddress("photoAbsY",&fphotoAbsPosY);
  fphotoAbsPosZ = 0;
  tree->SetBranchAddress("photoAbsZ",&fphotoAbsPosZ);

  fphotoAbsEdep = 0; 
  tree->SetBranchAddress("photoAbsEdep",&fphotoAbsEdep);

}

TVector3 gI::MC::GetComptonScatPos(Int_t index){
  // i-th Compton, cm
  return TVector3(fcomptonScatPosX->at(index)*mm_to_cm(),
		  fcomptonScatPosY->at(index)*mm_to_cm(),
		  fcomptonScatPosZ->at(index)*mm_to_cm());
}

TLorentzVector gI::MC::GetGetComptonScatGammaMomentum(Int_t index){
  TVector3 gp(fcomptonScatPx->at(index),
	      fcomptonScatPy->at(index),
	      fcomptonScatPz->at(index));
  TLorentzVector g4p;
  g4p.SetVectM(gp,0.);// m=0 for gamma rays. It can work.     
  return g4p;
}

Bool_t gI::MC::IsPhotoAbs(){ 
  Int_t nint=fphotoAbsEdep->size();
  if (nint > 1) std::cout << "Unexpected number of photo absorptions in an event. The number is " << nint << std::endl;
  return ( nint == 1);
}

TVector3 gI::MC::GetPhotoAbsPos(){
  if (IsPhotoAbs())
    return TVector3(fphotoAbsPosX->at(0)*mm_to_cm(),
		    fphotoAbsPosY->at(0)*mm_to_cm(),
		    fphotoAbsPosZ->at(0)*mm_to_cm());
  else
    return TVector3(0.,0.,0.);
}

Double_t gI::MC::GetPhotoAbsEdep(){
  if (IsPhotoAbs())
    return fphotoAbsEdep->at(0);
  else
    return 0.;
}

TVector3 gI::MC::GetTrackPos(Int_t itrack){
  TVector3 x(0.,0.,0.);
  if (itrack < 0 || itrack >= Ntrack()) {
    std::cout << "Warning in gI::MC::GetTrackPos. The argument itrack is < 0 or >= No. tracks." << std::endl;
  } else
    x.SetXYZ(ftrackPosX->at(itrack)*mm_to_cm(),
	     ftrackPosY->at(itrack)*mm_to_cm(),
	     ftrackPosZ->at(itrack)*mm_to_cm());
  return x;
}

Double_t gI::MC::GetTrackEdep(Int_t itrack){
  Double_t edep=0.;
  if (itrack < 0 || itrack >= Ntrack()) {
    std::cout << "Warning in gI::MC::GetTrackEdep. The argument itrack is < 0 or >= No. tracks." << std::endl;
  } else
    edep=ftrackEdep->at(itrack);
  return edep;
}

// Static Public Member Functions
Bool_t gI::MC::IsMCdata(TTree *tree) {
  return tree->GetBranchStatus("trackID") == 1 ;
}
