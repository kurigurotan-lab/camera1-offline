/*
Author: Hideaki Katagiri 17/04/2019
Modified 26/01/2021

gIrecon
Encapsulate math routines.

*/

#include <vector>
#include <numeric>

#include "gIrecon.h"

#include "TMath.h"
#include "TF1.h"
#include "TF3.h"
#include "TVector3.h"
#include "TLorentzVector.h"
#include "TH1D.h"
#include "TRandom3.h"
#include "TString.h"
#include "Rtypes.h"

/* 
   Unit of energy : MeV
   Angle : degree for arguments
   Length : mm, the same as Geant4 => cm in ROOT, we use cm.
*/

const Bool_t _debug_in_girecon = false;
static Bool_t _debug_in_girecon_draw = false;
static Int_t _debug_in_girecon_draw_no = 0;
static Int_t _debug_in_girecon_draw_no_max = 30;

static const int kNotCluster = -1; // cluster ID for not clustering iamge, must be < 0

//// read in constructor  
void gI::Recon::ReadMC(gI::MC &mc){
  Clear();
  SetDatatypeMC();
  fIsPhotoAbs = mc.IsPhotoAbs();
  Int_t nphotoabs=0;
  if (fIsPhotoAbs) nphotoabs = 1;
  fNint = mc.Ncompton() + nphotoabs ; //including photo absorption

  // read positions of interactions and momentum of scattered gamma rays
  for (Int_t i=0; i < mc.Ncompton() ; i++) {  
    fXint.push_back(mc.GetComptonScatPos(i));
    fScatGam.push_back(mc.GetGetComptonScatGammaMomentum(i)); 
  }
  if (fIsPhotoAbs) fXint.push_back(mc.GetPhotoAbsPos());

  // read energy depositions
  if (fNint > 0 ) {
    fEdep.push_back(fTruePrimaryGammaE-fScatGam[0].Energy());
    if (_debug_in_girecon ) 
      std::cout << "edep0 " << fTruePrimaryGammaE-fScatGam[0].Energy() << " " ;
  }

  for (Int_t i=1; i < mc.Ncompton(); i++) {                      
    if (_debug_in_girecon ) {
      std::cout << "E, px, py, pz " << fScatGam[i].Energy() << " "
		<< fScatGam[i].X() << " " 
		<< fScatGam[i].Y() << " " 
		<< fScatGam[i].Z()
		<< std::endl;
    }
    fEdep.push_back(fScatGam[i-1].Energy()-fScatGam[i].Energy());
  }

  if (fIsPhotoAbs)
    fEdep.push_back(mc.GetPhotoAbsEdep());

  // total energy depositions from the interactions
  fTotEdep = SumEdep(); // in gIrecon::IP
}

void gI::Recon::SetExpIP(IP &exp_ip){
  SetDatatypeExp();
  SetIP(exp_ip);
}

void gI::Recon::Clear(){
  // In IP, inherited IP::Clear is redefined
  fNint = 0;
  fXint.clear();
  fEdep.clear();
  //
  fIsPhotoAbs = false;
  fScatGam.clear();
  fOrder.clear();
  fIsConvolve = false;
  fDatatype = fDatatypeNotSet;
}

