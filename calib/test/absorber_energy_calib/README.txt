Oct 30, 2021

make gain curves on each channel and determine HV values for flat fielding.


* data

calibration data of absorbers from Harada on Oct 25 2021
radioactive source: 137Cs

UDP HV 51,53,54V

pedestal data were also obtained.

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

* gainCurveMPPCabsorber.C
