/*************************************************************************
Author: Hideaki Katagiri    09/04/2019 
Modified 21/01/2021

Reconstruction including the determination of the order of interactions, 
projection, electron tracking, clustering analysis, etc.

 *************************************************************************/
 
#ifndef gI_Recon_Included
#define gI_Recon_Included

#include "gImath.h"
#include "gImc.h"
#include "gIIP.h"

#include <vector>

#include "TVector3.h"
#include "TLorentzVector.h"
#include "TF1.h"
#include "TF3.h"
#include "TH2D.h"
#include "Rtypes.h"

/* technical information for users
   Unit of energy : MeV
   Angle : degree for arguments 
   Length : mm, the same as Geant4 => cm in ROOT, we use cm

   basic functions for reconstruction is given in gImath.h

technical information for developers
format: roughly follow ROOT, see TMath, etc. in ROOT
 constexpr is calculated when compiling => for speedup, but cannot use it by old C++
If you define functions like constants for example, you have to add "inline". Otherwise, you will get a compile error like 
   multiple definition of ...
   collect2: ld returned 1 exit status

*/

namespace gI {
  
  class Recon : public IP {
  public:
    // constructor
    Recon(){};
    Recon(Double_t true_primary_gamma_e, MC &mc){
      SetTruePrimaryGammaE(true_primary_gamma_e);
      ReadMC(mc);//
    };
    Recon(IP &exp_ip){SetExpIP(exp_ip);};
    Recon(IP &exp_ip, Double_t assumed_primary_gamma_e) {
      // if you want is_known_e=true, this is used for the estimation of the order at candidate first interaction point.
      SetExpIP(exp_ip);
      SetTruePrimaryGammaE(assumed_primary_gamma_e);
    };
    // destructor
    ~Recon(){};
    
    //// read in constructor
    void SetTruePrimaryGammaE(Double_t true_primary_gamma_e) {
      fTruePrimaryGammaE=true_primary_gamma_e;
    }
    void ReadMC(MC &mc); // after SetTruePrimaryGammaE()
    void SetExpIP(IP &exp_ip);
    void Clear(); // clear private members, datatype, read in ReadMC
    //// accessories
    // datatype
    inline bool IsMC() { return fDatatype == fDatatypeMC ; }
    inline bool IsExp() { return fDatatype == fDatatypeExp ; }
    //
    // inline Int_t Nint(){ return fNint;} // inherited from Exp
    // after ReadMC, No. Compton + Photoabsorption (if there is) 
    inline Bool_t IsPhotoAbs() { return fIsPhotoAbs;} // after ReadMC
    inline Double_t TotalEdep(){ return fTotEdep;} // after ReadMC
    
    //// find orders of interaction
    bool FindOrder(TF1 *eres, TF3 *xres, Bool_t is_known_e=false, Int_t k=5, Bool_t is_kn=true);
    Double_t GetOrderProb(std::vector<Int_t> order, TF1 *eres, TF3 *xres, Bool_t is_known_e=false, Int_t k=5, Bool_t is_kn=true, Int_t ntimes=1000,  Int_t nbin=100); 
    // invoked in findOrder(), ntimes is number of trials 
    // with energies and positions, which are randomized by eres and xres
    // eres is the energy resolution (sigma) as a function of energy (MeV),
    //    which is used for randomizing energy assuming Gaussian distribution
    //    ex. TF1 Eres("eres","TMath::Sqrt(30.*x)/30.",0.,10.);
    //       // Energy resolution estimated by CALET, 
    //       // 6p.e./MIP, 2MeV/g cm^-2 => ~ 6p.e./0.2MeV => N=30p.e. (E/MeV) 
    // xres is the probability density function of position determination
    //    ex.
    //    TF3 *Xres=new TF3("xres",
    //        gI::Math::Gaus3D,-10.,10.,-10.,10.,-10.,10.,3);
    //    // isotropic 3D Gaussian distribution in mm, 
    //    // if range is too large, say 1000., 
    //    //it does not work for some reason. It depends on XresSigma.
    //	  //   const Double_t XresSigma = 1.; // in mm
    //    If you want to consider energy dependence, 
    //    you can add it to the parameter of your function.
    //    you can check whether it works properly by using
    //    gI::Math:: void CheckXres(TF3 *xres), which dumps 
    //            the result of GetRandom3.
    //    is_known_e : whether you assume primary energy of gamma ray or not
    //    k : maximum number of interactions used for speed up.
    //        If you want to use all information, set k >= Nint
    //    nbin is used for PDFs of cos(theta)
    Bool_t IsCorrectOrder(); // after find order. Compare the resulting order with true order from MC
    Bool_t IsCorrectOrderFirstThreeTerms();// The same as IsCorrectOrder(), but only first three terms are compared (they are important for reconstruction of energy and arrival direction)
    Double_t E0(); // after findOrder, reconstruct energy using the obtained order, if MC, this uses true energy 
    Double_t E0Convolve(TF1 *eres, TF3 *xres); // after findOrder, reconstruct energy using the obtained order and convolved energies and positions assuming data are simulations. If you use Convolve(), you should use E0().
    Double_t EdepOrder(Int_t iorder){ return Edep(fOrder[iorder]);} // Energy deposit of i-th interaction. order must be estimated 
    Double_t EdepTruth(Int_t iorder); // MC true energy deposit of i-th interaction.
    void Convolve(TF1 *eres, TF3 *xres); // convolution for MC data
    Double_t CosTheta0(Bool_t is_known_e=false); // after findOrder. If you use this after Convolve(), you can get cos (theta) after convolution of detector response.

