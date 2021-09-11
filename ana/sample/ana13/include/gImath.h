/*************************************************************************
Author: Hideaki Katagiri    06/04/2019 
Modified 23/01/2021

frequently used mathmatical functions, constants for Compton analysis.

 *************************************************************************/
 
#ifndef gI_Math_Included
#define gI_Math_Included

#include <vector>
#include <functional>

#include "TVector3.h"
#include "TF3.h"
#include "Rtypes.h"
#include "TRandom.h"

/* technical information not for users
   Unit of energy : MeV
   Angle : degree for arguments 
   Length : mm, the same as Geant4 (mm)

format see TMath in ROOT
 constexpr is calculated when compiling => for speedup, but cannot use it by old C++

If you define functions like constants for example, you have to add "inline". Otherwise, you will get a compile error like 
   multiple definition of ...
   collect2: ld returned 1 exit status

*/

namespace gI {
  namespace Math {
    ////// constant
    inline const Double_t MeVTokeV() {
      return 1.e+3; // MeV in Geant4
    }

    inline const Double_t Me()  {
      // rest mass of electron
      return 0.5109989461; // from Particle Data Group
    } // MeV

    inline const Double_t R0(){
      // clasical electron radius
      return 2.8179403227e-13 ; // from Particle Data Group
    } // cm

    inline const Double_t mm_to_cm() { return 0.1;} // this is used when we convert the unit of Geant 4 to that of ROOT

    ////// general functions
    Double_t Gaus3D(Double_t *x, Double_t *par); // can be used as TF3
    Double_t Uniform3D(Double_t *x, Double_t *par);// can be used as TF3
 
    ///// algorithm
    //// permutation by https://kamino.hatenablog.com/entry/cpp-permutation-combination
    void RecursiveComb(std::vector<Int_t> indexes, int s, int rest, std::function<void(std::vector<Int_t>)> f);
    void ForeachComb(int n, int k, std::function<void(std::vector<Int_t>)> f);
    void ForeachPermutation(int n, std::function<void(std::vector<Int_t>)> f);
    void ForeachPermutation(int n, int k, std::function<void(std::vector<Int_t>)> f);

    ////// 
    //// Cross section
    Double_t KleinNishina(Double_t theta, Double_t e);
    Double_t KleinNishinaSolid(Double_t theta, Double_t e);
    
    ////// basic functions for reconstruction
    Double_t E0(Double_t e1, Double_t e2, Double_t cos_theta1);
    Double_t CosTheta0(Double_t e0, Double_t edep1);
    Double_t Theta0(Double_t e0, Double_t edep1);
    Double_t CosTheta(TVector3 v1,TVector3 v2, TVector3 v3); 
    void CheckXres(TF3 *xres);// dump the result of GetRandom3 for the function of positional resolution     
    //// back projection
    Double_t Gweight0(Double_t theta, Double_t theta0, Double_t width, Double_t eps=1.);

    ///////
    inline Double_t DispersionGaus(Double_t true_value,Double_t sigma, Double_t min_limit=0.){
      return TMath::Max(gRandom->Gaus(true_value,sigma),min_limit);
    }

    ///// energy resolution
    // using new, use at your own risk
    inline TF1* GetEresCALET(){
      // Energy resolution estimated by CALET, 6p.e./MIP, 2MeV/g cm^-2 => ~ 6p.e./0.2MeV => N=30p.e. (E/MeV)
      return new TF1("eresCALET","[0]*TMath::Sqrt(30.*x)/30.",0.,10.);
    }

    inline TF1* EresNE102(){
      // Energy resolution estimated by Limkitjaroenporrn et al. (Applied Radiation and Isotopes,Volume 68, Issue 9,2010,Pages 1780-1784,ISSN 0969-8043,https://doi.org/10.1016/j.apradiso.2010.02.015.) using compton coincidence technique,
      return new TF1("eresNE102","[0]*0.29604*TMath::Exp(-2.*x) / (2.*TMath::Sqrt(2.*TMath::Log(2.)))*x ",0.,10.);
    }
    inline TF1* EresCaF2Narita(){
      // Energy resolution estimated by Narita, http://golf.sci.ibaraki.ac.jp/pukiwiki/index.php?plugin=attach&refer=%B3%D8%B0%CC%CF%C0%CA%B8&openfile=20200302_ibaraki_narita_v200228.pdf p.42
      return new TF1("eresCaF2Ibaraki","[0]*0.612e-3*TMath::Power(x/1.e-3,0.5105)",0.,10.);
    }
    inline TF1* EresCsIKagayaD(){
      // Energy resolution estimated by Kagaya, Doctoral thesis http://golf.sci.ibaraki.ac.jp/pukiwiki/index.php?plugin=attach&refer=%B3%D8%B0%CC%CF%C0%CA%B8&openfile=Dthesis_Kagaya_final.pdf p.27
      return new TF1("eresCsIIbaraki","[0]*0.79e-3*TMath::Power(x/1.e-3,0.52)",0.,10.);
    }

  } // Math
} // gI

#endif
