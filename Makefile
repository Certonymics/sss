CFLAGS += -g -O2 -std=c99 -pedantic \
	-Wall -Wshadow -Wpointer-arith -Wcast-qual -Wformat -Wformat-security \
	-Werror=format-security -Wstrict-prototypes -Wmissing-prototypes \
	-D_FORTIFY_SOURCE=2 -fPIC -fno-strict-overflow
SRCS = hazmat.c randombytes.c sss.c tweetnacl.c
OBJS := ${SRCS:.c=.o}
UNAME_S := $(shell uname -s)

all: libsss.a

USE_AR = 
ifneq (,$(findstring emcc,$(CC)))
  USE_AR = 1
endif
ifeq ($(UNAME_S),Linux)
  USE_AR = 1
endif
libsss.a: $(OBJS)
ifdef USE_AR
	$(AR) -rcs libsss.a $^
else
	libtool -static -o libsss.a $^
endif

randombytes/librandombytes.a:
	$(MAKE) -C randombytes librandombytes.a

# Force unrolling loops on hazmat.c
hazmat.o: CFLAGS += -funroll-loops

%.out: %.o randombytes/librandombytes.a
	$(CC) -o $@ $(CFLAGS) $(LDFLAGS) $^ $(LOADLIBES) $(LDLIBS)
	$(MEMCHECK) ./$@

test_hazmat.out: $(OBJS)
test_sss.out: $(OBJS)
# Supplies its own failing randombytes, so randombytes.o is left out
test_rng_failure.out: hazmat.o sss.o tweetnacl.o

.PHONY: check
check: test_hazmat.out test_sss.out test_rng_failure.out

.PHONY: clean
clean:
	$(MAKE) -C randombytes $@
	$(RM) *.o *.gch *.a *.out
