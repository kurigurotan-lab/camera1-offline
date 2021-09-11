28-01-2021

Plastic Scintilator 8cm

* edit
- bat_gamma_all.py

thickness=[8] # cm defined in gen_gamma.sh                                     xsize=[8]
#material="G4_CESIUM_IODIDE"            
material="G4_PLASTIC_SC_VINYLTOLUENE"

beamon=10000 # x 100 times

#energy=[0.511,1.333,4.438]
energy=[1.333,4.438]

- bat_gamma.sh
cd /disk/gamma/cta/work/katagiri/work/gammaeye/20121801_multiple_compton/build/result3

- gen_gamma_uniform.sh
uniformly generated from a squared region. We must use this for the analysis of pixelization (if not, particles may enter the edge of pixels).

/run/setCut 0.01 mm # to save disk space and CPU time, it is enough for fiber studies

* submit jobs of simulations
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3 % ./bat_gamma_all.py
 -> it submits bat_gamma.sh multiple times. bat_gamma.sh invokes gen_gamma_uniform.sh internally.

* hadd for quick analysis
This is not needed for detailed analysis in ./anaXX/.

(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3 % hadd gen8cm8cmt1.333MeV_all.root gen8cm8cmt1.333MeV_*.root

(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3 % hadd gen8cm8cmt4.438MeV_all.root gen8cm8cmt4.438MeV_*.root

* quick ROOT analysis (for single data)
You should edit user configurations in plotGen.C

(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result1 % root -b 'plotGen.C ("gen8cm8cmt1.333MeV.root", "gen8cm8cmt1.333MeV.pdf", 1.333)'


(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result1 % root -b 'plotGen.C ("gen8cm8cmt4.438MeV.root", "gen8cm8cmt4.438MeV.pdf", 4.438)'

(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result1 % root -b plotGenAll.C > & plotGenAll.log
.q

* (icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3 % cat ./send2icrlogin1tmp.sh 
#!/bin/sh

rsync -avz $1 icrlogin1:~/tmp/

If you connenct your local PC to icrlogin1:~/tmp/ by Winscp, for example,
you can immediately see the file you sent by this shell.

For example,
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3 % ./send2icrlogin1tmp.sh plotGenAll.pdf 



** ./anaX/
* ana13
major modification of analysis programs for pixelized analysis

