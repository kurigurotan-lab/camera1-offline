/*
Author: Hideaki Katagiri 28/01/2021

gIexp
Encapsulate gI::Exp routines.

*/

#include <iostream>
#include <string>

#include "Rtypes.h"

#include "TGeoMaterial.h"
#include "TGeoMedium.h"
#include "TGeoNode.h"
#include "TSPHE.h"
#include "TBRIK.h"
#include "TROOT.h"
#include "TBox.h"
#include "TEllipse.h"
#include "TArrow.h"

#include "gImath.h"
#include "gIexp.h"

void gI::Exp::SetGeom(Bool_t IsVerbose){ 
  if (IsVerbose) 
    std::cout << "Verbose mode in gI::Exp::SetGeom()." << std::endl;
  Clear();
  //// configurations
  // world
  SetWorldSize(100.); // full size, in cm
  //
  SetFrontCenter(0.,0.,0.);
  // replicas
  SetNxNyNz(4,4,4);
  SetPixelSize(1.); // full size, in cm
  SetPixelName("CsICube");
  SetTopName("Top");
  SetDetectorName("Detector");
  SetDetectorNodeID(1);
  if (IsVerbose) {
    std::cout << "World size (cm; full size):" << WorldSize() << std::endl;
    std::cout << "Center of the detector front (cm) (x,y,z):" 
	      << FrontCenterX() << " " 
	      << FrontCenterY() << " " 
	      << FrontCenterZ() << " " 
	      << std::endl;
    std::cout << "Nx, Ny, Nz :" 
	      << Nx() << " " << Ny() << " " << Nz() << std::endl;
    std::cout << "Pixel size (cm):" << PixelSize() << std::endl;
    std::cout << "Geometry top name :" << TopName() << std::endl;
    std::cout << "Geometry pixel name :" << PixelName() << std::endl;
  }
  // init energy deposit
  InitEdep();

  //
  TGeoManager *geom=GetGeoManager();// inherited from gIgeom
  // dummy material,medium
  TGeoMaterial *mat = new TGeoMaterial("Vacuum",0,0,0);
  TGeoMedium   *med = new TGeoMedium("Vacuum",1,mat);
  // top volume (world = master reference system (MARS))
  TGeoVolume *top=geom->MakeBox(TopName(),med,
				WorldSize()/2.,WorldSize()/2.,WorldSize()/2.);
  geom->SetTopVolume(top);
  // detectors made from replica
  TGeoVolumeAssembly *det=geom->MakeVolumeAssembly(DetectorName()); // virtual volume for grouping
  top->AddNode(det,DetectorNodeID()); 
  TGeoVolume *cube = geom->MakeBox(PixelName(), med,
				   PixelSize()/2.,PixelSize()/2.,PixelSize()/2.);
  for (Int_t ix=0;ix<Nx();ix++) {
    for (Int_t iy=0;iy<Ny();iy++) {
      for (Int_t iz=0;iz<Nz();iz++) {
	Int_t pid=PixelID(ix,iy,iz);
	det->AddNode(cube, pid,
		     new TGeoTranslation(PixelX(pid),PixelY(pid),PixelZ(pid)));
	
	if (IsVerbose) {
	  std::cout  << "(ix, iy, iz) = " << ix << " " << iy << " " << iz
		     << " pixel id = " << pid << " position (x,y,z) (cm) is " 
		     << PixelX(pid) << " " 
		     << PixelY(pid) << " " 
		     << PixelZ(pid) << std::endl;
	}
	
      }
    }
  }
  geom->CloseGeometry();
}

