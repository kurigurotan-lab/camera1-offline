#!/bin/python

import os

print "You should check the directory in bat*.sh."

#nmin=1
#nmax=6 # up to nmax-1

thickness=[8] # cm defined in gen_gamma.sh
xsize=[8]
material="G4_PLASTIC_SC_VINYLTOLUENE"

beamon=1000000 # too small for study of multiple Compton, it dependes on detector
# beamon=10000000


#energy=[0.511,1.333,4.438]
energy=[1.333,4.438]
#energy=[1.333]
random_seed=1
for e in energy:
#    for i in range(nmin,nmax):
    for thick in thickness:
        for size in xsize:
            scatthickness=str(thick) # in meter
            scatsize=str(size)
            fname=scatsize+"cm"+scatthickness+"cmt"+str(e)+"MeV" # gen${fname}.root
            cmd="pjsub ./bat_gamma.sh -x NUM="+str(random_seed)+",NEVENT="+str(beamon)+",THICKNESS="+scatthickness+",XSIZE="+scatsize+",FNAME="+fname+",MATERIAL="+material+",ENERGY="+str(e)
            #print cmd
            os.system(cmd)
            random_seed=random_seed+1
