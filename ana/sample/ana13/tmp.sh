#!/bin/bash
### ana13.sh, not used for main analysis using the batch system, but for debugging using icrhome02

echo "Start ana.sh..."
date

source ../../../init.sh

#for e in 2 4 6 8 10
#do

xres=2
eres_factor=1.0
#e=4.438
e=1.333

size=8cm8cmt

./ana<<EOF
../gen${size}${e}MeV_1.root
./anatmp.root
${e}
${xres}
${eres_factor}
EOF

#done

echo "End ana.sh."
date