//// find orders of interaction 
bool gI::Recon::FindOrder(TF1 *eres, TF3 *xres, Bool_t is_known_e, Int_t k, Bool_t is_kn){
  fOrder.clear();
  if (k < 3 ) {
    std::cout << "Warning in bool gI::Recon::FindOrder in gIrecon.cc : k of permutation is more than 2. Private member fOrder is cleared and return false. " << std::endl;
    return false;
  }
  if (k > fNint) fK=fNint;
  else fK=k;

  if (fNint <= 2) {
    std::cout << "Warning in bool gI::Recon::FindOrder in gIrecon.cc : No. interactions is less than 3. At least 3 interaction positions must be known to estimate angle theta from geometry. Private member fOrder is cleared and return false. " << std::endl;
    return false;
  }

  if (fNint == 3 && !is_known_e && !is_kn) {
    std::cout << "Warning in bool gI::Recon::FindOrder in gIrecon.cc : No. interactions is less than 4. At least 4 interaction positions must be known to estimate angle theta from geometry without both known (assumed) primary energy and Klein-Nishina estimation. Private member fOrder is cleared and return false. " << std::endl;
    return false;
  }

  Double_t max_prob=0.;
  Int_t iorder=0;

  // nPk, n=fNint
  std::vector<Int_t> order(fK);
  gI::Math::ForeachComb(fNint, fK, [&](std::vector<Int_t> c_indexes) {
      gI::Math::ForeachPermutation(fK, [&](std::vector<Int_t> p_indexes) {
          for (int i = 0; i < fK; i++) {
            order[i] = c_indexes[p_indexes[i]];
          }
	  // main
	  Double_t prob=GetOrderProb(order, eres, xres, is_known_e, fK);
	  if ( max_prob < prob ) {
	    fOrder = order;
	    max_prob=prob;
	  }
	  if (_debug_in_girecon) { 
	    for (Int_t i=0;i<fNint;i++) std::cout << order.at(i) << " " ; 
	    std::cout << "(prob, max prob, ln prob)" << prob << " " 
		      << max_prob << " " << TMath::Log(prob) << std::endl;
	  }
	  iorder ++;
	  // 
        }); //
    }); //
  // if all probs are 0, fOrder is not defined
  if (fOrder.size()==0) {
    fOrder = order; // order should not be {0,1,2...} because it is always correct for MC. 
    // just check. order is like {2,1,0}
    //    for (Int_t i=0;i<fK;i++) 
    //     std:: cout << "all probs are 0, order is " << order[i] << std::endl;
    return false;
  }
  return true;
}

