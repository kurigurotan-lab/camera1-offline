/*************************************************************************
Author: Hideaki Katagiri    28/01/2021
Abstract class of the detector geometory used in the analysis
using ROOT geometry

 *************************************************************************/
 
#ifndef gI_Exp_Included
#define gI_Exp_Included

#include <vector>

#include "TGeoManager.h"
#include "TString.h"
#include "Rtypes.h"
#include "TF1.h"
#include "TGeometry.h"
#include "TList.h"

#include "gImc.h"
#include "gIIP.h"
#include "gIrecon.h"


/* technical information not for users
   Default units in ROOT geometry
   Angle : degree
   Length : cm 

format see TMath in ROOT
 constexpr is calculated when compiling => for speedup, but cannot use it by old C++

If you define functions like constants for example, you have to add "inline". Otherwise, you will get a compile error like 
   multiple definition of ...
   collect2: ld returned 1 exit status

*/

namespace gI {
  
  class Exp {
  public:
    // constructor
    Exp(){      
      fGeom = new TGeoManager("gIgeomGeoManager","TGeoManager created by gIgeom");
      fIsRecon=false;
    };

    // destructor
    ~Exp(){
      delete fGeom;
      fDrawExpMCtrackImageList.Delete();
    }; // for some reason, using TGeoManager as a static variable gives a segmentation fault when exiting. So I dynamically generate an object.    
    
    // A user define these virtual functions 
    // in a derived class, which is prepared by the user
    virtual void SetGeom(Bool_t IsVerbose=false); // The definition of SetGeom() in gIgeom.cc is an example. If you want to adopt different configuration, you should define SetGeom() in userExp.cc. If you want to use different arguments, you can define SetGeom(different arguments) in userExp.h
    
    virtual void MCtrackEdepToPixelEdep(MC &mc); // virtual functions (not pure), which can be defined in userExp.cc, mc is assumed to have a event data, which is acheived by mc.GetEntry(ievent) 
    virtual void Clear(){
      SetWorldSize(0.); 
      SetFrontCenter(0.,0.,0.);
      SetNxNyNz(0,0,0);
      SetPixelSize(0.);
      fEdep.clear();
    };
    
    ////// GeoManager
    TGeoManager * GetGeoManager() { return fGeom;}; 
    
    // frequently used methods are redefined here. 
    // Through GetGeoManager(), you can access all methods
    // defined in TGeoManager
    void SetGeoManagerNameTitle(const TString name, const TString title){ 
      fGeom->SetNameTitle(name.Data(),title.Data());
    };
    TGeoVolume*  GetTopVolume() const { 
      // after SetTopVolume in SetGeom
      return fGeom->GetTopVolume();
    }
    void SetTopVisible(){ fGeom->SetTopVisible();}
    
    //////
    // accesories
    // world
    virtual Double_t WorldSize(){ return fWorldSize;}
    //
    virtual Double_t FrontCenterX(){ return fFrontCenter.X();}
    virtual Double_t FrontCenterY(){ return fFrontCenter.Y();}
    virtual Double_t FrontCenterZ(){ return fFrontCenter.Z();}
    // pixel
    virtual Double_t PixelSize(){ return fPixelSize;}
    virtual Int_t Nx(){ return fNx;}
    virtual Int_t Ny(){ return fNy;}
    virtual Int_t Nz(){ return fNz;}
    virtual Int_t Npixel(){ return Nx()*Ny()*Nz();}
    virtual Int_t PixelID(Int_t ix,Int_t iy,Int_t iz) 
    { return ix + Nx()*iy + Nx()*Ny()*iz;}
    virtual Double_t PixelX(Int_t pixel_id){
      return ((Double_t)Ix(pixel_id)-(Double_t)Nx()/2.+0.5)
	*PixelSize()+FrontCenterX();
    }
    virtual Double_t PixelXmin(){return -(Double_t)Nx()/2.*PixelSize()+FrontCenterX();}
    virtual Double_t PixelXmax(){return (Double_t)Nx()/2.*PixelSize()+FrontCenterX();}
    virtual Double_t PixelY(Int_t pixel_id){
      return ((Double_t)Iy(pixel_id)-(Double_t)Ny()/2.+0.5)
	*PixelSize()+FrontCenterY();
    }
    virtual Double_t PixelYmin(){return -(Double_t)Ny()/2.*PixelSize()+FrontCenterY();}
    virtual Double_t PixelYmax(){return (Double_t)Ny()/2.*PixelSize()+FrontCenterY();}
    virtual Double_t PixelZ(Int_t pixel_id){
      return ((Double_t)Iz(pixel_id)+0.5)*PixelSize()+FrontCenterZ();
    }
    virtual Double_t PixelZmin(){return FrontCenterZ();}
    virtual Double_t PixelZmax(){return (Double_t)Nz()*PixelSize()+FrontCenterZ();}
    virtual TVector3 PixelPos(Int_t pixel_id){
      return TVector3(PixelX(pixel_id),PixelY(pixel_id),PixelZ(pixel_id));
    }
    virtual void PixelIDToIxIyIz(Int_t pixel_id, 
			 Int_t &ix, Int_t &iy, Int_t &iz);
    virtual Bool_t IsCorrectIxIyIz(Int_t ix, Int_t iy, Int_t iz);
    virtual Int_t Ix(Int_t pixel_id);
    virtual Int_t Iy(Int_t pixel_id);
    virtual Int_t Iz(Int_t pixel_id);
    virtual Double_t Edep(Int_t ipixel) { 
      if (IsCorrectIpixel(ipixel)) return fEdep.at(ipixel);
      else return 0.;
    }
    //// for geometry
    virtual const char * PixelName(){return fPixelName.Data();}
    virtual const char * TopName(){return fTopName.Data();}
    virtual const char * DetectorName(){return fDetectorName.Data();}
    virtual const Int_t DetectorNodeID(){return fDetectorNodeID;}
    virtual const char * ExpIPName(){return fMCtrackName.Data();}
    virtual const char * MCtrackName(){return fExpIPName.Data();}

