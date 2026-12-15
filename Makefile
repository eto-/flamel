OBJS = flamel.o stgermain.o main.o attila.o sibilla.o evaristo.o giotto.o omero.o

CXXFLAGS := $(addprefix -I,${CAEN_INC} ${BOOST_INC}) $(shell root-config --cflags) -O2 -g -Wall -MMD -MP
LDFLAGS := $(addprefix -L,${CAEN_LIB} ${BOOST_LIB}) -g
LDLIBS := -lCAENDigitizer -lCAENComm -lCAENVME -lCAEN_FELib -lboost_program_options $(shell root-config --glibs) -lsndfile
LINK.o = $(CXX) $(LDFLAGS) $(TARGET_ARCH)

all: flamel

flamel: $(OBJS)

clean:
	rm -f flamel $(OBJS) $(OBJS:.o=.d)

-include $(OBJS:.o=.d)