Double_t gI::Recon::GetOrderProb(std::vector<Int_t> order, TF1 *eres, TF3 *xres, Bool_t is_known_e, Int_t k, Bool_t is_kn, Int_t ntimes, Int_t nbin){ 
  //// obtain probability distribution functions  
  std::vector<Double_t> prob_i(k-2); // probability for i-th interaction
  for (Int_t i=0;i<k-2;i++) {
    if (!is_known_e && i == 0 && !is_kn) {
      prob_i[i]=1.; 
      continue; // for i, i.e. 4hits are needed for unknown energy
    }
    // if the estimated E0 < total energy deposit, this order is not true.
    Double_t cos_theta1_0=gI::Math::CosTheta(fXint[order[0]],fXint[order[1]],fXint[order[2]]);
    Double_t e0_0;
    if (is_known_e) e0_0 = fTruePrimaryGammaE; // if exp data, this is assumed energy
    else
      e0_0=gI::Math::E0(fEdep[order[0]],fEdep[order[1]],cos_theta1_0);
    if (e0_0 < TotalEdep()) {
      // TotalEdep = SumEdep() in gIIP, i.e., sum of edep over all interaction points
      prob_i[i]=0.;
      if (_debug_in_girecon)
	std::cout << "This order does not satisfy the energy conservation for the estimated E0 and the energy depositions." << std:: endl;
      continue;
    }
    TH1D *hcostheta_geo = new TH1D("_gI_get_order_prob_pdf_geo","h",nbin,-1.,1.);
    TH1D *hcostheta_kin = new TH1D("_gI_get_order_prob_pdf_kin","h",nbin,-1.,1.);
    // main loop
    for (Int_t j=0;j<ntimes;j++) {
      // ordering and bluring energy and position of 
      // interaction with resolutions
      // randomize position
      TVector3 xint[k]; // positions of interactions  
      for (Int_t l=0;l<k;l++) {
	Double_t dxint[3];
	xres->GetRandom3(dxint[0],dxint[1],dxint[2]);
	TVector3 dxint3(dxint);
	xint[l] = fXint[order[l]]+dxint3;
      }
      // randomize energy
      std::vector<Double_t> edep(k); // energy deposition
      for (Int_t l=0;l<k-1;l++) {
	Double_t edep_org=fEdep[order[l]];
	edep[l] = gI::Math::DispersionGaus(edep_org,eres->Eval(edep_org));
      }
      ////// get cos(theta) in two ways
      //// thetai from geometry
      hcostheta_geo->Fill(gI::Math::CosTheta(xint[i],xint[i+1],xint[i+2]));
      //// thetai from kinematics
      // get E0
      Double_t e0;
      if (is_known_e) e0=fTruePrimaryGammaE;
      else {
	Double_t cos_theta1=gI::Math::CosTheta(xint[0],xint[1],xint[2]);
	e0=gI::Math::E0(edep[0],edep[1],cos_theta1);
      }
      // get ei
      Double_t ei=e0;
      for (Int_t l=0;l<i+1;l++) ei -= edep[l];
      if (!_debug_in_girecon_draw) {
	/*
	std::cout << "costheta_geo" 
		  << gI::Math::CosTheta(xint[i],xint[i+1],xint[i+2])
		  << " ";
	std::cout << "e0, ei, edep[i+1], costheta_kin "  << e0 << " " 
		  << ei << " " << edep[i+1] << " " 
		  << gI::Math::CosTheta0(ei,edep[i+1]);
	if (TMath::Abs(gI::Math::CosTheta0(ei,edep[i+1])) > 1.) 
	  std::cout << "Unexpected value for CosTheta0 (|CosTheta0|>1). This can cause when edep[i+1] is larger than Compton edge for ei. This can be over/underflow. So we should consider these for comparison of the histograms." << std::endl;
	*/
      }
      hcostheta_kin->Fill(gI::Math::CosTheta0(ei,edep[i+1]));
    } // if j
    // scale in order to make them to PDFs for i-th interaction
    if (_debug_in_girecon) {
      if (!_debug_in_girecon_draw) {
	if (_debug_in_girecon_draw_no < _debug_in_girecon_draw_no_max) {
	  hcostheta_geo->Write();
	  hcostheta_kin->Write();
	  _debug_in_girecon_draw_no++;
	} else
	  _debug_in_girecon_draw=true;
      }
    }
    //// get final probability by multiplying PDFs for i-th interaction
    //prob_i[i]= hcostheta_geo->Chi2Test(hcostheta_kin,"UU,OF,UF"); // return p-value
    //    prob_i[i]= hcostheta_geo->KolmogorovTest(hcostheta_kin,"UO"); // Return probability. "UO" makes it include under/overflows.
    //
    Double_t sigma_geo=hcostheta_geo->GetStdDev();
    Double_t sigma_kin=hcostheta_kin->GetStdDev();
    Double_t mean_geo=hcostheta_geo->GetMean();
    Double_t mean_kin=hcostheta_kin->GetMean();
    prob_i[i]=TMath::Gaus(mean_geo-mean_kin, 0.,
			  TMath::Sqrt(sigma_geo*sigma_geo+sigma_kin*sigma_kin)
			  ,kFALSE);// if mean=1, p=1
    if (is_kn) {
      Double_t theta_i=gI::Math::CosTheta
	(fXint[order[i]],fXint[order[i+1]],fXint[order[i+2]]);
      // get ei
      Double_t ei_0=e0_0;
      for (Int_t l=0;l<i+1;l++) ei_0 -= fEdep[order[l]];// not randomized
      prob_i[i] *= gI::Math::KleinNishina(theta_i,ei_0);
    }
    if (_debug_in_girecon) {
      std::cout << "Probability of " << i << "-th interaction is " 
		<< prob_i[i] << std::endl;
    } 
    delete hcostheta_geo;
    delete hcostheta_kin;
  } // if i
  Double_t prob_tot=1.;
  for (Int_t i=0;i<k-2;i++) prob_tot *= prob_i[i];
  return prob_tot;
  //return accumulate(prob_i.begin(), prob_i.end(), 1, std::multiplies<Double_t>()); // multiply all components, defined in numeric => does not work for friction
}

Bool_t gI::Recon::IsCorrectOrder(){
  if (!IsMC()) {
    std::cout << "Warning in Bool_t gI::Recon::IsCorrectOrder(). The datatype is not MC." << std::endl;
    return false;
  }
  // after findOrder
  if (fOrder.size() == 0) {
    // this can occur when we apply convolution, i.e., there is any good order (prob.=0)
    return false;
  }
  // true order from MC 
  std::vector<Int_t> order(fK);
  for (Int_t i=0;i<fK;i++) order[i] = i;
  if (_debug_in_girecon) {
    for (Int_t i=0;i<fK;i++) std::cout << order[i];
    std::cout << std::endl;
    for (Int_t i=0;i<fK;i++) std::cout << fOrder[i];
    std::cout << std::endl;
  }
  //
  return (fOrder == order) ;
}

