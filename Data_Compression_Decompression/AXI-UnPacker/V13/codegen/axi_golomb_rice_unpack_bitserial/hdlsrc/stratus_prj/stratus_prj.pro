#################################################
# Stratus IDE project file generated;
# Stratus IDE project file format version: 2
#################################################
CONFIG   += console
CONFIG   -= app_bundle
CONFIG   -= qt

STRATUSHOME = $$(STRATUS_HOME)
SYSTEMCHOME = $$(STRATUS_HOME)/tools.lnx86/stratus/systemc/2.3.3

TEMPLATE = app
INCLUDEPATH += $${SYSTEMCHOME}/include
INCLUDEPATH += $${SYSTEMCHOME}/include/tlm
INCLUDEPATH += $${STRATUSHOME}/share/stratus/include
INCLUDEPATH += ./bdw_work/wrappers
INCLUDEPATH += ./
INCLUDEPATH += memlib/c_parts

SOURCES += \ 
		axi_golomb_rice_unpack_bitserial_fixpt.cc \ 
		main.cc \ 
		system.cc \ 
		tb.cc \ 
		memlib/c_parts/SPRAM.cc \ 
		memlib/c_parts/DPRAM.cc \ 

HEADERS += \ 
		axi_golomb_rice_unpack_bitserial_fixpt.h \ 
		axi_golomb_rice_unpack_bitserial_fixpt_types.h \ 
		axi_golomb_rice_unpack_bitserial_fixptClass.hpp \ 
		axi_golomb_rice_unpack_bitserial_fixptClass_tb.hpp \ 
		hlsutils.hpp \ 
		rtwtypes.hpp \ 
		system.h \ 
		tb.h \ 
		memlib/c_parts/SPRAM.h \ 
		memlib/c_parts/DPRAM.h \ 

OTHER_FILES += \ 
		Makefile \ 
		project.tcl \ 

