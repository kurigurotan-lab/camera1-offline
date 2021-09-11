

void get_random(){

TF1 *f = new TF1("fa1","T",0,10);
TH1F *h= new TH1F("h","h",100,0.,10.);

TRandom *r3 = new TRandom3();

for (Int_t i=0;i<10000;i++) {
  //h->Fill(f->GetRandom());
  h->Fill(5.+r3->Gaus(0.,2));
}

 Double_t norm=f->Integral(0.,10.);

 cout << norm << " " <<  h->GetSumOfWeights()) << endl;

Float_t nbin=100./10.;

//h->Scale(norm/h->GetSumOfWeights()*nbin);

h->Draw();
// f *= h->GetSumOfWeights();
//f->Draw("same");

}
  