Bool_t gI::Recon::IsCorrectOrderFirstThreeTerms(){
  if (!IsMC()) {
    std::cout << "Warning in Bool_t gI::Recon::IsCorrectOrderFirstThreeTerms(). The datatype is not MC." << std::endl;
    return false;
  }
  if (fOrder.size() == 0) {
    // this can occur when we apply convolution, i.e., there is any good order (prob.=0)
    return false;
  }
  // true order from MC 
  std::vector<Int_t> order(3);
  for (Int_t i=0;i<3;i++) order[i] = i;
  if (_debug_in_girecon) {
    for (Int_t i=0;i<fNint;i++) std::cout << order[i];
    std::cout << std::endl;
    for (Int_t i=0;i<fNint;i++) std::cout << fOrder[i];
    std::cout << std::endl;
  }
  // resulting order
  std::vector<Int_t> res_order;
  res_order.assign(&fOrder[0],&fOrder[3]);
  //
  return (res_order == order) ;
}

Double_t gI::Recon::E0(){
  // after findOrder, reconstruct energy using the obtained order
  // if MC, this uses true energy 
  Double_t cos_theta1=
    gI::Math::CosTheta(fXint[fOrder[0]],fXint[fOrder[1]],fXint[fOrder[2]]);
  return gI::Math::E0(fEdep[fOrder[0]],fEdep[fOrder[1]],cos_theta1);
};

Double_t gI::Recon::E0Convolve(TF1 *eres, TF3 *xres){
  if (!IsMC()) {
    std::cout << "Warning in Bool_t gI::Recon::E0Convolve. The datatype is not MC." << std::endl;
    return 0.;
  }
  // after findOrder, reconstruct energy using the obtained order 
  // and convolved energies and positions assuming data are simulations
  // Asumptions of energy and positional resolutions are needed.
  // They are given in arguments of findOrder.
  if (fIsConvolve) {
    std::cout << "Warning in void gI::Recon::E0Convolve. Convolve() has been already called. You should not use this after Convolve()." << std:: endl;
    return 0.;
  }
  // randomize energies and positions
  TVector3 xint[3]; // positions of interactions                            
  for (Int_t i=0;i<3;i++) {
    Double_t dxint[3];
    xres->GetRandom3(dxint[0],dxint[1],dxint[2]);
    TVector3 dxint3(dxint);
    xint[i] = fXint[fOrder[i]]+dxint3;
  }
  // randomize energy                                                       
  std::vector<Double_t> edep(2); // energy deposition                       
  for (Int_t i=0;i<2;i++) {
    Double_t edep_org=fEdep[fOrder[i]];
    edep[i] = gI::Math::DispersionGaus(edep_org,eres->Eval(edep_org));
  }

  Double_t cos_theta1=
    gI::Math::CosTheta(xint[0],xint[1],xint[2]);
  return gI::Math::E0(edep[0],edep[1],cos_theta1);
};

Double_t gI::Recon::EdepTruth(Int_t iorder){
  // assuming that data are filled in an interaction order 
  if (IsMC()) return Edep(iorder);
  else {
    std::cout << "Warning in void gI::Recon::EdepTruth. This is not MC data\
." << std:: endl;
    return 0.;
  }
}

void gI::Recon::Convolve(TF1 *eres, TF3 *xres){
  if (!IsMC()) {
    std::cout << "Warning in Bool_t gI::Recon::Convolve. The datatype is not MC." << std::endl;
    return ;
  }
  if (fIsConvolve) {
    std::cout << "Warning in void gI::Recon::Convolve. Convolve() has been already called. You should not call it twice for one event." << std:: endl;
    return;
  }
  fIsConvolve = true;
  // convolution for MC data
  // randomize energies and positions
  for (Int_t i=0;i<fNint;i++) {
    Double_t dxint[3];
    xres->GetRandom3(dxint[0],dxint[1],dxint[2]);
    TVector3 dxint3(dxint);
    fXint[i] += dxint3;
  }
  // randomize energy                                                       
  for (Int_t i=0;i<fNint;i++) {
    Double_t edep_org=fEdep[i];
    fEdep[i] = gI::Math::DispersionGaus(edep_org,eres->Eval(edep_org));
  }
}

Double_t gI::Recon::CosTheta0(Bool_t is_known_e){
  Double_t e0;
  if (is_known_e) e0 = fTruePrimaryGammaE;
  else e0 = E0();
  return gI::Math::CosTheta0(e0,fEdep[fOrder[0]]);
}

