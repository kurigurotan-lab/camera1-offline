/*
Author: H. Katagiri
generated on Jan 21, 2021 
for ana12

How to use
For example,
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result1/ana12 % root -b plotReconExpMC.C 

 */

///// user configurations

const Int_t nEnergy=2;
const Double_t Energy[nEnergy]={1.333,4.438};
//const Double_t scatSize = 0.2;
const TString prefixFilename="8cm8cmt";
const Double_t Eres = 1.0; // just used for identification of a file name.
const Double_t Xres = 0.577; // just used for identification of a file name.
const Double_t PixelThreshold=0.02; // MeV,just used for identification of a file name.
const Int_t RebinEnergy = 5;

const Int_t minNint=3;
const Int_t maxNint=10;    

/////// end of user configurations

void setStyle(TStyle *gstyle)
{
  // pallete               
  //gStyle->SetPalette(1); // normal ROOT, blue, green, yellow, red
  // gStyle->SetPalette(103); // blue
  //  gStyle->SetPalette(56); 
  gStyle->SetCanvasColor(10);
  Double_t r[]    = {0., 0.0, .500, 1., 1.00, 1.0, 1.};
  Double_t g[]    = {0., 0.0, .000, 0., .500, 1.0, 1.};
  Double_t b[]    = {0., 1.0, .500, 0., .000, 0.0, 1.};
  Double_t stop[] = {0, .15, .375, .5, .625, .75, 1.};
  TColor::CreateGradientColorTable(7, stop, r, g, b, 1000);
  // Frame                                                                      
  gStyle->SetFrameBorderMode(0);
  gStyle->SetFrameFillColor(10);

  // Pad                                                                        
  gStyle->SetPadBorderMode(0);
  gStyle->SetPadColor(10);
  gStyle->SetPadTopMargin(0.15);
  gStyle->SetPadLeftMargin(0.2);
  gStyle->SetPadRightMargin(0.22);
  gStyle->SetPadBottomMargin(0.2);
  gStyle->SetPadTickX(1);  //make ticks be on all 4 sides.                     
  gStyle->SetPadTickY(1);

  // histogram                                                                 
  gStyle->SetHistFillStyle(0);
  gStyle->SetHistLineColor(1);
  gStyle->SetHistLineWidth(2);
  //gStyle->SetHistLineWidth(2.);
  gStyle->SetHistFillColor(10);
  
  // histogram title                   
  //  gStyle->SetOptTitle(1);
  gStyle->SetOptTitle(0);
  gStyle->SetTitleFillColor(10);
  gStyle->SetTitleSize(0.22);
  gStyle->SetTitleFontSize(2);
  gStyle->SetTitleFont(42);
  gStyle->SetTitleFont(62,"xyz");
  gStyle->SetTitleYOffset(1.6);
  gStyle->SetTitleXOffset(1.2);
  gStyle->SetTitleXSize(0.06);
  gStyle->SetTitleYSize(0.06);
  gStyle->SetTitleX(.1);
  gStyle->SetTitleY(.98);
  gStyle->SetTitleW(.70);
  gStyle->SetTitleH(.05);

  // statistics box      
  gStyle->SetStatFont(42);
  gStyle->SetStatX(.78);
  gStyle->SetStatY(.90);
  gStyle->SetStatW(.15);
  gStyle->SetStatH(.15);
  gStyle->SetStatColor(10);
  
  gStyle->SetOptStat(0);

  // axis labels                               
  gStyle->SetLabelFont(62,"xyz");
  gStyle->SetLabelSize(0.05,"xyz");
  gStyle->SetGridColor(16);
  gStyle->SetNdivisions(505,"X");
  gStyle->SetNdivisions(505,"Y");

  //
  gStyle->SetLegendBorderSize(0);
}

