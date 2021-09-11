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

OBJS_MAIN     =  $(addprefix $(OBJDIR)/, $(notdir $(SOURCES:.cc=.o))) ./ana.o 

DEPENDS   = $(OBJECTS:.o=.d)

.PHONY:all
all: ${TARGET_MAIN} 

${TARGET_MAIN}: ${OBJS_MAIN}
	${CXX} ${CXXFLAGS} ${LDFLAGS} -o $@ ${OBJS_MAIN} ${LIBS}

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

