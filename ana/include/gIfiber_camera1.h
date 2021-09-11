/*************************************************************************
Author: Hideaki Katagiri    23/03/2021

handling fiber camera 1 data. 


 *************************************************************************/
 
#ifndef gI_fiber_camera1_Included
#define gI_fiber_camera1_Included

#include <vector>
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
  
  class FiberCamera1 {
  public:
    // constructor
    FiberCamera1(TTree *tree){
      SetBranch(tree);
    };
    // destructor
    ~FiberCamera1(){};    
    
    //
    void SetBranch(TTree *tree);
    Int_t GetEntries(){ return fTree->GetEntries();}
    void GetEntry(Int_t ievent){ fTree->GetEntry(ievent);}

    // accessories
    Bool_t IsX(Int_t ch) { return ch >= 0 && ch < 31 ;} // if flat cable from the is correctly connected to EASIROC. channel is EASIROC channel 
    Bool_t IsY(Int_t ch) { return ch >= 32 && ch < 64 ;}
    void ChannelToIxIy(Int_t ch, Int_t &ix, Int_t &iy);


    //
    void CreateRawImage(TH2D *himage_x,TH2D *himage_y,TString name_prefix);


    // Static Public Member Functions, they can be called without instance.
    //    static Bool_t IsMCdata (TTree *tree);

  protected:

  private:

    TTree *fTree;
    std::vector<Double_t> *fPe;// photoelectron=charge of each channel

  };

}

#endif
