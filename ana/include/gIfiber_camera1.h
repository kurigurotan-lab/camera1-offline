/*************************************************************************
Author: Hideaki Katagiri    
Last Update: 13/10/2021
handling fiber camera 1 data after calibration. 

 *************************************************************************/
 
#ifndef gI_fiber_camera1_Included
#define gI_fiber_camera1_Included

#include <vector>
#include "TTree.h"
#include "Rtypes.h"

/*  technical information not for users
   Unit of energy : keV
   Angle : degree for arguments 
   Length : mm, the same as Geant4 => cm in ROOT, we use cm.

format see TMath in ROOT
 constexpr is calculated when compiling => for speedup, but cannot use it by old C++

If you define functions like constants for example, you have to add "inline". Otherwise, you will get a compile error like 
   multiple definition of ...
   collect2: ld returned 1 exit status

*/

namespace gI {
  
  class FiberCamera1 {
  public:
    // constructor
  FiberCamera1(TTree *tree):fNChannel(64),fIsMakeHitChannel(kFALSE){
      // initialization orders should be the same order as the definition, otherwise, a warning such as "when initialized here [-Wreorder]" is invoked.
      SetBranch(tree);
    };
    // destructor
    ~FiberCamera1(){};    
    
    //
    void SetBranch(TTree *tree);
    Int_t GetEntries(){ return fTree->GetEntries();}
    void GetEntry(Int_t ievent){ fTree->GetEntry(ievent);}

    // accessories
    Int_t NChannel(){ return fNChannel;}
    Bool_t IsX(Int_t ch) { return ch >= 0 && ch < 32 ;} // if flat cable from the is correctly connected to EASIROC. channel is EASIROC channel 
    Bool_t IsY(Int_t ch) { return ch >= 32 && ch < 64 ;}
    void ChannelToIxIz(Int_t ch, Int_t &ix, Int_t &iz);
    Bool_t IsCorrectChannelID(Int_t ch) { return ch >=0 && ch <= NChannel();}
    Double_t Pe(Int_t ch){ 
      if (IsCorrectChannelID(ch)) return fPe->at(ch);
      else return 0.;
    }
    Bool_t IsHitChannel(Int_t ch){
      if (IsMakeHitChannel()) return fHitChannel.at(ch);
      else return kFALSE;
    };
    Int_t NHitChannel(TString opt_xy="");
    // opt_xy: "", X, Y
    Double_t SumPe(TString opt="NoCut",TString opt_xy="");
    // opt: NoCut, HitOnly
    // opt_xy: "", X, Y
    void CreateRawImage(TH2D *himage_x,TH2D *himage_y,TString name_prefix, TString opt="NoCut");
    // opt: NoCut, HitOnly
    void MakeHitChannel(Double_t threshold);


    // Static Public Member Functions, they can be called without instance.
    //    static Bool_t IsMCdata (TTree *tree);

  protected:
    Bool_t IsMakeHitChannel(){return fIsMakeHitChannel;};

  private:

    TTree *fTree;
    std::vector<Double_t> *fPe;// photoelectron=charge of each channel of scatterer
    std::vector<Bool_t> fHitChannel;

    const Int_t fNChannel;
    Bool_t fIsMakeHitChannel; // judge if MakeHitChannel has been called


  };

}

#endif