    //// clustering
    void MakeClusterCubeFromMC(Double_t threshold, Double_t pixel_size,
			       TVector3 detector_offset,
			       Int_t nx, Int_t ny, Int_t nz,gI::MC &mc);
    // arguments
    // threshold : the threshold of hit pixel in MeV to be set
    // pixel_size : this algorithm carries out 
    //              coasegraining with this pixel size.
    // offset : offset of the center of the detector front from the origin
    //          of the coordinates used in the simulation
    // nx, ny, nz : number of pixels for x,y,z axes
    //         (nx/2,ny/2,0) corresponds to the offset position.
    //         incident particle enters from z < 0
    //         so detector is asumed to be located with z >=0.
    // Attention: when you use this, vertex infomations such as fXint, fEdep 
    // and fNint used for the analysis such as determination of ordring 
    // are replaced. They can be refined by the following analysis such as
    // electron tracking.
    void SetThreshold(Double_t threshold){
      // invoked in MakeClusterCube
      // set the threshold of hit pixel in MeV
      fHitThreshold=threshold;
    }; 
    void ClearClusterCube(); // invoked in MakeClusterCube 
    void SetPixelCoordinate(Double_t pixel_size, TVector3 offset, 
			    Int_t nx, Int_t ny, Int_t nz){
      // invoked in MakeClusterCube 
      fPixelSize=pixel_size;
      fPixelOffset=offset;
      fPixelNx = nx;
      fPixelNy = ny;
      fPixelNz = nz;
      fNpixel = nx * ny * nz;
    }
    Int_t Npixel(){ return fNpixel;};  // after SetPixelCoordinates
    Int_t NhitPixel() { return (Int_t) fHitPixelID.size();} 
    // after MakeClusterCube
    Int_t GetPixelID(TVector3 pos); // after SetPixelCoordinates
    Bool_t IsAboveThreshold(Double_t edep){ 
      // after MakeClusterCube (SetThreshold)
      return edep > fHitThreshold;
    };
    Bool_t IsHitPixel(Int_t pixelid);
    Bool_t IsCluster(Int_t pixelid);
    void GetAdjacentPixels(Int_t pixel_id, std::vector<int> &neighbors_ids);
    void PixelIDToIxIyIz(Int_t pixel_id, Int_t &ix, Int_t &iy, Int_t &iz);
    // after SetPixelCoordinate
    // pixel_id =  iz*fPixelNx*fPixelNy + iy*fPixelNx + ix
    Int_t IxIyIzToPixelID(Int_t ix, Int_t iy, Int_t iz);
    // after SetPixelCoordinate
    Bool_t IsCorrectIxIyIz(Int_t ix, Int_t iy, Int_t iz);
    // after SetPixelCoordinate
    Int_t ClusterSize(Int_t cluster_id);
    Int_t NCluster() { return (Int_t) fClusterSize.size(); }





    ////// projections
    void BackProjConeAllsky(TH2D *h, Double_t zprojection, TVector3 camera,
			 Double_t width, Bool_t is_known_e=false);
    // bin size, ranges are given by histogram    
    // zprojection is assumed to be negative      
    // camera is offset position of camera, corresponding to theta.
    // width is the sigma of Gaussian for cone reconstruction
    // if is_known_e is true, known (assumed) primary gamma ray energy is used
    // for reconstruction
    // this projection is used for gI allsky monitor

  private:
    
    Int_t fDatatype; // see private constant
    Double_t fTruePrimaryGammaE; // MeV
    //    Int_t fNint; // number of interactions, inherited from Exp 
    Bool_t fIsPhotoAbs; // whether there is an photo-absorption in an event
    Int_t fK;// maximum number of interactions actually used for speed up.
    //    std::vector<TVector3> fXint; // position of interactions, inherited from Exp 
    std::vector<TLorentzVector> fScatGam; // 4-dim vector of scattered gamma
    // std::vector<Double_t> fEdep; // energy deposition in a scatterer, inherited from Exp 
    Double_t fTotEdep; // total energy deposition in a scatterer
    // for estimation of orders
    std::vector<Int_t> fOrder; // order of interactions for maximum probability
    Bool_t fIsConvolve;
    // clustering
    Double_t fHitThreshold; // threshold of hit pixel in MeV
    std::vector<Int_t> fHitPixelID;
    std::vector<Double_t> fPixelEdep;
    std::vector<Int_t> fClusterID;
    std::vector<Int_t> fClusterSize;
    Double_t fPixelSize;
    TVector3 fPixelOffset;     // position of the center of the detector front 
    Int_t fPixelNx, fPixelNy, fPixelNz; //number of pixels for x,y,z axes
    Int_t fNpixel; // Nx * Ny * Nz
    //// clustering, not implemented?
    void MakeHitCube(gI::MC &mc);
    void FindCluster(Int_t pixel_id);
    void SetClusterID(); // after MakeClusterCube
    std::vector<Int_t>::iterator HitPixelIterator(Int_t pixel_id);
    Bool_t IsHitPixel(std::vector<Int_t>::iterator it);
    Int_t HitPixelIndex(Int_t pixel_id);
    Int_t HitPixelIteratorToIndex(std::vector<Int_t>::iterator it);
    Bool_t IsClusterIndex(Int_t index);

    //// private constant
    // data type
    static const int fDatatypeNotSet=0;
    static const int fDatatypeMC=1;
    static const int fDatatypeExp=2;
    void SetDatatypeMC() { fDatatype = fDatatypeMC ;}
    void SetDatatypeExp() { fDatatype = fDatatypeExp ;}
    void ClearDatatype() { fDatatype = fDatatypeNotSet ;}


  };

}

#endif
