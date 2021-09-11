/*
Author: Hideaki Katagiri 18/01/2021
Modified on 28/01/2021

UserExp
Encapsulate gI::UserExp routines.

*/

#include <iostream>
#include <string>
#include "userExp.h"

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

void gI::UserExp::SetGeom(Bool_t IsVerbose){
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
  SetPixelSize(2.); // full size, in cm
  SetPixelName("PlasticScintillatorCube");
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
