/*
Author: Hideaki Katagiri 06/04/2019
Modified 27/01/2021

gImath
Encapsulate math routines.

*/

#include <vector>
#include <functional>

#include "gImath.h"

#include "TMath.h"
#include "TF1.h"
#include "TVector3.h"
#include "Rtypes.h"

/* 
   Unit of energy : MeV
   Angle : degree for arguments
   Length : mm, the same as Geant4 => cm in ROOT we use cm
*/
////// general functions
Double_t gI::Math::Gaus3D(Double_t *x, Double_t *par){
  // x is assumed to be 3 dimensional
  // par0 : normalization
  // par1 : mean
  // par2 : sigma
  // can be used as TF3
  TVector3 r(x);
  return par[0]/TMath::Power(TMath::Sqrt(TMath::TwoPi())*par[2],3.)
    *TMath::Gaus(r.Mag(),par[1],par[2],kFALSE);
  // If norm=kTRUE (default is kFALSE) 
  // the result is divided by sqrt(2*Pi)*sigma.
}

Double_t gI::Math::Uniform3D(Double_t *x, Double_t *par){
  // x is assumed to be 3 dimensional
  // par0 : x0, center
  // par1 : y0, center
  // par2 : z0, center
  // par3 : half size
  // can be used as TF3
  if (par[3] <= 0.) {
    std::cout << "Warning in gI::Math::Uniform3D. par[3] must be > 0." << std::endl;
    return 0.;
  }
  Double_t volume=TMath::Power(2.*par[3],3);
  if ( TMath::Abs(x[0]-par[0]) < par[3] && 
       TMath::Abs(x[1]-par[1]) < par[3] &&
       TMath::Abs(x[2]-par[2]) < par[3] ) return 1./volume ;
  else return 0.;
}

///// algorithm                                       
//// permutation by https://kamino.hatenablog.com/entry/cpp-permutation-combination                                  
void gI::Math::RecursiveComb(std::vector<Int_t> indexes, int s, int rest, std::function<void(std::vector<Int_t> )> f){
  if (rest == 0) {
    f(indexes);
  } else {
    if (s < 0) return;
    RecursiveComb(indexes, s - 1, rest, f);
    indexes[rest - 1] = s;
    RecursiveComb(indexes, s - 1, rest - 1, f);
  }
}

void gI::Math::ForeachComb(int n, int k, std::function<void(std::vector<Int_t> )> f){
  std::vector<Int_t> indexes(k);
  RecursiveComb(indexes, n - 1, k, f);
}

void gI::Math::ForeachPermutation(int n, std::function<void(std::vector<Int_t>)> f){
  std::vector<Int_t> indexes(n);
  for (int i = 0; i < n; i++) indexes[i] = i;
  do {
    f(indexes);
  } while (std::next_permutation(indexes.begin(), indexes.end()));
}

void gI::Math::ForeachPermutation(int n, int k, std::function<void(std::vector<Int_t>)> f){
  ForeachComb(n, k, [&](std::vector<Int_t> c_indexes) {
      ForeachPermutation(k, [&](std::vector<Int_t> p_indexes) {
	  std::vector<Int_t> indexes(k);
	  for (int i = 0; i < k; i++) {
	    indexes[i] = c_indexes[p_indexes[i]];
	  }
	  f(indexes);
	});
    });
}

//// cross section
Double_t gI::Math::KleinNishina(Double_t theta, Double_t e){
  /*
    theta : scattering angle [degree]
    e : energy of incident photon (MeV)
  */
  theta *= TMath::DegToRad();
  e /= Me(); // must not change par[1] (can be fixed outside the function
  return R0()*R0()
    /(1.+e*(1.-TMath::Cos(theta)))  /(1.+e*(1.-TMath::Cos(theta)))
    * (1.+TMath::Cos(theta)*TMath::Cos(theta))/2.
    * (1.+
       e*e*TMath::Power(1.-TMath::Cos(theta),2.)
       /((1.+TMath::Power(TMath::Cos(theta),2.))*(1.+e*(1.-TMath::Cos(theta)))));
  // if you want to theta dependence, you need to multiply solid angle.
  // i.e., * TMath::Sin(x*TMath::DegToRad()) ;
  // dSigma/dOmega * dOmega, Omega = 2pi (1-cos(theta)) dOmega= 2pi*sin(theta)
} // cm^2 per electron

Double_t gI::Math::KleinNishinaSolid(Double_t theta, Double_t e){
  /*
    theta : scattering angle [degree]
    e : energy of incident photon (MeV)
  */
  return KleinNishina(theta,e) * TMath::TwoPi() * TMath::Sin(theta*TMath::DegToRad()) ;
}

//// reconstruction
Double_t gI::Math::E0(Double_t e1, Double_t e2, Double_t cos_theta1){
  // e1: Energy deposition of first Compton
  // e2: Energy deposition of second Compton
  // cos_theta1 : cos(scattering angle of second Compton scattering)
  return e1 + e2/2. + TMath::Sqrt(e2*e2/4.+Me()*e2/(1.-cos_theta1));
}

Double_t gI::Math::CosTheta0(Double_t e0, Double_t edep1){
  // e0 : energy of incident gamma ray (MeV)
  // edep1 : energy deposit of first Compton scattering
  return 1. - Me() * edep1 / (e0 * (e0 - edep1));
}

Double_t gI::Math::Theta0(Double_t e0, Double_t edep1){
  // e0 : energy of incident gamma ray (MeV)
  // edep1 : energy deposit of first Compton scattering
  return TMath::ACos(CosTheta0(e0, edep1)) * TMath::RadToDeg();
}

Double_t gI::Math::CosTheta(TVector3 v1,TVector3 v2, TVector3 v3){
  TVector3 v12=v2-v1;
  TVector3 v23=v3-v2;
  return TMath::Cos(v23.Angle(v12));
}

void gI::Math::CheckXres(TF3 *xres){
  std::cout << "Check Xres by gI::Math::CheckXres. It sometimes fails in integrating due to its range and parameters." << std::endl;
  Double_t dxint[3];
  xres->GetRandom3(dxint[0],dxint[1],dxint[2]);
  std::cout << dxint[0] << " " << dxint[1] << " " << dxint[2] << std::endl;
}

//// back projection 
Double_t gI::Math::Gweight0(Double_t theta, Double_t theta0, 
			    Double_t width, Double_t eps) {
  width *= eps;
  Double_t d = (theta - theta0) / width;
  return TMath::Exp(-0.5*d*d);
}
