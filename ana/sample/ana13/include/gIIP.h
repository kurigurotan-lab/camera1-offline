/*************************************************************************
Author: Hideaki Katagiri    03/01/2021
Modified 15/01/2021
handling experimental data. 

 *************************************************************************/
 
#ifndef gI_IP_Included
#define gI_IP_Included

#include <vector>

#include "TVector3.h"
#include "TTree.h"
#include "Rtypes.h"

/* technical information not for users
   Unit of energy : MeV
   Angle : degree for arguments 
   Length : mm, the same as Geant4



   


format see TMath in ROOT
 constexpr is calculated when compiling => for speedup, but cannot use it by old C++

If you define functions like constants for example, you have to add "inline". Otherwise, you will get a compile error like 
   multiple definition of ...
   collect2: ld returned 1 exit status


*/

namespace gI {
  
  class IP {
  public:
    // constructor
    IP(){
      fNint=0;
    };
    // destructor
    ~IP(){};    
    
    //
    void PushBack(TVector3 pos,Double_t edep){
      fXint.push_back(pos);
      fEdep.push_back(edep);
      fNint ++;
    }
    void Clear(){
      fNint = 0;
      fXint.clear();
      fEdep.clear();
    }
    void SetIP(const IP & ip);
    // accesories
    Int_t Nint() const { return fNint;}
    TVector3 Pos(Int_t index){ 
      if (IsWithinRange(index)) return fXint.at(index);
      else return TVector3(); 
    }
    Double_t Edep(Int_t index){
      if (IsWithinRange(index)) return fEdep.at(index);
      else return 0.; 
    }
    const std::vector<TVector3> * GetPos() const {return &fXint;};
    const std::vector<Double_t> * GetEdep() const {return &fEdep;};

    Double_t SumEdep(){
      return std::accumulate(fEdep.begin(),fEdep.end(),0.);
    };                                           

  protected:
    // inherited to gI recon
    std::vector<TVector3> fXint; // position of each interaction point
    std::vector<Double_t> fEdep; // energy deposit of each interaction point
    Int_t fNint;
  private:
    Bool_t IsWithinRange(Int_t index);

  };
}

#endif
