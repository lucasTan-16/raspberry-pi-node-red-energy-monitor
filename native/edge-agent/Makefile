CXX ?= g++
CROSS_COMPILE ?= aarch64-linux-gnu-
SYSROOT ?=
TARGET := bin/energy-edge-agent
SOURCE := src/main.cpp

CPPFLAGS += $(if $(SYSROOT),--sysroot=$(SYSROOT))
CXXFLAGS += -std=c++17 -O2 -g -Wall -Wextra -Wpedantic -Wconversion
LDFLAGS += $(if $(SYSROOT),--sysroot=$(SYSROOT))
LDLIBS += -lsqlite3

.PHONY: all native cross clean install

all: native

native:
	$(MAKE) $(TARGET) CXX=g++

cross:
	$(MAKE) $(TARGET) CXX=$(CROSS_COMPILE)g++

$(TARGET): $(SOURCE)
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

install: $(TARGET)
	install -D -m 0755 $(TARGET) $(DESTDIR)/usr/local/bin/energy-edge-agent

clean:
	rm -rf bin
