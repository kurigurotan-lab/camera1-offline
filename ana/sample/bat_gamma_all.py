#!/bin/python

import os

print "You should check the directory in bat*.sh."

nmin=1
nmax=100 # up to nmax

thickness=[8] # cm defined in gen_gamma.sh
xsize=[8]
#material="G4_CESIUM_IODIDE"
material="G4_PLASTIC_SC_VINYLTOLUENE"

beamon=10000 # x 100 times


#energy=[0.511,1.333,4.438]
energy=[1.333,4.438]

#random_seed=1
for e in energy:
    for thick in thickness:
        scatthickness=str(thick) # in meter
        for size in xsize:
            scatsize=str(size)
            for i in range(nmin,nmax+1):
                random_seed=i
                fname=scatsize+"cm"+scatthickness+"cmt"+str(e)+"MeV_"+str(i) # gen${fname}.root
                cmd="pjsub ./bat_gamma.sh -x NUM="+str(random_seed)+",NEVENT="+str(beamon)+",THICKNESS="+scatthickness+",XSIZE="+scatsize+",FNAME="+fname+",MATERIAL="+material+",ENERGY="+str(e)
                #print cmd
                os.system(cmd)
