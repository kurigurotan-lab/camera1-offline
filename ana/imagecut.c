//EASIROC2号機　UDP50V In8bitDAC400all DAC450 キャパ500fF(30倍)　時定数100nsDelay150ns
//20210208 test400より 定数
#include<iostream>
#include<fstream>
#include<sstream>

#include"TH1.h"
#include"TH2.h"
#include"TTree.h"
#include"TFile.h"

void imagecut(){

	char* dfile = "./data/20210218/myuon1.dat";
	char* rfile = "./data/20210218/myuon1map_100pe.root";

	const int NofEvent = 10000;
	TH2F* adc[NofEvent];
	const double ped[] = {789.968, 797.968, 801.169, 789.84, 800.003, 796.563, 799.743, 796.138, 797.421, 790.802, 797.094, 802.362, 795.272, 802.939, 798.154, 798.468, 798.522, 795.127, 795.777, 797.441, 796.115, 802.384, 796.427, 799.920, 799.907, 791.501, 798.331, 798.227, 796.259, 797.300, 794.448, 800.557, 789.798, 791.689, 780.146, 793.034, 786.190, 791.328, 787.306, 793.218, 794.655, 788.924, 794.021, 791.624, 791.820, 790.727, 792.167, 792.053, 787.759, 793.571, 791.101, 784.967, 781.573, 789.314, 792.401, 794.098, 789.441, 791.228, 789.206, 795.510, 795.775, 793.067, 789.986, 797.653};
	const double gain[] = {23.607, 40.486, 30.377, 30.867, 31.006, 31.161, 31.401, 30.281, 28.744, 31.836, 30.945, 30.249, 31.444, 31.796, 31.791, 30.603, 32.145, 31.080, 31.793, 31.133, 31.948, 31.557, 31.154, 31.892, 31.895, 31.588, 30.683, 31.442, 30.189, 31.879, 31.202, 32.897, 31.572, 30.252, 30.757, 30.747, 31.567, 31.505, 31.638, 30.636, 31.265, 31.689, 31.269, 31.045, 31.837, 31.717, 31.018, 31.293, 31.675, 31.051, 33.227, 31.666, 31.288, 30.777, 31.988, 29.980, 30.464, 31.106, 30.691, 30.774, 31.181, 30.413, 31.954, 33.134};

	std::ifstream ifs(dfile, std::ios::binary);

	if(!ifs.is_open()){
	std::cout << "no file" << std::endl;
	return;
	}

	TFile *fout = new TFile(rfile,"RECREATE");

	int event= 0;
	while(!ifs.eof()){
		if(event == NofEvent)break;

		int data;
		ifs.read((char*)&data, sizeof(int));

		if((unsigned int)data == 0xffffea0c){
			ifs.read((char*)&data, sizeof(int));
			int NofWord = data & 0xffff;

			//skip EventCounter
			ifs.read((char*)&data, sizeof(int));

			std::ostringstream _name;
			_name << "event" << event+1;
			std::string ahist_name = _name.str();
			adc[event] = new TH2F(ahist_name.c_str(),"",16,0,16,8,0,8);

			double ene = 0;

			for(int i = 0; i<NofWord; ++i){
				ifs.read((char*)&data, sizeof(int));
				int chip = (data >> 24) & 0xff;
				int channel = (data >> 16) & 0xff;
				int val = data & 0xfff;
				double pe;

				if(chip==0x81){
					pe = (val-ped[channel])/gain[channel];
					if(pe<1)pe=0;
					switch(channel){
						case 0: adc[event]->Fill(1.5,7.5,pe);
								break;
						case 1: adc[event]->Fill(0.5,7.5,pe);
								break;
						case 2: adc[event]->Fill(0.5,5.5,pe);
								break;
						case 3: adc[event]->Fill(1.5,5.5,pe);
								break;
						case 4: adc[event]->Fill(1.5,3.5,pe);
								break;
						case 5: adc[event]->Fill(0.5,3.5,pe);
								break;
						case 6: adc[event]->Fill(0.5,1.5,pe);
								break;
						case 7: adc[event]->Fill(1.5,1.5,pe);
								break;
						case 8: adc[event]->Fill(2.5,7.5,pe);
								break;
						case 9: adc[event]->Fill(3.5,7.5,pe);
								break;
						case 10: adc[event]->Fill(3.5,5.5,pe);
								break;
						case 11: adc[event]->Fill(2.5,5.5,pe);
								break;
						case 12: adc[event]->Fill(2.5,3.5,pe);
								break;
						case 13: adc[event]->Fill(3.5,3.5,pe);
								break;
						case 14: adc[event]->Fill(3.5,1.5,pe);
								break;
						case 15: adc[event]->Fill(2.5,1.5,pe);
								break;
						case 16: adc[event]->Fill(5.5,7.5,pe);
								break;
						case 17: adc[event]->Fill(4.5,7.5,pe);
								break;
						case 18: adc[event]->Fill(4.5,5.5,pe);
								break;
						case 19: adc[event]->Fill(5.5,5.5,pe);
								break;
						case 20: adc[event]->Fill(5.5,3.5,pe);
								break;
						case 21: adc[event]->Fill(4.5,3.5,pe);
								break;
						case 22: adc[event]->Fill(4.5,1.5,pe);
								break;
						case 23: adc[event]->Fill(5.5,1.5,pe);
								break;
						case 24: adc[event]->Fill(6.5,7.5,pe);
								break;
						case 25: adc[event]->Fill(7.5,7.5,pe);
								break;
						case 26: adc[event]->Fill(7.5,5.5,pe);
								break;
						case 27: adc[event]->Fill(6.5,5.5,pe);
								break;
						case 28: adc[event]->Fill(6.5,3.5,pe);
								break;
						case 29: adc[event]->Fill(7.5,3.5,pe);
								break;
						case 30: adc[event]->Fill(7.5,1.5,pe);
								break;
						case 31: adc[event]->Fill(6.5,1.5,pe);
								break;					
					}
					ene+=pe;
				}else if(chip==0x60){
					channel+=32;	
					pe = (val-ped[channel])/gain[channel];
					if(pe<1)pe=0;
					switch(channel){
						case 32: adc[event]->Fill(10.5,6.5,pe);
								break;
						case 33: adc[event]->Fill(11.5,6.5,pe);
								break;
						case 34: adc[event]->Fill(11.5,4.5,pe);
								break;
						case 35: adc[event]->Fill(10.5,4.5,pe);
								break;
						case 36: adc[event]->Fill(10.5,2.5,pe);
								break;
						case 37: adc[event]->Fill(11.5,2.5,pe);
								break;
						case 38: adc[event]->Fill(11.5,0.5,pe);
								break;
						case 39: adc[event]->Fill(10.5,0.5,pe);
								break;
						case 40: adc[event]->Fill(9.5,6.5,pe);
								break;
						case 41: adc[event]->Fill(8.5,6.5,pe);
								break;
						case 42: adc[event]->Fill(8.5,4.5,pe);
								break;
						case 43: adc[event]->Fill(9.5,4.5,pe);
								break;
						case 44: adc[event]->Fill(9.5,2.5,pe);
								break;
						case 45: adc[event]->Fill(8.5,2.5,pe);
								break;
						case 46: adc[event]->Fill(8.5,0.5,pe);
								break;
						case 47: adc[event]->Fill(9.5,0.5,pe);
								break;
						case 48: adc[event]->Fill(14.5,6.5,pe);
								break;
						case 49: adc[event]->Fill(15.5,6.5,pe);
								break;
						case 50: adc[event]->Fill(15.5,4.5,pe);
								break;
						case 51: adc[event]->Fill(14.5,4.5,pe);
								break;
						case 52: adc[event]->Fill(14.5,2.5,pe);
								break;
						case 53: adc[event]->Fill(15.5,2.5,pe);
								break;
						case 54: adc[event]->Fill(15.5,0.5,pe);
								break;
						case 55: adc[event]->Fill(14.5,0.5,pe);
								break;
						case 56: adc[event]->Fill(13.5,6.5,pe);
								break;
						case 57: adc[event]->Fill(12.5,6.5,pe);
								break;
						case 58: adc[event]->Fill(12.5,4.5,pe);
								break;
						case 59: adc[event]->Fill(13.5,4.5,pe);
								break;
						case 60: adc[event]->Fill(13.5,2.5,pe);
								break;
						case 61: adc[event]->Fill(12.5,2.5,pe);
								break;
						case 62: adc[event]->Fill(12.5,0.5,pe);
								break;
						case 63: adc[event]->Fill(13.5,0.5,pe);
								break;
					}
					ene+=pe;
				}
			}
		}
		if(ene<100) delete adc[event];
		event+=1;
		if(event%100==0)cout << event << " ";
	}
	fout->Write();
	fout->Close();
	delete fout;
	fout = NULL;

	return;
}