void gI::Exp::MCtrackEdepToPixelEdep(MC &mc){
  Bool_t isDebug=false;
  //
  InitEdep();
  TGeoManager *geom=GetGeoManager();// inherited from gIgeom
  if (isDebug) std::cout << "Ntrack = " << mc.Ntrack() << std::endl;
  for (Int_t itrack=0; itrack<mc.Ntrack(); itrack++) {
    TVector3 pos=mc.GetTrackPos(itrack);
    TGeoNode *node=geom->FindNode(pos.X(),pos.Y(),pos.Z());
    if (isDebug)
      std::cout << "In MC, itrack = " << itrack << " pos (x, y, z) " <<
	pos.X() << " " <<  pos.Y() << " " << pos.Z() << std::endl;
    if (geom->IsOutside()) {
      std::cout << "Warning in gI::Exp::ConvertMCToExp. A track position is outside the world defined in userExp. You should edit SetGeom() in userExp.cc to enlarge world and reanalysis." << std::endl;
    } else {
      if (isDebug)
	std::cout << "In MC track, itrack " << itrack << " edep " << mc.GetTrackEdep(itrack) << " node number (ipixel?) "<<  node->GetNumber() 
		  << " node name " << node->GetVolume()->GetName()
		  << " pixel name " <<  PixelName() << std::endl; 
      if (strcmp(node->GetVolume()->GetName(), PixelName()) == 0 ) {
	// if track is within the detector
	Int_t ipixel=node->GetNumber();
	AddEdep(ipixel,mc.GetTrackEdep(itrack));
	if (isDebug)
	  std::cout << "In MC track to IP ipixel " << ipixel << " edep " << mc.GetTrackEdep(itrack) << std::endl; 
      } // if
    } //  if
  } // for
  if (isDebug) std::cout << "End of MC track" << std::endl;
}

void gI::Exp::PixelIDToIxIyIz(Int_t pixel_id,
				   Int_t &ix, Int_t &iy, Int_t &iz){
  // after SetNxNyNz
  //   Int_t PixelID(Int_t ix,Int_t iy,Int_t iz)
  //  { return ix + Nx()*iy + Nx()*Ny()*iz;}
  ix = pixel_id % Nx();
  iy = ((pixel_id - ix) / Nx()) % Ny();
  iz = (((pixel_id - ix) / Nx()) - iy) / Ny();
  if (!IsCorrectIxIyIz(ix,iy,iz)) {
    std::cout << "Warning gI::Exp::PixelIDToIxIyIz. The argument pixel_id is out of the defined pixel region." << std::endl;
  }
}

Bool_t gI::Exp::IsCorrectIxIyIz(Int_t ix, Int_t iy, Int_t iz){
  // after SetNxNyNz
  return ix >= 0 && ix < Nx() 
                         && iy >= 0 && iy < Ny() 
                                            && iz >= 0 && iz < Nz();
}

Int_t gI::Exp::Ix(Int_t pixel_id){
  Int_t ix,iy,iz;
  PixelIDToIxIyIz(pixel_id,ix,iy,iz);
  return ix;
}

Int_t gI::Exp::Iy(Int_t pixel_id){
  Int_t ix,iy,iz;
  PixelIDToIxIyIz(pixel_id,ix,iy,iz);
  return iy;
}

Int_t gI::Exp::Iz(Int_t pixel_id){
  Int_t ix,iy,iz;
  PixelIDToIxIyIz(pixel_id,ix,iy,iz);
  return iz;
}

void gI::Exp::EnergyDispersion(TF1 *eres){
  for (Int_t ipixel=0;ipixel<Npixel();ipixel++) {
    Double_t true_edep=Edep(ipixel);
    fEdep.at(ipixel)= gI::Math::DispersionGaus(true_edep,eres->Eval(true_edep));
  }
}

void gI::Exp::HitPixelToIP(Double_t threshold){
  SetPixelThreshold(threshold);
  fIP.Clear();
  for (Int_t ipixel=0;ipixel<Npixel();ipixel++)
    if (IsHit(ipixel)) fIP.PushBack(PixelPos(ipixel),Edep(ipixel));
}


TGeometry* gI::Exp::GetExpIPGeometry(const char * geometry_name, const Color_t color) {
  Bool_t isDebug = true;
  SetExpIPName(geometry_name);
  TGeometry *expip=new TGeometry(ExpIPName(),"Geometry of experimental IP");

  TString cube_name=geometry_name;
  cube_name += "_pixel"; // might conflict if using the same name
  TBRIK *pixel_shape = new TBRIK(cube_name.Data(),cube_name.Data(),"Vacuum",
				 PixelSize()/2.,PixelSize()/2.,PixelSize()/2.);
  pixel_shape->SetLineColor(color);

  for (Int_t ipixel=0; ipixel<Npixel(); ipixel++) {
    if (IsHit(ipixel)) {
      const char *name=Form("pixel%d",ipixel);
      expip->Node(name,name,cube_name.Data(), 
		  PixelX(ipixel),
		  PixelY(ipixel),
		  PixelZ(ipixel));
      if (isDebug)
	std::cout << "Pixel ID: " << ipixel
		  << "(x,y,z) = " << PixelX(ipixel) << " " << PixelY(ipixel) << " " << PixelZ(ipixel) << std::endl;
    }
  } // for
  return expip;
  }