//// clustering
void gI::Recon::MakeClusterCubeFromMC(Double_t threshold, Double_t pixel_size,
				      TVector3 detector_offset,
				      Int_t nx, Int_t ny, Int_t nz,gI::MC &mc){
  SetThreshold(threshold);
  ClearClusterCube();
  SetPixelCoordinate(pixel_size, detector_offset, nx, ny, nz);
  MakeHitCube(mc);
  SetClusterID(); 
  // SetClusterID must be called after MakeHitCube and before findCluster
  for (int id=0;id < Npixel();id++) FindCluster(id); 
}

void gI::Recon::ClearClusterCube(){
  fHitPixelID.clear();
  fPixelEdep.clear();
  fClusterID.clear();
  fClusterSize.clear();
}

Int_t gI::Recon::GetPixelID(TVector3 pos){
  pos -= fPixelOffset;
  Int_t ix= TMath::Floor(pos.X()/fPixelSize+(Double_t)fPixelNx/2.);
  Int_t iy= TMath::Floor(pos.Y()/fPixelSize+(Double_t)fPixelNy/2.);
  Int_t iz= TMath::Ceil(-pos.Z()/fPixelSize+(Double_t)(fPixelNz-1)); // negative => Floor to Ceil
  if (!IsCorrectIxIyIz(ix,iy,iz)) {
    std::cout << "Warning gI::Recon::GetPixelID. The argument vector pos is out of the defined pixel region." << std::endl;
    std::cout << "The estimated (ix, iy, iz) from the position (" 
	      << pos.X() << "," << pos.Y() << "," << pos.Z() << ") is " 
	      << ix << " " << iy << " " << iz << std::endl;
    return -1;
  }
  return IxIyIzToPixelID(ix, iy, iz);
}

Bool_t gI::Recon::IsHitPixel(Int_t pixel_id){
  return IsHitPixel(HitPixelIterator(pixel_id)) ;
}

Bool_t gI::Recon::IsCluster(Int_t pixel_id){
  std::vector<Int_t>::iterator it= HitPixelIterator(pixel_id);
  if (!IsHitPixel(it)) return false;
  return IsClusterIndex(HitPixelIteratorToIndex(it));
}

void gI::Recon::GetAdjacentPixels(Int_t pixel_id, 
				  std::vector<int> &neighbors_ids){
  // position of pixel_id's pixel 
  Int_t ix, iy, iz;
  PixelIDToIxIyIz(pixel_id, ix, iy, iz);
  neighbors_ids.clear();
  // candidates of neighboring pixels
  for (Int_t delta_ix=-1; delta_ix<2; delta_ix++) {
    for (Int_t delta_iy=-1; delta_iy<2; delta_iy++) {
      for (Int_t delta_iz=-1; delta_iz<2; delta_iz++) {
	if (delta_ix == 0 && delta_iy == 0 && delta_iz == 0) continue;
	Int_t candidate_ix = ix + delta_ix;
	Int_t candidate_iy = iy + delta_iy;
	Int_t candidate_iz = iz + delta_iz;
	if (!IsCorrectIxIyIz(candidate_ix, candidate_iy, candidate_iz))
	  continue; // if the candidate is outside the region, it is ignored.
	neighbors_ids.push_back(IxIyIzToPixelID
				(candidate_ix, candidate_iy, candidate_iz));
      } // delta_iz
    } // delta_iy
  } // delta_ix
}

void gI::Recon::PixelIDToIxIyIz(Int_t pixel_id, 
			       Int_t &ix, Int_t &iy, Int_t &iz){
  // after SetPixelCoordinate
  //  pixel_id =  iz*fPixelNx*fPixelNy + iy*fPixelNx + ix in GetPixelID()
  ix = pixel_id % fPixelNx;
  iy = ((pixel_id - ix) / fPixelNx) % fPixelNy;
  iz = (((pixel_id - ix) / fPixelNx) - iy) / fPixelNy;
  if (!IsCorrectIxIyIz(ix,iy,iz)) {
    std::cout << "Warning gI::Recon::PixelIDToIxIyIz. The argument pixel_id is out of the defined pixel region." << std::endl;
  }
}

