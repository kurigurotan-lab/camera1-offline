/*
  fitPhotoElectronSpectrum.C  (calib/macro/fitPhotoElectronSpectrum.C)
  author: H. Katagiri (Ibaraki Univ.)
  Generated on Jan 27, 2022
  Updated on Jan 31

  Plot the spectum of each pixel and fit the total spectrum with Landau distribution in order to calibrate the energy. The most probable energy is given by muon simulation with zenith dependence.

  This macro assumes ROOT ver.5. You can copy this macro to your analysis directory and edit it freely at your own risk. Enjoy!

  How to use:

(1) execution
[katagiri@heag05 muon]$ root -b -q 'fitPhotoElectronSpectrum.C ( "20220126_muon.root" )' >& ./fitPhotoElectronSpectrum.log

(2)  check results
[katagiri@heag05 muon]$ evince fit_pe_spec.pdf &

*/

#include<iostream>
#include<fstream>
#include<sstream>
#include<cstdlib>

  void fitPhotoElectronSpectrum(TString data,  TString plot="./fit_pe_spec.pdf"){
     // gROOT->SetBatch(kTRUE);

     gStyle->SetPadLeftMargin(0.2);
     gStyle->SetPadBottomMargin(0.15);
     gStyle->SetPadRightMargin(0.1);
     gStyle->SetOptFit(1111);

     TCanvas c1("c1","photo electron spectrum",0,0,700,500);
     c1.Print(plot+"[","pdf");

     c1.Divide(2,2,0.01,0.01);

     TFile *f=new TFile(data); // like 20210901_adc.root

     Double_t plot_xmin=-10.;
     Double_t plot_xmax=100.;
     const Int_t max_channel=64;
     // TSpectrum 
     const Int_t tspectrum_max_npeaks=10;
     const Double_t tspectrum_sigma=1;
     const Double_t tspectrum_threshold=0.01;
     // second peak
     const Double_t second_peak_xmin=3.;
     const Double_t second_peak_xmax=10.;
     TH1D *hsecond=new TH1D("hsecond_peak","Position of second peaks",50,0.,10.);
     for (Int_t ch=0;ch<max_channel;ch++) {
       TString hname = "hpe_"; hname+=ch; // ch=0-63
       TH1F *h= (TH1F *) f->Get(hname);
       TAxis *ax=h->GetXaxis();
       ax->SetTitle("Number of photo electron");
       ax->SetTitleSize(0.06);
       ax->SetLabelSize(0.06);
       ax->SetRangeUser(plot_xmin,plot_xmax);
       TAxis *ay=h->GetYaxis();
       ay->SetTitle("Number of events");
       ay->SetTitleSize(0.06);
       ay->SetLabelSize(0.06);
       ay->SetTitleOffset(1.5);

       Int_t ipad=ch%4 +1;
       c1.cd(ipad);
       c1.GetPad(ipad)->SetLogy(kTRUE);

       // TSpectrum peak search
       /*
	 TSpectrum *s = new TSpectrum(tspectrum_max_npeaks,100);
	 Int_t nfound = s->Search(h,tspectrum_sigma,"nodraw",tspectrum_threshold);
	 cout << "Found " << nfound << " candidate peaks to fit. Make sure that the resulting peak positions are correct in the plot." << endl;
	 TH1 *hb = s->Background(h);
	 hb->SetLineStyle(2);
	 hb->Draw("same");
       */
       /*
       TF1 *func=new TF1("f","[0]*TMath::Gaus(x,[1],[2])+[3]*TMath::Gaus(x,[4],[5])+[6]*TMath::Exp(-[7]*x)",0,10.);
       func->FixParameter(1,0.);
       func->SetParameter(2,1.);

       func->SetParameter(4,5.);
       func->SetParameter(5,1.);
       func->SetParameter(7,1.);
       func->SetParLimits(7,0.,1.+5);
       h->Fit(func,"MERS");
       */
       h->Draw();
       
       TH1D *hclone=h->Clone();
       hclone->GetXaxis()->SetRangeUser(3.,10.);       
       Double_t second_peak=hclone->GetBinCenter(hclone->GetMaximumBin());
       cout << "Second peak is at " << second_peak << endl;
       hsecond->Fill(second_peak);	 
       if (ipad == 4) {
	 c1.Update();
	 c1.Print(plot,"pdf");
       }
     }

     c1.Clear();
     c1.SetLogy(kTRUE);
     //     c1.Divide(1,1,0.01,0.01);
     plot_xmin=-10.;
     plot_xmax=400.;
     Int_t nrebin=10;
     TH1F *h=(TH1F *) f->Get("hsumpe");
     h->Rebin(nrebin);
     TAxis *ax=h->GetXaxis();
     ax->SetTitle("Number of photo electrons");
     ax->SetTitleSize(0.06);
     ax->SetLabelSize(0.06);
     ax->SetRangeUser(plot_xmin,plot_xmax);
     TAxis *ay=h->GetYaxis();
     ay->SetTitle("Number of events");
     ay->SetTitleSize(0.06);
     ay->SetLabelSize(0.06);
     ay->SetTitleOffset(1.5);
     c1.cd(1);
     //c1.GetPad(1)->SetLogy(kTRUE);

     xmin=30.;
     xmax=100.;
     TF1 *func_tot=new TF1("f1","[0]*TMath::Landau(x,[1],[2])",xmin,xmax);

     // Landau distribution
     // https://root.cern.ch/doc/master/namespaceTMath.html#a656690875991a17d35e8a514f37f35d9
     // https://root.cern.ch/doc/master/TMath_8cxx_source.html#l00469
     // https://root.cern.ch/doc/master/group__PdfFunc.html#ga53d01e04de833eda26560c40eb207cab

     //TF1 *func_tot=new TF1("f1","[0]*TMath::Landau(x,[1],[2])+[3]*TMath::Gaus(x,[4],[5])",xmin,xmax); // this is the second option
     //     TF1 *func_tot=new TF1("f1","[0]*TMath::Gaus(x,[1],[2])+[3]*TMath::Gaus(x,[4],[5])",xmin,xmax);
     //     TF1 *func_tot=new TF1("f1","[0]*TMath::Landau(x,[1],[2])+[3]*TMath::Gaus(x,[4],[5])+ [6]*TMath::Exp(-TMath::Ln10()* ([7]*TMath::Exp(x/[8]))*x)",xmin,xmax);

     const Double_t mpv_tot=60.;//most probable value
     const Double_t sigma_tot=10.;
     func_tot->SetParameter(1,mpv_tot);
     func_tot->SetParameter(2,sigma_tot);
     func_tot->SetParLimits(0,0.,1.e+3);
     func_tot->SetParLimits(1,30.,100.);
     func_tot->SetParLimits(2,0.,100.);

     /*
     const Double_t mean_bkg=10.;//most probable value
     const Double_t sigma_bkg=5.;
     func_tot->SetParameter(4,mean_bkg);
     func_tot->SetParameter(5,sigma_bkg);
     func_tot->SetParLimits(3,0.,1.e+5);
     func_tot->SetParLimits(4,0.,30.);
     func_tot->SetParLimits(5,0.,30.);

     const Double_t intercept_bkg2=100.;//most probable value
     const Double_t slope_bkg2=10.;//most probable value
     const Double_t cutoff_bkg2=50.;
     func_tot->SetParameter(6,intercept_bkg2);
     func_tot->SetParameter(7,slope_bkg2);
     func_tot->SetParameter(8,cutoff_bkg2);
     func_tot->SetParLimits(6,0.,1.e+3);
     func_tot->SetParLimits(7,0.,30.);
     func_tot->SetParLimits(8,0.,200.);
     */

     func_tot->SetParNames("Normalization (Landau)","Most probable value","Sigma (Landau)", "Normalization (bkg)","Mean (bkg)","Sigma (bkg)");

     //h->Draw();
     TFitResultPtr res=h->Fit(func_tot,"MERS");
     c1.Update();
     c1.Print(plot,"pdf");
     
     // second peak on each histogram
     h=(TH1F *)hsecond;
     TAxis *ax=h->GetXaxis();
     ax->SetTitle("Number of photo electrons");
     ax->SetTitleSize(0.06);
     ax->SetLabelSize(0.06);
     TAxis *ay=h->GetYaxis();
     ay->SetTitle("Number of events");
     ay->SetTitleSize(0.06);
     ay->SetLabelSize(0.06);
     c1.cd(1);
     hsecond->Draw();
     c1.Update();
     c1.Print(plot,"pdf");
     c1.Print(plot+"]","pdf");

     // get parmeters 
     const Double_t *par=res->GetParams();
     const Double_t *par_err=res->GetErrors();
     const Double_t mpv=par[1];
     const Double_t mpv_err=par_err[1];
     const Double_t sigma=par[2];
     const Double_t sigma_err=par_err[2];
     const Double_t ratio = sigma/mpv ;
     const Double_t ratio_err 
       = ratio * TMath::Sqrt(
			     TMath::Power(mpv_err/mpv,2)
			     + TMath::Power(sigma_err/sigma,2)
			     ) ;
     cout << "Sigma/Most probable value = " << ratio << " +- " << ratio_err << endl;

     // statistics
     /*
     Double_t chi2=res->Chi2();
     Int_t ndf=res->Ndf();
     Double_t pvalue=TMath::Prob(chi2, ndf);

     cout << "Chi square = " << chi2 << endl;
     cout << "NDF (number of degrees of freedom) = " << ndf << endl;
     cout << "chi^2/NDF = " << chi2/(Double_t)ndf << endl;
     cout << "p value = " << pvalue << endl;
     */


     

   }
