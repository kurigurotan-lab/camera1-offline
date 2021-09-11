# Makefile
CXX      = g++
ROOTLIBS    = $(shell root-config --libs)
ROOTGLIBS   = $(shell root-config --glibs)
ROOTFLAGS   = $(shell root-config --cflags)

#LDFLAGS  = -g # for debug
LDFLAGS  = -std=c++11 # needed for <functional>
CXXFLAGS_DEF = $(ROOTFLAGS) -Wall -O3
CXXFLAGS = $(CXXFLAGS_DEF) 

INCS	= -I./include

LIBS     = $(ROOTGLIBS) -lm -lGeom
# -lGeom required for ROOT geometry

BIN_DIR = ./bin

TARGET_MAIN1   =  $(BIN_DIR)/calib 
TARGET_MAIN2	=	$(BIN_DIR)/makeADCdist
TARGET_MAIN3	=	$(BIN_DIR)/pedestal

TARGET_MAIN   =  ${TARGET_MAIN1} ${TARGET_MAIN2} ${TARGET_MAIN3}

SRCDIR    = ./src
ifeq "$(strip $(SRCDIR))" ""
  SRCDIR  = .
endif
SOURCES   = $(wildcard $(SRCDIR)/*.cc)
OBJDIR    = ./obj
ifeq "$(strip $(OBJDIR))" ""
  OBJDIR  = .
endif

#OBJS_MAIN     =  $(addprefix $(OBJDIR)/, $(notdir $(SOURCES:.cc=.o)))  
OBJS_MAIN1     =  $(addprefix $(OBJDIR)/, calib.o EASIROC.o)  
OBJS_MAIN2     =  $(addprefix $(OBJDIR)/, makeADCdist.o EASIROC.o)  
OBJS_MAIN3     =  $(addprefix $(OBJDIR)/, pedestal.o EASIROC.o)  
OBJS_MAIN	= ${OBJS_MAIN1} ${OBJS_MAIN2} ${OBJS_MAIN3}

DEPENDS   = $(OBJECTS:.o=.d)

.PHONY:all
all: ${TARGET_MAIN}

${TARGET_MAIN1}: ${OBJS_MAIN1}
	${CXX} ${CXXFLAGS} ${LDFLAGS} -o $@ ${OBJS_MAIN1} ${LIBS}
${TARGET_MAIN2}: ${OBJS_MAIN2}
	${CXX} ${CXXFLAGS} ${LDFLAGS} -o $@ ${OBJS_MAIN2} ${LIBS}
${TARGET_MAIN3}: ${OBJS_MAIN3}
	${CXX} ${CXXFLAGS} ${LDFLAGS} -o $@ ${OBJS_MAIN3} ${LIBS}



.SUFFIXES: .cc .o


$(OBJDIR)/%.o: $(SRCDIR)/%.cc
	-mkdir -p $(OBJDIR)
	${CXX} ${LDFLAGS} ${CXXFLAGS} ${INCS} -o $@ -c $<


.cc.o:
	${CXX} ${LDFLAGS} ${CXXFLAGS} ${INCS} -c $<



.PHONY: clean
clean:
	rm -f ${OBJS_MAIN} ${TARGET_MAIN} ${DEPENDS}

-include ${DEPENDS}

