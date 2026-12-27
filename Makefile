# GNU-unique symbols prevent dlclose; probe support so compiler aliases work too.
EXTRA_FLAGS := $(shell $(CXX) -fno-gnu-unique -x c++ -fsyntax-only /dev/null >/dev/null 2>&1 && printf '%s' '-fno-gnu-unique')

CXXFLAGS ?= -O2
override CXXFLAGS += -shared -fPIC -std=c++2b

all:
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(EXTRA_FLAGS) main.cpp dotDeco.cpp DotPassElement.cpp -o hypractive.so `pkg-config --cflags pixman-1 libdrm hyprland pangocairo libinput libudev wayland-server xkbcommon`

clean:
	rm ./hypractive.so
