#!/bin/sh

#PJM -L "rscunit=common"
#PJM -L "rscgrp=A"
####PJM -L "rscgrp=B"
#PJM -L "vnode=1"
#PJM -L "vnode-core=1"
#PJM -L "vnode-mem=5Gi"

cd /disk/gamma/cta/work/katagiri/work/gammaeye/20121801_multiple_compton/build/result3

./gen_gamma_uniform.sh ./gen${FNAME}.root ${THICKNESS} ${XSIZE} ${MATERIAL} ${NUM} ${NUM} ${NEVENT} ${ENERGY} 



