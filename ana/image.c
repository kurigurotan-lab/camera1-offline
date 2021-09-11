#include<iostream>
#include<fstream>
#include<sstream>

#include"TH1.h"
#include"TH2.h"
#include"TTree.h"
#include"TFile.h"

void image(){

	char* dfile = "./data/20210218/myuon1.dat";
	char* rfile = "./data/20210218/myuon1_map.root";

	int NofEvent = 10000;
	TH2F* adc[10000];

	std::ifstream ifs(dfile, std::ios::binary);

	if(!ifs.is_open()){
	std::cout << "no file" << std::endl;
	return;
	}

	TFile *fout = new TFile(rfile,"RECREATE");

	for(int event = 0; event<NofEvent; ++event){
		std::ostringstream _name;
		_name << "event" << event+1;
		std::string ahist_name = _name.str();
		adc[event] = new TH2F(ahist_name.c_str(),"",8,0,8,8,0,8);
	}

	event = 0;

	while(!ifs.eof()){
		//if(event == NofEvent)break;

		int data;
		ifs.read((char*)&data, sizeof(int));

		if((unsigned int)data == 0xffffea0c){
			ifs.read((char*)&data, sizeof(int));
			int NofWord = data & 0xffff;

			ifs.read((char*)&data, sizeof(int));

			for(int i = 0; i<NofWord; ++i){
				ifs.read((char*)&data, sizeof(int));

				if(0x81 == ((data >> 24) & 0xff)){
					int channel = (data >> 16) & 0xff;
					int val = data & 0xfff;
					switch(channel){
						case 0: adc[event]->Fill(0.5,1.5,val); break;
						case 1: adc[event]->Fill(0.5,0.5,val); break;
						case 2: adc[event]->Fill(1.5,0.5,val); break;
						case 3: adc[event]->Fill(1.5,1.5,val); break;
						case 4: adc[event]->Fill(2.5,1.5,val); break;
						case 5: adc[event]->Fill(2.5,0.5,val); break;
						case 6: adc[event]->Fill(3.5,0.5,val); break;
						case 7: adc[event]->Fill(3.5,1.5,val); break;
						case 8: adc[event]->Fill(0.5,2.5,val); break;
						case 9: adc[event]->Fill(0.5,3.5,val); break;
						case 10: adc[event]->Fill(1.5,3.5,val); break;
						case 11: adc[event]->Fill(1.5,2.5,val); break;
						case 12: adc[event]->Fill(2.5,2.5,val); break;
						case 13: adc[event]->Fill(2.5,3.5,val); break;
						case 14: adc[event]->Fill(3.5,3.5,val); break;
						case 15: adc[event]->Fill(3.5,2.5,val); break;
						case 16: adc[event]->Fill(0.5,5.5,val); break;
						case 17: adc[event]->Fill(0.5,4.5,val); break;
						case 18: adc[event]->Fill(1.5,4.5,val); break;
						case 19: adc[event]->Fill(1.5,5.5,val); break;
						case 20: adc[event]->Fill(2.5,5.5,val); break;
						case 21: adc[event]->Fill(2.5,4.5,val); break;
						case 22: adc[event]->Fill(3.5,4.5,val); break;
						case 23: adc[event]->Fill(3.5,5.5,val); break;
						case 24: adc[event]->Fill(0.5,6.5,val); break;
						case 25: adc[event]->Fill(0.5,7.5,val); break;
						case 26: adc[event]->Fill(1.5,7.5,val); break;
						case 27: adc[event]->Fill(1.5,6.5,val); break;
						case 28: adc[event]->Fill(2.5,6.5,val); break;
						case 29: adc[event]->Fill(2.5,7.5,val); break;
						case 30: adc[event]->Fill(3.5,7.5,val); break;
						case 31: adc[event]->Fill(3.5,6.5,val); break;
					}
				}
				else if(0x60 == ((data >> 24) & 0xff)){	
					int channel = (data >> 16) & 0xff;
					int val = data & 0xfff;
					switch(channel){
						case 0: adc[event]->Fill(4.5,2.5,val); break;
						case 1: adc[event]->Fill(4.5,3.5,val); break;
						case 2: adc[event]->Fill(5.5,3.5,val); break;
						case 3: adc[event]->Fill(5.5,2.5,val); break;
						case 4: adc[event]->Fill(6.5,2.5,val); break;
						case 5: adc[event]->Fill(6.5,3.5,val); break;
						case 6: adc[event]->Fill(7.5,3.5,val); break;
						case 7: adc[event]->Fill(7.5,2.5,val); break;
						case 8: adc[event]->Fill(4.5,1.5,val); break;
						case 9: adc[event]->Fill(4.5,0.5,val); break;
						case 10: adc[event]->Fill(5.5,0.5,val); break;
						case 11: adc[event]->Fill(5.5,1.5,val); break;
						case 12: adc[event]->Fill(6.5,1.5,val); break;
						case 13: adc[event]->Fill(6.5,0.5,val); break;
						case 14: adc[event]->Fill(7.5,0.5,val); break;
						case 15: adc[event]->Fill(7.5,1.5,val); break;
						case 16: adc[event]->Fill(4.5,6.5,val); break;
						case 17: adc[event]->Fill(4.5,7.5,val); break;
						case 18: adc[event]->Fill(5.5,7.5,val); break;
						case 19: adc[event]->Fill(5.5,6.5,val); break;
						case 20: adc[event]->Fill(6.5,6.5,val); break;
						case 21: adc[event]->Fill(6.5,7.5,val); break;
						case 22: adc[event]->Fill(7.5,7.5,val); break;
						case 23: adc[event]->Fill(7.5,6.5,val); break;
						case 24: adc[event]->Fill(4.5,5.5,val); break;
						case 25: adc[event]->Fill(4.5,4.5,val); break;
						case 26: adc[event]->Fill(5.5,4.5,val); break;
						case 27: adc[event]->Fill(5.5,5.5,val); break;
						case 28: adc[event]->Fill(6.5,5.5,val); break;
						case 29: adc[event]->Fill(6.5,4.5,val); break;
						case 30: adc[event]->Fill(7.5,4.5,val); break;
						case 31: adc[event]->Fill(7.5,5.5,val); break;
					}
				}
			}
		}
		event+=1;
	}
	fout->Write();
	fout->Close();
	delete fout;
	fout = NULL;

	return;
}
