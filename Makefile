EE_BIN = BOOT.ELF
EE_OBJS = launcher.o
EE_LDFLAGS = -L$(PS2SDK)/ee/lib
EE_LIBS = -lpatches -lkernel -lc

all: $(EE_BIN)

clean:
	rm -f $(EE_BIN) $(EE_OBJS)

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