Int_t gI::Recon::IxIyIzToPixelID(Int_t ix, Int_t iy, Int_t iz){
  return iz*fPixelNx*fPixelNy + iy*fPixelNx + ix;
}

Bool_t gI::Recon::IsCorrectIxIyIz(Int_t ix, Int_t iy, Int_t iz){
  // after SetPixelCoordinate 
  return ix >= 0 && ix < fPixelNx 
			 && iy >= 0 && iy < fPixelNy 
					    && iz >= 0 && iz < fPixelNz;
}

Int_t gI::Recon::ClusterSize(Int_t cluster_id){
  if (cluster_id < 0 || cluster_id >= (Int_t)fClusterSize.size()) {
    std::cout << "Warning in gI::Recon::ClusterSize. No cluster with cluster ID " << cluster_id << " exists." << std::endl; 
    return -1;
  }
  return fClusterSize[cluster_id];
}

////// projections    
void gI::Recon::BackProjConeAllsky(TH2D *h, Double_t zprojection, 
				TVector3 camera, Double_t width, 
				Bool_t is_known_e){
  // bin size, ranges are given by histogram
  // zprojection is assumed to be negative
  // camera is offset position of camera, corresponding to theta.
  // width is the sigma of Gaussian for cone reconstruction
  // if is_known_e is true, known (assumed) primary gamma ray energy is used 
  // for reconstruction
  // this projection is used for gI allsky monitor
  if (zprojection >= 0) {
    std::cout 
      << "Warning in void gI::Recon::BackProjConeAllsky. zprojection is assumed to be negative, which is offset from the reference ( the center of the detector front)." 
      << std::endl; 
    return;
  }
  TAxis *xaxis = h->GetXaxis();
  Int_t nbin_p=xaxis->GetNbins();
  Double_t pmin=xaxis->GetXmin();
  Double_t pmax=xaxis->GetXmax();
  Double_t psize=(pmax-pmin)/(Double_t)nbin_p;

  TAxis *yaxis = h->GetYaxis();
  Int_t nbin_t=yaxis->GetNbins();
  Double_t tmin=yaxis->GetXmin();
  Double_t tmax=yaxis->GetXmax();
  Double_t tsize=(tmax-tmin)/(Double_t)nbin_t;

  Double_t e0;
  if (is_known_e) e0=fTruePrimaryGammaE; 
  else e0=E0();
  Double_t edep1=fEdep[fOrder[0]];

  for (Double_t p = pmin + psize / 2; p<pmax ; p += psize){
    for (Double_t t = tmin + tsize / 2; t<tmax ; t += tsize){
      // calculation of theta
      Double_t x = (-zprojection)
	*TMath::Cos(t * TMath::DegToRad())*TMath::Sin(p * TMath::DegToRad());
      Double_t z = (zprojection)
	*TMath::Cos(t * TMath::DegToRad())*TMath::Cos(p * TMath::DegToRad());
      Double_t y = (-zprojection)
	*TMath::Sin(t * TMath::DegToRad());
      TVector3 vscreen(x, y, z);
      vscreen += camera;

      TVector3 v12 = (fXint[fOrder[1]]-fXint[fOrder[0]]).Unit(); 
      TVector3 vin = (fXint[fOrder[0]] - vscreen).Unit();
      Double_t theta = TMath::ACos(v12*vin) * TMath::RadToDeg();

      Double_t theta0=gI::Math::Theta0(e0,edep1);
      Double_t w0 = gI::Math::Gweight0(theta, theta0, width);
      h->Fill(p, t, w0);
      // std::cout << "Cones are backprojected." << std::endl;
    }
  }

}

////// private

//// clustering
void gI::Recon::MakeHitCube(gI::MC &mc){
  // loop for tracks
  /*
  for (Int_t i=0;i<mc.Ntrack();i++) {
    TVector3 x=mc.GetTrackPos(i);
    Int_t id=GetPixelID(x);
    std::vector<Int_t>::iterator it=HitPixelIterator(id); 
    if (IsHitPixel(it)) { // hit
      Int_t index = HitPixelIteratorToIndex(it); 
      // not use HitPixelIndex here to avoid overhead of find algorithm
      fPixelEdep[index] += mc.trackEdep->at(i);
    } else {
      fHitPixelID.push_back(id);
      fPixelEdep.push_back(mc.trackEdep->at(i));
    }
  }
  // erase if below threshold
  while (true) {
    Double_t hit_threshold=fHitThreshold;
    std::vector<Double_t>::iterator it = 
      std::find_if(fPixelEdep.begin(),fPixelEdep.end(), 
		   [hit_threshold](Double_t edep){return edep < hit_threshold;}); // fHitThreshold or IsAboveThreshold cannot be used directly for lambda
    if  (it == fPixelEdep.end()) break; // not find
    Int_t index = it - fPixelEdep.begin();
    fPixelEdep.erase(it);
    fHitPixelID.erase(fHitPixelID.begin()+index);
  }
  */
}

