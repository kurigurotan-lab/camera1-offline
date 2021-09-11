# Makefile
CXX      = g++
ROOTLIBS    = $(shell root-config --libs)
ROOTGLIBS   = $(shell root-config --glibs)
ROOTFLAGS   = $(shell root-config --cflags)
#
CLHEP_INC_DIR = /disk/gamma/cta/work/katagiri/inst/geant4/geant4.10.04.p01-install/include/Geant4
CLHEP_LIB_DIR = /disk/gamma/cta/work/katagiri/inst/geant4/geant4.10.04.p01-install/lib64
CLHEP_LIB = G4clhep

#LDFLAGS  = -g # for debug
LDFLAGS  = -std=c++11 # needed for <functional>
CXXFLAGS_DEF = $(ROOTFLAGS) -Wall -O3
CXXFLAGS = $(CXXFLAGS_DEF) 

INCS	= -I./include -I${CLHEP_INC_DIR}

LIBS     = $(ROOTGLIBS) -lm -L${CLHEP_LIB_DIR} -l${CLHEP_LIB} -lGeom
# -lGeom required for ROOT geometry


TARGET_MAIN   =  ana
SRCDIR    = ./src
ifeq "$(strip $(SRCDIR))" ""
  SRCDIR  = .
endif
SOURCES   = $(wildcard $(SRCDIR)/*.cc)
OBJDIR    = ./obj
ifeq "$(strip $(OBJDIR))" ""
  OBJDIR  = .
endif
#OBJS_MAIN     =  ana.o gImath.o gIrecon.o gImc.o split.o gIIP.o gIgeom.o userExp.o
OBJS_MAIN     =  $(addprefix $(OBJDIR)/, $(notdir $(SOURCES:.cc=.o))) ./ana.o ./userExp.o

DEPENDS   = $(OBJECTS:.o=.d)

.PHONY:all
all: ${TARGET_MAIN} 

${TARGET_MAIN}: ${OBJS_MAIN}
	${CXX} ${CXXFLAGS} ${LDFLAGS} -o $@ ${OBJS_MAIN} ${LIBS}

.SUFFIXES: .cc .o


$(OBJDIR)/%.o: $(SRCDIR)/%.cc
	-mkdir -p $(OBJDIR)
	${CXX} ${CXXFLAGS} ${INCS} -o $@ -c $<


.cc.o:
	${CXX} ${LDFLAGS} ${CXXFLAGS} ${INCS} -c $<



.PHONY: clean
clean:
	rm -f ${OBJS_MAIN} ${TARGET_MAIN} ${DEPENDS}

-include ${DEPENDS}

