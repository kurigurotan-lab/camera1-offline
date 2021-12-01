Nov 29, 2021

make gain curves on each channel and determine HV values for flat fielding.

* data 

calibration data of absorbers from Harada on Nov 26, 2021
radioactive source: 137Cs at 15cm
gain: 30
Input8bitDAC　400(-1.62V)
90000events/data

UDP HV 51,52,54V
The difference between actual and UDP voltages is about 6.5V based on the measurement by Harada.

used channels are 49, 57 and 63.

pedestal data were also obtained.
(UDP 54V, self-trigger with low threshold)

* make a pedestal table from a pedestal data.
The example shell is on calib/examples/.
[katagiri@heag05 examples]$ ./ped_absorber.py

* make ADC histrograms using the pedestal table
The example shell is on calib/examples/.
[katagiri@heag05 examples]$ ./makeADCdist_absorber.py

* calib/macro/fitADCabsorber137Cs662keVonly.C
You copy it to your woking directroy.
This ROOT macro fits ADC distributions of scintillators, obtains conversion factors (keV/ch) and energy resolutions (keV;sigma) for peak energy, plots the results in the PDF file, and writes them to the file of the calibration table. 

You can see the details of this macro at the top of the macro.

* calib/macro/gainCurveMPPCabsorber.C
You copy it to your woking directroy.
 This ROOT macro obtains gain curves for each channel by fitting gain-HV dependences and the HV configurations where the gain (conversion factor) is the same for all channels. You can get the final HV configuration as a text file, copy and paste them on the HV setting files of EASIROC (Input8bitDAC1.txt, Input8bitDAC2.txt), and do the calibration again to obtain the final calibration file.



After calibration, the measurement was carried out by using the calibrated HV parameter.

* data
20211130_udp53v.dat

* make ADC histrograms using the pedestal table
The example shell is on calib/examples/.
[katagiri@heag05 examples]$ ./makeADCdist_absorber_final.py

* calib/macro/fitADCabsorber137Cs662keVonlyFinal.C
You copy it to your woking directroy.
This ROOT macro fits ADC distributions of scintillators, obtains conversion factors (keV/ch) and energy resolutions (keV;sigma) for peak energy, plots the results in the PDF file, and writes them to the file of the calibration table. 

You can see the details of this macro at the top of the macro.

The final conversion factors are stored in ./20211130_absorber_hv53v.cal

At this moment, the temperature correction has not been applied. So the final gain can vary depending on the tempereture at the final measurement. But the flatness of the gains seems to be good.