TGeometry* gI::Exp::GetMCtrackGeometry(MC &mc, const char * geometry_name, Double_t edep_to_radius, const Color_t color) {
  // edep to radius (cm/MeV) 
  // Since the geometry of the detector is closed, we must create new geometry.
  // If we dare to create it in the existing geometry through GeoManager, FindNode method fails.

  SetMCtrackName(geometry_name);
  TGeometry *mctrack=new TGeometry(MCtrackName(),"Geometry of MC track");
  for (Int_t itrack=0; itrack<mc.Ntrack(); itrack++) {
    const char *name=Form("edep%d",itrack);
    TSPHE *edep_shape = new TSPHE(name,name,"Vacuum",
				  0.,mc.GetTrackEdep(itrack)*edep_to_radius,
				  0.,360,0.,360.);
    edep_shape->SetLineColor(color);
    TVector3 pos=mc.GetTrackPos(itrack);
    mctrack->Node(name,name,name, pos.X(),pos.Y(),pos.Z());
  } // for
  
  return mctrack;
}

void gI::Exp::DrawExpMCtrackImage(MC &mc, const char *axis,
				      Double_t edep_to_radius,
				      const Color_t exp_color, 
				      const Color_t mcip_color,
				      const Color_t mctrack_color,
				      Float_t arrow_size){
  // axis option is XZ or YZ, you need to prepare for pad and axis by yourself
  Bool_t isDebug=false;

  Bool_t isYZ=false;
  if (strcmp(axis,"YZ") == 0) isYZ=true;
  TList *list=&fDrawExpMCtrackImageList;

  if (isDebug) std::cout << "No. tracks " << mc.Ntrack() << std::endl;
  for (Int_t itrack=0; itrack<mc.Ntrack(); itrack++) {
    TVector3 pos=mc.GetTrackPos(itrack);
    Double_t x0;
    if (isYZ) x0=pos.Y();
    else x0=pos.X();
    TEllipse *circle=new TEllipse(x0, pos.Z(), mc.GetTrackEdep(itrack)*edep_to_radius);
    circle->SetFillColor(mctrack_color);
    circle->SetLineStyle(0);
    circle->Draw("same");
    list->Add(circle);
  } // for
  
  //exp
  if (isDebug) std::cout << "No. hits " << Nhits() << std::endl;
  for (Int_t ipixel=0; ipixel<Npixel(); ipixel++) {
    if (IsHit(ipixel)) {
      Double_t x0;
      if (isYZ) x0=PixelY(ipixel);
      else x0=PixelX(ipixel);
      TBox *box=new TBox(x0-PixelSize()/2., PixelZ(ipixel)-PixelSize()/2.,
			 x0+PixelSize()/2., PixelZ(ipixel)+PixelSize()/2.);
      box->SetLineColor(exp_color);
      box->SetFillStyle(0);
      box->Draw();
      list->Add(box);
    }
  } // for

  // MC IP
  TVector3 ip[mc.Nint()+1];
  if (mc.Nint() > 0) 
    ip[0].SetXYZ(mc.GetComptonScatPos(0).X(),
		 mc.GetComptonScatPos(0).Y(),
		 -1.); // incident position
  for (Int_t i=0;i<mc.Nint()-1;i++)
    ip[i+1] = mc.GetComptonScatPos(i);
  if (mc.IsPhotoAbs()) ip[mc.Nint()] = mc.GetPhotoAbsPos();
  else ip[mc.Nint()] = mc.GetComptonScatPos(mc.Nint()-1);
  
  for (Int_t i=0;i<mc.Nint();i++) {
    Double_t x0,x1;
    if (isYZ) {
      x0=ip[i].Y();
      x1=ip[i+1].Y();
    } else {
      x0=ip[i].X();
      x1=ip[i+1].X();
    }
    TArrow *arrow=new TArrow(x0,ip[i].Z(),x1,ip[i+1].Z(),arrow_size,"|>");
    arrow->SetFillColor(mcip_color);
    arrow->SetLineColor(mcip_color);
    arrow->SetLineWidth(2);
    if (i == mc.Nint()-1 && mc.IsPhotoAbs()) arrow->SetFillColor(kRed);
    arrow->Draw();
    list->Add(arrow);
  }
}
