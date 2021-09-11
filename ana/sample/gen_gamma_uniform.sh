#!/bin/tcsh

pushd ../../
source init.csh
popd

set halfsize=`echo "${3}/2" | bc`
echo "gps half size ="${halfsize}

../main <<EOF
/gps/number 1
/gps/particle gamma
/ana/verbose 0

/gps/direction 0. 0. 1.
# /gps/position 0. 0. -1. cm
/gps/pos/type Plane
/gps/pos/shape Square
/gps/pos/centre 0 0 -1 cm
/gps/pos/halfx ${halfsize}
/gps/pos/halfy ${halfsize}


/run/setCut 0.01 mm # to save disk space and CPU time, it is enough for fiber studies

/ana/filename $1
/det/scatThickness $2 cm
/det/scatXsize $3 cm
/det/scatMaterial $4
/gps/energy $8 MeV 
/random/setSeeds $5 $6
/run/beamOn $7
exit
EOF