void gI::Recon::FindCluster(Int_t id){
  //  if (IsCluster(id)) return; 
  // to avoid overhead of STL find, I do not use IsCluster
  // if the pixel has been already analyzed in the previous runs of calcClustSize, the process stops immediately.     
  std::vector<Int_t>::iterator it= HitPixelIterator(id);
  if (!IsHitPixel(it)) return;
  if (IsClusterIndex(HitPixelIteratorToIndex(it))) return;
  // search neighboring pixels until we cannot find anymore
  std::vector<Int_t> clustpixel;
  clustpixel.push_back(id); // push the pixel which we start with
  Int_t current_pixel_id = 0;
  while (current_pixel_id < (int)clustpixel.size()) { 
    // if current_pixel_id == clust_pixel.size(), i.e., any new pixel cannot be found by investigating neighboring pixels, we exit analysis
    std::vector<Int_t> neighbors;
    GetAdjacentPixels(clustpixel[current_pixel_id], neighbors );
    for (unsigned int i=0;i<neighbors.size();i++) {
      // judge if the pixel has been already assiged
      Bool_t is_cluster=false; 
      for (unsigned int j=0;j<clustpixel.size();j++) {
	is_cluster = (neighbors[i] == clustpixel[j]);
	if (is_cluster) break;//if an assigned pixel is found, exit immediately
      } // for j
      if (!is_cluster && IsHitPixel(neighbors[i]))
	clustpixel.push_back(neighbors[i]);
    } // for i
   current_pixel_id ++;// starting pixel moves to the next pixel in clustpixel
  } // while
  // fill cluster map                                                  
  Int_t clustid=fClusterSize.size(); // current number of clusters found, first cluster is assigned as 0
  for (unsigned int i=0;i<clustpixel.size();i++)
    // clustpixel is always hit pixel.
    fClusterID[HitPixelIndex(clustpixel[i])]=clustid; // SetClusterID must be called before this
  fClusterSize.push_back(clustpixel.size());
}

void gI::Recon::SetClusterID(){
  // after MakeHitCube
  fClusterID.assign(NhitPixel(),kNotCluster);
}

std::vector<Int_t>::iterator gI::Recon::HitPixelIterator(Int_t pixel_id){
  return find(fHitPixelID.begin(), fHitPixelID.end(), pixel_id) ;
}

Bool_t gI::Recon::IsHitPixel(std::vector<Int_t>::iterator it){
  return it != fHitPixelID.end();
}

Int_t gI::Recon::HitPixelIndex(Int_t pixel_id){
  // HitPixelIterator includes STL find
  return HitPixelIteratorToIndex(HitPixelIterator(pixel_id));
}

Int_t gI::Recon::HitPixelIteratorToIndex(std::vector<Int_t>::iterator it){
  return it - fHitPixelID.begin();
}

Bool_t gI::Recon::IsClusterIndex(Int_t index){
  return fClusterID[index] != kNotCluster;
}


/*
{
 double x = 0.;
 double y = 0.;

 //, calc image center                                                            
 for (unsigned int i=0;i<clustpixel.size();i++) {
   int clust_ix,clust_iy;
   pixelID2ixiy(clustpixel[i],clust_ix,clust_iy);
   fClustMap[clust_iy][clust_ix]=clustnum;
   x += (double) clust_ix ;
   y += (double) clust_iy ;
 }
 x /= (double)clustpixel.size();
 y /= (double)clustpixel.size();
 //double pos[] = {x,y};                                                                                                                                 
 fClustSize.push_back(clustpixel.size()); // add the size of the new cluster                                                                             
 fClustCenterPosX.push_back( x );
 fClustCenterPosY.push_back( y );
}
*/