void plotReconExpMC(TString output_file="./plotReconExpMC.pdf") {

  // pallete                                                                   
  TStyle *gStyle=new TStyle("plain","style");
  setStyle(gStyle);
  TCanvas c1("c1","fiber Compton",600,500);
  //  c1.Draw();
  c1.Print(output_file+"[","pdf");

  TFile* fin[nEnergy];
  // exp. histograms
  TH1D* hnevent_exp[nEnergy];
  TH1D* he0_exp[nEnergy];
  TH2D* himage_exp[nEnergy];
  // MC histograms
  TH1D* hcorrect[nEnergy];
  TH1D* hfalse[nEnergy];
  TH1D* hnevent[nEnergy];
  TH1D* he0_correct[nEnergy];
  TH1D* he0_false[nEnergy];
  TH1D* he0_all[nEnergy];
  TH2D* himage_correct[nEnergy];
  TH2D* himage_false[nEnergy];
  TH2D* himage_all[nEnergy];

  TH1D* he0_correct_convolve[nEnergy];
  TH1D* he0_false_convolve[nEnergy];
  TH1D* he0_all_convolve[nEnergy];
  TH2D* himage_correct_convolve[nEnergy];
  TH2D* himage_false_convolve[nEnergy];
  TH2D* himage_all_convolve[nEnergy];

  // exp and mc
  TH2D* hnint_expmc[nEnergy];
  TH2D* hedep[3][nEnergy];
  const char* order_prefix[]={"first","second","third"}; 

  Double_t sigma[nEnergy],sigma2[nEnergy], mean[nEnergy];
  
  //// loop for energies                                                       
  for (Int_t i=0;i<nEnergy;i++){
    TString input_file;

    input_file.Form("ana%s%.3fMeV%.3fcm%2.1feres%.2fth_all.root", prefixFilename.Data(), Energy[i],Xres,Eres,PixelThreshold); // this may have to be modified according to the file name

    cout << input_file << endl; 
    fin[i] = new TFile(input_file);
    //// read hist
    // exp
    hnevent_exp[i]= (TH1D *) fin[i]->Get("nevent_exp");
    he0_exp[i] = (TH1D *) fin[i]->Get("he0_exp");
    himage_exp[i] = (TH2D *) fin[i]->Get("himage_exp");

    // MC
    hnevent[i]= (TH1D *) fin[i]->Get("nevent");
    he0_correct[i]= (TH1D *) fin[i]->Get("he0_correct");
    he0_false[i]= (TH1D *) fin[i]->Get("he0_false");
    he0_all[i]= (TH1D *) fin[i]->Get("he0_all");
    he0_correct_convolve[i]= (TH1D *) fin[i]->Get("he0_correct_convolve");
    he0_false_convolve[i]= (TH1D *) fin[i]->Get("he0_false_convolve");
    he0_all_convolve[i]= (TH1D *) fin[i]->Get("he0_all_convolve");

    himage_correct[i]= (TH2D *) fin[i]->Get("himage_correct");
    himage_false[i]= (TH2D *) fin[i]->Get("himage_false");
    himage_all[i]= (TH2D *) fin[i]->Get("himage_all");
    himage_correct_convolve[i] =
      (TH2D *) fin[i]->Get("himage_correct_convolve");
    himage_false_convolve[i] =
      (TH2D *) fin[i]->Get("himage_false_convolve");
    himage_all_convolve[i] =
      (TH2D *) fin[i]->Get("himage_all_convolve");
    
    // exp and mc
    hnint_expmc[i] = (TH2D *) fin[i]->Get("hnint_expmc");
    for (Int_t j=0;j<3;j++) hedep[j][i] = (TH2D *) fin[i]->Get(Form("hedep%d",j+1));

    //// plot
    TString tenetxt;
    TText tene;
    // nevent
    TAxis *ax=hnevent[i]->GetXaxis();
    ax->SetTitle("Number of interactions");
    ax->SetRangeUser(0.,(Double_t)maxNint+1.);  
    TAxis *ay=hnevent[i]->GetYaxis();
    ay->SetTitle("Number of events");
    hnevent[i]->UseCurrentStyle();
    hnevent[i]->SetStats(kFALSE);
    hnevent[i]->Draw();
    tenetxt.Form("%.1fMeV (MC)",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");
    
    // energy
    he0_correct[i]->Rebin(RebinEnergy);
    he0_false[i]->Rebin(RebinEnergy);
    he0_all[i]->Rebin(RebinEnergy);
    
    //    c1.SetLogy();
    ax=he0_all[i]->GetXaxis();
    ax->SetTitle("Energy (MeV)");  
    ax->SetRangeUser(0.,Energy[i]+1.0);  
    ay=he0_all[i]->GetYaxis();
    ay->SetTitle("Number of Events");
    he0_all[i]->UseCurrentStyle();
    he0_all[i]->SetStats(kFALSE);
    he0_all[i]->Draw();
    tenetxt.Form("%.1fMeV",Energy[i]);
    tene.DrawTextNDC(0.4,0.9,tenetxt);
    he0_correct[i]->SetLineStyle(2);
    he0_correct[i]->SetLineColor(1);
    he0_correct[i]->SetLineWidth(2);
    //    he0_correct[i]->Draw("same");
    //    he0_false[i]->SetLineStyle(3);
    //he0_false[i]->SetLineColor(4);
    //he0_false[i]->SetLineWidth(3);
    //he0_false[i]->SetLineWidth(3);
    he0_false[i]->SetFillStyle(3544);
    he0_false[i]->SetFillColor(1);
    he0_false[i]->Draw("same");

    auto leg=new TLegend(0.72,0.8,0.99,0.99);
    leg->AddEntry(he0_all[i],"Total","F");
    //    leg->AddEntry(he0_correct[i],"Correct order");
    leg->AddEntry(he0_false[i],"False order","F");
    leg->UseCurrentStyle();
    leg->SetFillColor(10);
    leg->Draw();
    c1.Update();
    c1.Print(output_file,"pdf");
    //    c1.SetLogy(kFALSE);

    ///// convolve
    // energy
    he0_correct_convolve[i]->Rebin(RebinEnergy);
    he0_false_convolve[i]->Rebin(RebinEnergy);
    he0_all_convolve[i]->Rebin(RebinEnergy);

    //    c1.SetLogy();
    ax=he0_all_convolve[i]->GetXaxis();
    ax->SetTitle("Energy (MeV)");  
    ax->SetRangeUser(0.,Energy[i]+1.0);  
    ay=he0_all_convolve[i]->GetYaxis();
    ay->SetTitle("Number of Events");
    he0_all_convolve[i]->UseCurrentStyle();
    he0_all_convolve[i]->SetStats(kFALSE);
    he0_all_convolve[i]->Draw();
    tenetxt.Form("%.1fMeV with convolution",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    he0_correct_convolve[i]->SetLineStyle(2);
    //    he0_correct_convolve[i]->SetLineColor(2);
    //he0_correct_convolve[i]->Draw("same");
    //    he0_false_convolve[i]->SetLineStyle(3);
    //    he0_false_convolve[i]->SetLineColor(3);
    he0_false_convolve[i]->SetFillStyle(3544);
    he0_false_convolve[i]->SetFillColor(1);
    he0_false_convolve[i]->Draw("same");

    leg=new TLegend(0.72,0.8,0.99,0.99);
    leg->AddEntry(he0_all_convolve[i],"Total","F");
    //leg->AddEntry(he0_correct_convolve[i],"Correct order");
    leg->AddEntry(he0_false_convolve[i],"False order","F");
    leg->UseCurrentStyle();
    leg->SetFillColor(10);
    leg->Draw();
    c1.Update();
    c1.Print(output_file,"pdf");

    TF1 *f1=new TF1("f1","gaus");
    f1->SetParameter(1,Energy[i]);
    he0_all_convolve[i]->Fit(f1,"","");
    c1.Update();
    c1.Print(output_file,"pdf");
    sigma[i] = f1->GetParameter(2);
    sigma2[i] = sigma[i]/Energy[i] * 100.;
    mean[i] = (f1->GetParameter(1) - Energy[i])/Energy[i]*100.;// %
    //std::cout << "Systematic error of energy " << mean[i] << " MeV" << std::endl;

    ax=himage_correct[i]->GetXaxis();
    ax->SetTitle("X (degree)");  
    ay=himage_correct[i]->GetYaxis();
    ay->SetTitle("Y (degree)");
    himage_correct[i]->UseCurrentStyle();
    himage_correct[i]->SetStats(kFALSE);
    himage_correct[i]->Draw("colz");
    tenetxt.Form("%.1fMeV correct order",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");

    ax=himage_false[i]->GetXaxis();
    ax->SetTitle("X (degree)");  
    ay=himage_false[i]->GetYaxis();
    ay->SetTitle("Y (degree)");
    himage_false[i]->UseCurrentStyle();
    himage_false[i]->SetStats(kFALSE);
    himage_false[i]->Draw("colz");
    tenetxt.Form("%.1fMeV false order",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");

    ax=himage_all[i]->GetXaxis();
    ax->SetTitle("X (degree)");  
    ay=himage_all[i]->GetYaxis();
    ay->SetTitle("Y (degree)");
    himage_all[i]->UseCurrentStyle();
    himage_all[i]->SetStats(kFALSE);
    himage_all[i]->Draw("colz");
    tenetxt.Form("%.1fMeV",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");

    ax=himage_correct_convolve[i]->GetXaxis();
    ax->SetTitle("X (degree)");  
    ay=himage_correct_convolve[i]->GetYaxis();
    ay->SetTitle("Y (degree)");
    himage_correct_convolve[i]->UseCurrentStyle();
    himage_correct_convolve[i]->SetStats(kFALSE);
    himage_correct_convolve[i]->Draw("colz");
    tenetxt.Form("%.1fMeV correct order with convolution",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");

    ax=himage_false_convolve[i]->GetXaxis();
    ax->SetTitle("X (degree)");  
    ay=himage_false_convolve[i]->GetYaxis();
    ay->SetTitle("Y (degree)");
    himage_false_convolve[i]->UseCurrentStyle();
    himage_false_convolve[i]->SetStats(kFALSE);
    himage_false_convolve[i]->Draw("colz");
    tenetxt.Form("%.1fMeV false order with convolution",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");

    ax=himage_all_convolve[i]->GetXaxis();
    ax->SetTitle("X (degree)");  
    ay=himage_all_convolve[i]->GetYaxis();
    ay->SetTitle("Y (degree)");
    himage_all_convolve[i]->UseCurrentStyle();
    himage_all_convolve[i]->SetStats(kFALSE);
    himage_all_convolve[i]->Draw("colz");
    tenetxt.Form("%.1fMeV with convolution",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");

    //
    const Int_t ng=maxNint-minNint+1;
    Double_t xg[ng],xg_err[ng];
    Double_t yg[ng],yg_err[ng];
    hcorrect[i]= (TH1D *) fin[i]->Get("correct_order");
    hfalse[i]= (TH1D *) fin[i]->Get("false_order");
    for (Int_t j=0;j<ng;j++) {
      xg[j]=(Double_t)(minNint+j);
      xg_err[j]=0.;
      Int_t bin=hcorrect[i]->FindBin(xg[j]);
      Double_t ncorrect=hcorrect[i]->GetBinContent(bin);
      bin=hfalse[i]->FindBin(xg[j]);
      Double_t nfalse=hfalse[i]->GetBinContent(bin);;
      Double_t ntot=ncorrect+nfalse;
      if (ntot > 0.) {
	yg[j] = ncorrect/ntot;
      } else {
	yg[j] = -1.;
      }
      //      std::cout << j << " " << bin << " " << ncorrect 
      //		<< " " << nfalse << " " << yg[j] << std::endl;
      if (ntot > 0. ) {
	if (nfalse == 0) {
	  yg_err[j] = TMath::Sqrt(yg[j]*yg[j]*(1./ncorrect));
	} else if (ncorrect == 0) {
	  yg_err[j] = TMath::Sqrt(yg[j]*yg[j]*(1./nfalse));
	} else {
	  yg_err[j] = TMath::Sqrt(yg[j]*yg[j]*(1./ncorrect+1./nfalse));
	}
      } else {
	yg_err[j] = 0.;
      }
      //      std::cout << "ntot, ncorrect, nfalse, value, error " 
      //		<< ntot << " " << ncorrect << " " << nfalse 
      //		<< " " << yg[j] << " " << yg_err[j] << std::endl; 
    } // for j

    TGraphErrors *tg= new TGraphErrors(ng,xg,yg,xg_err,yg_err);
    tg->SetTitle("Probability of correct orders");
    ax=tg->GetXaxis();
    //  ax->SetTitle("Number of Compton scatterings");  
    ax->SetTitle("Number of interactions");  
    ay=tg->GetYaxis();
    ay->SetTitle("Probability of correct orders");
    ay->SetRangeUser(0.,1.);

    tg->UseCurrentStyle();
    tg->SetMarkerStyle(20);
    tg->SetMarkerSize(2);
    //  tg->SetMinimum();
    tg->Draw("AP");

    c1.Update();
    c1.Print(output_file,"pdf");

    //// exp
    // nevent
    ax=hnevent_exp[i]->GetXaxis();
    ax->SetTitle("Number of interactions");
    ax->SetRangeUser(0.,(Double_t)maxNint+1.);  
    ay=hnevent_exp[i]->GetYaxis();
    ay->SetTitle("Number of events");
    hnevent_exp[i]->UseCurrentStyle();
    hnevent_exp[i]->SetStats(kFALSE);
    hnevent_exp[i]->Draw();
    // spectrum
    he0_exp[i]->Rebin(RebinEnergy);
    //    c1.SetLogy();
    ax=he0_exp[i]->GetXaxis();
    ax->SetTitle("Energy (MeV)");  
    ax->SetRangeUser(0.,Energy[i]+1.0);  
    ay=he0_exp[i]->GetYaxis();
    ay->SetTitle("Number of Events");
    he0_exp[i]->UseCurrentStyle();
    he0_exp[i]->SetStats(kFALSE);
    he0_exp[i]->Draw();
    c1.Update();
    c1.Print(output_file,"pdf");

    ax=himage_exp[i]->GetXaxis();
    ax->SetTitle("X (degree)");  
    ay=himage_exp[i]->GetYaxis();
    ay->SetTitle("Y (degree)");
    himage_exp[i]->UseCurrentStyle();
    himage_exp[i]->SetStats(kFALSE);
    himage_exp[i]->Draw("colz");
    tenetxt.Form("%.1fMeV (experiment)",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");

    // exp+MC
    c1.SetLogz();
    ax=hnint_expmc[i]->GetXaxis();
    ax->SetRangeUser(0.,(Double_t)maxNint+1.);  
    ax->SetTitle("Number of interactions (MC)");  
    ay=hnint_expmc[i]->GetYaxis();
    ay->SetRangeUser(0.,(Double_t)maxNint+1.);  
    ay->SetTitle("Number of interactions (exp.)");
    hnint_expmc[i]->UseCurrentStyle();
    hnint_expmc[i]->SetStats(kFALSE);
    hnint_expmc[i]->Draw("colz");
    tenetxt.Form("%.1fMeV",Energy[i]);
    tene.DrawTextNDC(0.2,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");
    c1.SetLogz(kFALSE);
							    
    // c1.SetLogz();
    for (Int_t j=0;j<3;j++) {
      ax=hedep[j][i]->GetXaxis();
      ax->SetRangeUser(0.,Energy[i]+0.5);  
      ax->SetTitle("Energy (MeV) (MC)");  
      ay=hedep[j][i]->GetYaxis();
      ay->SetRangeUser(0.,Energy[i]+0.5);  
      ay->SetTitle("Energy (MeV) (exp.)");
      hedep[j][i]->UseCurrentStyle();
      hedep[j][i]->SetStats(kFALSE);
      hedep[j][i]->Draw("colz");
      tenetxt.Form("%.1fMeV  energy deposit for %s interaction",Energy[i],order_prefix[j]);
      tene.DrawTextNDC(0.2,0.9,tenetxt);
      c1.Update();
      c1.Print(output_file,"pdf");
    }
    //c1.SetLogz(kFALSE);

  } // for i

  //
  TH1D *he0_all_all;
  he0_all_all=(TH1D *)he0_all_convolve[nEnergy-1]->Clone();
  for (Int_t i=0;i<nEnergy-1;i++)
    he0_all_all->Add(he0_all_convolve[i]);

  he0_all_all->Draw("HIST");
  c1.Update();
  c1.Print(output_file,"pdf");

  // 
  TGraph gsigma(nEnergy,Energy,sigma);
  TAxis *ax=gsigma.GetXaxis();
  ax->SetTitle("Energy (MeV)");
  TAxis *ay=gsigma.GetYaxis();
  Double_t max_sigma=TMath::MaxElement(nEnergy,sigma);
  ay->SetRangeUser(0.,max_sigma*1.2);
  ay->SetTitle("#Delta E (MeV)");
  gsigma.SetMarkerStyle(20);
  gsigma.SetMarkerSize(2);
  //  gsigma.SetMinimum(0.);
  gsigma.Draw("AP");
  c1.Update();
  c1.Print(output_file,"pdf");

  TGraph gsigma2(nEnergy,Energy,sigma2);
  ax=gsigma2.GetXaxis();
  ax->SetTitle("Energy (MeV)");
  ay=gsigma2.GetYaxis();
  Double_t max_sigma2=TMath::MaxElement(nEnergy,sigma2);
  ay->SetRangeUser(0.,max_sigma2*1.2);
  ay->SetTitle("#Delta E / E (%)");
  gsigma2.SetMarkerStyle(20);
  gsigma2.SetMarkerSize(2);
  //  gsigma.SetMinimum(0.);
  gsigma2.Draw("AP");
  c1.Update();
  c1.Print(output_file,"pdf");

  TGraph gmean(nEnergy,Energy,mean);
  ax=gmean.GetXaxis();
  ax->SetTitle("E_{true} (MeV)");
  //  ax->SetRangeUser(0.,12.);
  Double_t max_mean=TMath::MaxElement(nEnergy,mean);
  ay=gmean.GetYaxis();
  ay->SetTitle("(E_{recon} - E_{true})/E_{true} (%)");
  //ay->SetRangeUser(0.,max_mean*1.2);
  gmean.SetMarkerStyle(20);
  gmean.SetMarkerSize(2);
  //  gmean.SetMinimum(0.);
  gmean.Draw("AP");
  c1.Update();
  c1.Print(output_file,"pdf");

  c1.Print(output_file+"]","pdf");

}
