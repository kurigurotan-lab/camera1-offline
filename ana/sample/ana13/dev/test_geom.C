{
  // https://root.cern.ch/root/htmldoc/guides/users-guide/Geometry.html
  // You can see the resulting objects by using TBrowser (you can see "simple1")

  TGeoManager *geom = new TGeoManager("simple1", "Simple geometry");

  TGeoMaterial *mat = new TGeoMaterial("Vacuum",0,0,0);
  TGeoMedium   *med = new TGeoMedium("Vacuum",1,mat);
  
  TGeoVolume *top=gGeoManager->MakeBox("Top",med,100.,100.,100.);

  TCanvas c1;
  c1.Draw();
  
  geom->SetTopVolume(top);

  TGeoVolume *replica = geom->MakeBox("REPLICA", med,10,10,10);

  Int_t userno=2;
  //  Int_t userno=1;
  //  Int_t userno=0;
  top->AddNode(replica, userno , new TGeoTranslation(50, 50, 50));
  cout << "Addnode, user number " << userno << " is given" << endl;

  //  geom->CloseGeometry();
  
  top->SetLineColor(kMagenta);
  geom->SetTopVisible(); // the TOP is invisible

  //geom->CdTop();
  //geom->CdDown(0);
  //Color_t replica_color=2; // 2 : red
  //geom->GetCurrentVolume()->SetLineColor(replica_color);

  top->Draw();

  //  geom->SetTopVisible(kFALSE); // the TOP is invisible
  //  top->Draw("ogl"); // we can obtain beautiful picture (area is filled) by GL Viewer, but heavy 
 
  geom->FindNode(150.,150.,150.);
  cout << "150 150 150 is (1 is outside 0 is inside) " << geom->IsOutside() << endl;

  //  Double_t glob_pt[]={50.,50.,50.};
  //TGeoNode *cnode=gGeoManager->FindNode(glob_pt); // not work
  TGeoNode *cnode=gGeoManager->FindNode(50.,50.,50.);
  cout << "50 50 50 is (1 is outside the world 0 is inside) " << geom->IsOutside() << endl;
  cout << "User number of current node is " << cnode->GetNumber() << endl;
  //  cout << "Path is " << cnode->ls() << endl;
  cout << "Volume name is " << cnode->GetVolume()->GetName() << endl;
  TGeoVolume *cvol = geom->GetCurrentVolume();
  Color_t replica_color=2;
  if (geom->IsOutside() == 0 ) cvol->SetLineColor(replica_color);

  cnode=gGeoManager->FindNode(70.,70.,70.);
  cout << "70 70 70 is (1 is outside the world 0 is inside) " << geom->IsOutside() << endl;
  cout << "User number of current node is " << cnode->GetNumber() << endl;
  //  cout << "Path is " << cnode->ls() << endl;
  cout << "Volume name is " << cnode->GetVolume()->GetName() << endl;

  //  Double_t loc_pt[3], loc_dir[3];
  //gGeoManager->MasterToLocal(glob_pt,loc_pt); 

    //TGeoNode *current = gGeoManager->GetCurrentNode();

  //// track 
  Int_t id=0; // user-defined id of the track
  Int_t pdg_code=22 ; // pdg code, /usr/local/gcc485/ROOT/6.08.06/etc/pdg_table.txt, https://root.cern.ch/doc/master/classTDatabasePDG.html  22 is photon (gamma)
  cout << "User-defined track ID is " << id << " PDG code is " << pdg_code << endl;
  TDatabasePDG *pdg = new TDatabasePDG();
  pdg->GetParticle(pdg_code)->Print();
  TParticlePDG *ptrParticle=pdg->GetParticle(pdg_code);
  Int_t track_index = gGeoManager->AddTrack(id,pdg_code,ptrParticle);
  // track_index is the index of the newly created track in the array of primaries. 
  cout << " Track index of track ID " << id << " is given as " << track_index << endl;
  TVirtualGeoTrack *track = geom->GetTrack(track_index);
  
  Int_t nstep=3;
  Double_t x[]={50.,50.,10.};
  Double_t y[]={50.,50.,10.};
  Double_t z[]={100.,50.,20.};
  Double_t t[]={0.,1.,2.,3.};
  for (Int_t i=0;i<nstep;i++) track->AddPoint(x[i],y[i],z[i],t[i]);

  Color_t lcolor=3; // 3:green
  track->SetLineColor(lcolor);
  //geom->SetCurrentTrack(track);

  Int_t id2=1;
  Int_t track_index2 = gGeoManager->AddTrack(id2,pdg_code,ptrParticle);
  TVirtualGeoTrack *track2 = geom->GetTrack(track_index2);
  Int_t nstep2=3;
  Double_t x2[]={10.,-30.,-10.};
  Double_t y2[]={10.,-30.,-10.};
  Double_t z2[]={10.,-30.,-20.};
  Double_t t2[]={0.,1.,2.,3.};
  /*
  for (Int_t i=0;i<nstep2;i++) track2->AddPoint(x2[i],y2[i],z2[i],t2[i]);
  track2->SetMarkerStyle(8);
  track2->SetMarkerColor(4);
  track2->SetMarkerSize(5);
  */

  //  TGeoVolumeAssembly *edepdist = new TGeoVolumeAssembly("edepdist");// virtual volume for grouping
  TGeoVolumeAssembly *edepdist=geom->MakeVolumeAssembly("edepdist");
  top->AddNode(edepdist,0);

  TGeoVolume *edep = geom->MakeSphere("edep", med,0.,30.);
  //  edep->SetFillColor(2); // works when using GL Viewer
  edep->SetLineColor(kBlue);

  edepdist->AddNode(edep,0, new TGeoTranslation(0, 0, 0)); // after CloseGeometry, AddNode does not work, esp. FindNode.

  geom->CloseGeometry();

  cnode=geom->FindNode(50.,50.,50.);
  cout << "User number of current node is " << cnode->GetNumber() << endl;
  //  cout << "Path is " << cnode->ls() << endl;
  cout << "Volume name is " << cnode->GetVolume()->GetName() << endl;

  
  edepdist->Draw("same");

  geom->DrawTracks();
  Option_t *opt="/S";// save gif file
  Double_t tmin=0.;
  Double_t tmax=1.e+10;
  Int_t nframe=nstep;
  // geom->AnimateTracks(tmin,tmax,nframe,opt); // each gif can be seen by display command...

  
  // with geometry, plot tracks


  


  c1.Update();
  TString ssin;
  cout << "Input something and hit enter " ; cin >> ssin;
  c1.Clear();
  c1.Update();
  cout << "Input something and hit enter " ; cin >> ssin;
  top->Draw();

  //Float_t *ptr = new Float_t [4*3];
  Double_t ptr[]={-100.,-100.,100.,-60.,-60.,40,20.,40.,-90,80,100,-100};
  polym=TPolyMarker3D (4, ptr, 20);

  polym.Draw("PL");

  //  TGeometry * tg = new TGeometry();
  //  tg->Add

  c1.Update();
}
