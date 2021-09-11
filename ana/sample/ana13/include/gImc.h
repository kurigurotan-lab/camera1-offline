/*************************************************************************
Author: Hideaki Katagiri    08/04/2019 
Modified  13/01/2021

handling MC data. This depends on MC data structure.

 *************************************************************************/
 
#ifndef gI_MC_Included
#define gI_MC_Included

#include <vector>

#include "TVector3.h"
#include "TLorentzVector.h"
#include "TTree.h"
#include "Rtypes.h"


/* technical information not for users
   Unit of energy : MeV
   Angle : degree for arguments 
   Length : mm, the same as Geant4 => cm in ROOT, we use cm.

format see TMath in ROOT
 constexpr is calculated when compiling => for speedup, but cannot use it by old C++

If you define functions like constants for example, you have to add "inline". Otherwise, you will get a compile error like 
   multiple definition of ...
   collect2: ld returned 1 exit status

*/

namespace gI {
  
  class MC {
  public:
    // constructor
    MC(TTree *tree){
      SetBranch(tree);
    };
    // destructor
    ~MC(){};    
    
    //
    void SetBranch(TTree *tree);
    Int_t GetEntries(){ return fMCtree->GetEntries();}
    void GetEntry(Int_t ievent){ fMCtree->GetEntry(ievent);}

    // accessories
    Int_t Ncompton(){ return fcomptonScatPosX->size();}
    Int_t Nint(){ 
      int nint = Ncompton();
      if (IsPhotoAbs()) nint++;
      return nint;
    }
    TVector3 GetComptonScatPos(Int_t index); // i-th Compton
    TLorentzVector GetGetComptonScatGammaMomentum(Int_t index);

    Bool_t IsPhotoAbs();
    TVector3 GetPhotoAbsPos(); 
    Double_t GetPhotoAbsEdep();

    Int_t Ntrack(){ return ftrackPosX->size();}
    TVector3 GetTrackPos(Int_t itrack);
    Double_t GetTrackEdep(Int_t itrack);

    // Static Public Member Functions, they can be called without instance.
    static Bool_t IsMCdata (TTree *tree);

  protected:

    TTree *fMCtree;
    // scatterer                                                               
    std::vector<double> *ftrackPosX; // unit is cm (converted when read from Geant4 file)                     
    std::vector<double> *ftrackPosY; // unit is cm              
    std::vector<double> *ftrackPosZ; // unit is cm    
    std::vector<double> *ftrackEdep; // unit is MeV 
    std::vector<int> *ftrackID; 

    std::vector<Double_t> *fcomptonScatPosX; 
    std::vector<Double_t> *fcomptonScatPosY; 
    std::vector<Double_t> *fcomptonScatPosZ; 

    std::vector<double> *fcomptonScatPx;
    std::vector<double> *fcomptonScatPy;
    std::vector<double> *fcomptonScatPz;

    std::vector<double> *fphotoAbsPosX;
    std::vector<double> *fphotoAbsPosY;
    std::vector<double> *fphotoAbsPosZ;
    std::vector<double> *fphotoAbsEdep; // energy deposition during first step + kinematic energy of electron at postStepPoint, which can not be fully deposited in material, for example, when it happens near the boundary and escapes outside the material.    

    Double_t edepTotal[1]; // this totally depends on the geometry of Geant4 at this moment, and should be vector class in Geant 4 simulation (AnaStudio) in the future.

  private:
    
  };

}

#endif
