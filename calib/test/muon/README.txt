
* data 
UDP50V, gain 30, threshold DAC 600
time constant 25ns
Input8bitDAC after gain flattening is used.
measurement time : 9hr

* calibration
[katagiri@heag05 examples]$ ./calib.py

* fit
Copy macro fitPhotoElectronSpectrum.C from camera1-offline/calib/macro.

[katagiri@heag05 muon]$ root -b -q 'fitPhotoElectronSpectrum.C ( "20220126_muon.root" )'
