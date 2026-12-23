CC = clang
CXX = clang++
CFLAGS = -std=gnu99 -O1 -g -Wall -I. -Iminifb/include
LIBS = -framework Cocoa -framework Carbon -framework QuartzCore \
	-framework Metal -framework MetalKit -framework CoreGraphics

# MiniFB, compilé directement depuis le sous-module
MFB_FLAGS = -O2 -DUSE_METAL_API -Iminifb/include -Iminifb/src
MFB_OBJ = $(addprefix obj/, MiniFB_common.o MiniFB_cpp.o MiniFB_cpu_x86.o MiniFB_internal.o \
	MiniFB_stretch.o MiniFB_stretch_avx2.o MiniFB_stretch_neon.o \
	MiniFB_stretch_sse2.o MiniFB_timer.o MiniFB_utf8.o \
	MacMiniFB.o OSXWindow.o OSXView.o OSXViewDelegate.o)

LIB_OBJ = obj/glide.o obj/mfb.o obj/window.o $(MFB_OBJ)

demo: obj/demo.o $(LIB_OBJ)
	$(CXX) -o $@ $^ $(LIBS)

bench: obj/bench.o $(LIB_OBJ)
	$(CXX) -o $@ $^ $(LIBS)

all: demo bench

obj/%.o: %.c glide.h conio.h | obj
	$(CC) $(CFLAGS) -c -o $@ $<

obj/%.o: minifb/src/%.c | obj
	$(CC) -std=gnu11 $(MFB_FLAGS) -c -o $@ $<

obj/%.o: minifb/src/%.cpp | obj
	$(CXX) -std=c++11 $(MFB_FLAGS) -c -o $@ $<

obj/%.o: minifb/src/macos/%.m | obj
	$(CC) -std=gnu11 $(MFB_FLAGS) -c -o $@ $<

obj/%.o: %.m | obj
	$(CC) -c -o $@ $<

obj:
	mkdir -p obj

clean:
	rm -rf obj demo bench

.PHONY: all clean
