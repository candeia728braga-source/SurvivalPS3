APPNAME := SurvivalPS3
TARGET := $(APPNAME)
BUILD := build
SOURCES := src
INCLUDES := -Isrc -Isrc/platform -Isrc/render
CXXFLAGS := -O2 -Wall -Wextra -std=c++17
CFLAGS := -O2 -Wall -Wextra
LIBS := -lstdc++

include $(PSL1GHT)/ppu_rules