    ////
    // world
    virtual void SetWorldSize(Double_t size) { fWorldSize = size; } // cm
    // detector 
    virtual void SetFrontCenter(Double_t x,Double_t y,Double_t z){
      fFrontCenter.SetXYZ(x,y,z);
    }
    // pixel
    virtual void SetNxNyNz(Int_t nx,Int_t ny, Int_t nz){
      fNx = nx;
      fNy = ny;
      fNz = nz;
    };
    virtual void SetPixelSize(Double_t size){ fPixelSize = size; } // cm
    virtual void SetEdep(Int_t ipixel, Double_t edep) {
      if (IsCorrectIpixel(ipixel)) fEdep.at(ipixel)=edep;
    }
    virtual void AddEdep(Int_t ipixel, Double_t edep) {
      if (IsCorrectIpixel(ipixel)) fEdep.at(ipixel) += edep;
    }
    virtual void SetPixelName(const char * name) { fPixelName = name;}
    virtual void SetTopName(const char * name) { fTopName = name;}
    virtual void SetDetectorName(const char * name) { fDetectorName = name;}
    virtual void SetDetectorNodeID(const Int_t id) { fDetectorNodeID = id;}
    virtual void SetExpIPName(const char * name) { fExpIPName = name;}
    virtual void SetMCtrackName(const char * name) { fMCtrackName = name;}

    ///

    virtual Bool_t IsCorrectIpixel(Int_t ipixel) {
      return ipixel >= 0 && ipixel < Npixel();
    }
    
    //// analysis
    // pixel data => IP
    virtual void EnergyDispersion(TF1 *eres); // convolution of energies for all pixels. eres is the function of the energy resolution vs true energy
    virtual void SetPixelThreshold(Double_t threshold) {fPixelThreshold = threshold ;} 
    virtual Double_t PixelThreshold() {return fPixelThreshold;}
    virtual Bool_t IsHit(Int_t ipixel) { return Edep(ipixel) > PixelThreshold(); } 
    virtual Int_t Nhits(){ 
      Int_t nhit=0;
      for (Int_t i=0;i<Npixel();i++)
	if (IsHit(i)) nhit++;
      return nhit;
    }
    virtual void HitPixelToIP(Double_t threshold); // SetPixelThreshold is called internally;
    virtual IP & GetIP(){ return fIP; }

    // reconstruction
    virtual void InitRecon(){
      if (IsRecon()) delete fRecon;
      fRecon = new Recon(GetIP());
      fIsRecon=true;
    }
    virtual Bool_t IsRecon(){return fIsRecon;}
    virtual Recon & GetRecon(){ return *fRecon;}

    // visualization of exp and MC data
    virtual TGeometry* GetExpIPGeometry(const char * geometry_name="ExpIP",
				const Color_t color=kRed); // important: you must delete after using pointer. Without deletion, it leads to memory leak. 
    virtual TGeometry* GetMCtrackGeometry(MC &mc,const char * geometry_name="MCtrack", const Double_t edep_to_radius=1.,const Color_t color=kBlue); // edep to radius (cm/MeV) // important: you must delete after using pointer. Without deletion, it leads to memory leak. 

    virtual void DrawExpMCtrackImage(MC &mc, const char *axis="XZ",Double_t edep_to_radius=1.,const Color_t exp_color=kRed,const Color_t mcip_color=kGreen,const Color_t mctrack_color=kBlue,Float_t arrow_size=0.02); // axis option is XZ or YZ, you need to prepare for pad and axis by yourself

  protected:
    ////////// inherited to user geometry
    ////// GeoManager
    TGeoManager *fGeom;
    
    // world
    Double_t fWorldSize;  // full size, in cm   
    //
    TVector3 fFrontCenter; // the position of the center of the front plane
    // pixel
    Int_t fNx;
    Int_t fNy;
    Int_t fNz;
    Double_t fPixelSize ; // full size, in cm   
    TString fPixelName;
    TString fTopName;
    TString fDetectorName;
    Int_t fDetectorNodeID;
    TString fExpIPName;
    TString fMCtrackName;
    std::vector<Double_t> fEdep; // energy deposit of each pixel
    void InitEdep(){ fEdep.assign(Npixel(),0.);} // set 0 to all pixels

    Double_t fPixelThreshold;
    IP fIP;// IP=interaction point

    Recon *fRecon;
    Bool_t fIsRecon;

    TList fDrawExpMCtrackImageList;

  private:
    
  };
}

#endif
