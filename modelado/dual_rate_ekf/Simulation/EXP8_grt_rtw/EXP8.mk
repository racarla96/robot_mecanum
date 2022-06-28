###########################################################################
## Makefile generated for component 'EXP8'. 
## 
## Makefile     : EXP8.mk
## Generated on : Wed Jun 22 15:31:22 2022
## Final product: $(RELATIVE_PATH_TO_ANCHOR)\EXP8.exe
## Product type : executable
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile
# COMPILER_COMMAND_FILE   Compiler command listing model reference header paths
# CMD_FILE                Command file

PRODUCT_NAME              = EXP8
MAKEFILE                  = EXP8.mk
MATLAB_ROOT               = C:\PROGRA~1\MATLAB\R2021b
MATLAB_BIN                = C:\PROGRA~1\MATLAB\R2021b\bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)\win64
START_DIR                 = C:\Users\Rafael\Documents\GitHub\MECANUM_WHEEL_MOBILE_3nd_iteration\Simulation
SOLVER                    = 
SOLVER_OBJ                = 
CLASSIC_INTERFACE         = 0
TGT_FCN_LIB               = ISO_C
MODEL_HAS_DYNAMICALLY_LOADED_SFCNS = 0
RELATIVE_PATH_TO_ANCHOR   = ..
COMPILER_COMMAND_FILE     = EXP8_comp.rsp
CMD_FILE                  = EXP8.rsp
C_STANDARD_OPTS           = 
CPP_STANDARD_OPTS         = 
NODEBUG                   = 1
LIBSM_SSCI_VCX64_OBJS     = 
LIBSM_VCX64_OBJS          = 
LIBPM_MATH_VCX64_OBJS     = 
LIBSSC_SLI_VCX64_OBJS     = 
LIBSSC_CORE_VCX64_OBJS    = 
LIBNE_VCX64_OBJS          = 
LIBMC_VCX64_OBJS          = 
LIBEX_VCX64_OBJS          = 
LIBPM_VCX64_OBJS          = 

###########################################################################
## TOOLCHAIN SPECIFICATIONS
###########################################################################

# Toolchain Name:          Microsoft Visual C++ 2019 v16.0 | nmake (64-bit Windows)
# Supported Version(s):    16.0
# ToolchainInfo Version:   2021b
# Specification Revision:  1.0
# 
#-------------------------------------------
# Macros assumed to be defined elsewhere
#-------------------------------------------

# NODEBUG
# cvarsdll
# cvarsmt
# conlibsmt
# ldebug
# conflags
# cflags

#-----------
# MACROS
#-----------

MW_EXTERNLIB_DIR    = $(MATLAB_ROOT)\extern\lib\win64\microsoft
MW_LIB_DIR          = $(MATLAB_ROOT)\lib\win64
CPU                 = AMD64
APPVER              = 5.02
CVARSFLAG           = $(cvarsmt)
CFLAGS_ADDITIONAL   = -D_CRT_SECURE_NO_WARNINGS
CPPFLAGS_ADDITIONAL = -EHs -D_CRT_SECURE_NO_WARNINGS /wd4251
LIBS_TOOLCHAIN      = $(conlibs)

TOOLCHAIN_SRCS = 
TOOLCHAIN_INCS = 
TOOLCHAIN_LIBS = 

#------------------------
# BUILD TOOL COMMANDS
#------------------------

# C Compiler: Microsoft Visual C Compiler
CC = cl

# Linker: Microsoft Visual C Linker
LD = link

# C++ Compiler: Microsoft Visual C++ Compiler
CPP = cl

# C++ Linker: Microsoft Visual C++ Linker
CPP_LD = link

# Archiver: Microsoft Visual C/C++ Archiver
AR = lib

# MEX Tool: MEX Tool
MEX_PATH = $(MATLAB_ARCH_BIN)
MEX = "$(MEX_PATH)\mex"

# Download: Download
DOWNLOAD =

# Execute: Execute
EXECUTE = $(PRODUCT)

# Builder: NMAKE Utility
MAKE = nmake


#-------------------------
# Directives/Utilities
#-------------------------

CDEBUG              = -Zi
C_OUTPUT_FLAG       = -Fo
LDDEBUG             = /DEBUG
OUTPUT_FLAG         = -out:
CPPDEBUG            = -Zi
CPP_OUTPUT_FLAG     = -Fo
CPPLDDEBUG          = /DEBUG
OUTPUT_FLAG         = -out:
ARDEBUG             =
STATICLIB_OUTPUT_FLAG = -out:
MEX_DEBUG           = -g
RM                  = @del
ECHO                = @echo
MV                  = @ren
RUN                 = @cmd /C

#----------------------------------------
# "Faster Builds" Build Configuration
#----------------------------------------

ARFLAGS              = /nologo
CFLAGS               = $(cflags) $(CVARSFLAG) $(CFLAGS_ADDITIONAL) \
                       /Od /Oy-
CPPFLAGS             = /TP $(cflags) $(CVARSFLAG) $(CPPFLAGS_ADDITIONAL) \
                       /Od /Oy-
CPP_LDFLAGS          = $(ldebug) $(conflags) $(LIBS_TOOLCHAIN)
CPP_SHAREDLIB_LDFLAGS  = $(ldebug) $(conflags) $(LIBS_TOOLCHAIN) \
                         -dll -def:$(DEF_FILE)
DOWNLOAD_FLAGS       =
EXECUTE_FLAGS        =
LDFLAGS              = $(ldebug) $(conflags) $(LIBS_TOOLCHAIN)
MEX_CPPFLAGS         =
MEX_CPPLDFLAGS       =
MEX_CFLAGS           =
MEX_LDFLAGS          =
MAKE_FLAGS           = -f $(MAKEFILE)
SHAREDLIB_LDFLAGS    = $(ldebug) $(conflags) $(LIBS_TOOLCHAIN) \
                       -dll -def:$(DEF_FILE)



###########################################################################
## OUTPUT INFO
###########################################################################

PRODUCT = $(RELATIVE_PATH_TO_ANCHOR)\EXP8.exe
PRODUCT_TYPE = "executable"
BUILD_TYPE = "Top-Level Standalone Executable"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = 

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_BUILD_ARGS = -DCLASSIC_INTERFACE=0 -DALLOCATIONFCN=0 -DMAT_FILE=1 -DONESTEPFCN=1 -DTERMFCN=1 -DMULTI_INSTANCE_CODE=0 -DINTEGER_CODE=0 -DMT=0
DEFINES_CUSTOM = 
DEFINES_OPTS = -DTID01EQ=1
DEFINES_STANDARD = -DMODEL=EXP8 -DNUMST=4 -DNCSTATES=97 -DHAVESTDIO -DRT -DUSE_RTMODEL

DEFINES = $(DEFINES_BUILD_ARGS) $(DEFINES_CUSTOM) $(DEFINES_OPTS) $(DEFINES_STANDARD)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_create.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_setParameters.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_asserts.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_deriv.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_checkDynamics.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_compOutputs.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_asm_delegate.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_sim_delegate.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_mode_zero_crossings.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_logging.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_geometries.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gateway.c $(START_DIR)\EXP8_grt_rtw\pm_printf.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmt.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmtlog.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmtobs.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_0.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_1.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_1f.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_2.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_dc.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_il.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_all.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_act.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_exp.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_log.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_f.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_simulator.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmt.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmtlog.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmtobs.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_0.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_1.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_1f.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_2.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_dc.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_il.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_all.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_act.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_exp.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_log.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_f.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_simulator.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmt.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmtlog.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmtobs.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_0.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_1.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_1f.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_2.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_dc.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_il.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_all.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_act.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_exp.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_log.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_f.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_simulator.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmt.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmtlog.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmtobs.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_0.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_1.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_1f.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_2.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_dc.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_il.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_all.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_act.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_exp.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_log.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_f.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer.c $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_simulator.c $(MATLAB_ROOT)\rtw\c\src\rt_logging.c $(START_DIR)\EXP8_grt_rtw\rt_backsubrr_dbl.c $(START_DIR)\EXP8_grt_rtw\rt_forwardsubrr_dbl.c $(START_DIR)\EXP8_grt_rtw\rt_lu_real.c $(START_DIR)\EXP8_grt_rtw\rt_matrixlib_dbl.c $(START_DIR)\EXP8_grt_rtw\EXP8.c $(START_DIR)\EXP8_grt_rtw\EXP8_data.c $(START_DIR)\EXP8_grt_rtw\rtGetInf.c $(START_DIR)\EXP8_grt_rtw\rtGetNaN.c $(START_DIR)\EXP8_grt_rtw\rt_nonfinite.c $(START_DIR)\EXP8_grt_rtw\rt_zcfcn.c

MAIN_SRC = $(MATLAB_ROOT)\rtw\c\src\common\rt_main.c

ALL_SRCS = $(SRCS) $(MAIN_SRC)

###########################################################################
## OBJECTS
###########################################################################

OBJS = EXP8_33b6ee44_1.obj EXP8_33b6ee44_1_create.obj EXP8_33b6ee44_1_setParameters.obj EXP8_33b6ee44_1_asserts.obj EXP8_33b6ee44_1_deriv.obj EXP8_33b6ee44_1_checkDynamics.obj EXP8_33b6ee44_1_compOutputs.obj EXP8_33b6ee44_1_asm_delegate.obj EXP8_33b6ee44_1_sim_delegate.obj EXP8_33b6ee44_1_mode_zero_crossings.obj EXP8_33b6ee44_1_logging.obj EXP8_33b6ee44_1_geometries.obj EXP8_33b6ee44_1_gateway.obj pm_printf.obj EXP8_33b6ee44_4_gmt.obj EXP8_33b6ee44_4_gmtlog.obj EXP8_33b6ee44_4_gmtobs.obj EXP8_33b6ee44_4_slc_0.obj EXP8_33b6ee44_4_slc_1.obj EXP8_33b6ee44_4_slc_1f.obj EXP8_33b6ee44_4_slc_2.obj EXP8_33b6ee44_4_dc.obj EXP8_33b6ee44_4_initer_idae_ds.obj EXP8_33b6ee44_4_initer_idae_ds_obs_il.obj EXP8_33b6ee44_4_initer_idae_ds_obs_all.obj EXP8_33b6ee44_4_initer_idae_ds_obs_act.obj EXP8_33b6ee44_4_initer_idae_ds_obs_exp.obj EXP8_33b6ee44_4_initer_idae_ds_log.obj EXP8_33b6ee44_4_initer_idae_ds_f.obj EXP8_33b6ee44_4_initer_idae.obj EXP8_33b6ee44_4_initer.obj EXP8_33b6ee44_4.obj EXP8_33b6ee44_4_simulator.obj EXP8_33b6ee44_3_gmt.obj EXP8_33b6ee44_3_gmtlog.obj EXP8_33b6ee44_3_gmtobs.obj EXP8_33b6ee44_3_slc_0.obj EXP8_33b6ee44_3_slc_1.obj EXP8_33b6ee44_3_slc_1f.obj EXP8_33b6ee44_3_slc_2.obj EXP8_33b6ee44_3_dc.obj EXP8_33b6ee44_3_initer_idae_ds.obj EXP8_33b6ee44_3_initer_idae_ds_obs_il.obj EXP8_33b6ee44_3_initer_idae_ds_obs_all.obj EXP8_33b6ee44_3_initer_idae_ds_obs_act.obj EXP8_33b6ee44_3_initer_idae_ds_obs_exp.obj EXP8_33b6ee44_3_initer_idae_ds_log.obj EXP8_33b6ee44_3_initer_idae_ds_f.obj EXP8_33b6ee44_3_initer_idae.obj EXP8_33b6ee44_3_initer.obj EXP8_33b6ee44_3.obj EXP8_33b6ee44_3_simulator.obj EXP8_33b6ee44_2_gmt.obj EXP8_33b6ee44_2_gmtlog.obj EXP8_33b6ee44_2_gmtobs.obj EXP8_33b6ee44_2_slc_0.obj EXP8_33b6ee44_2_slc_1.obj EXP8_33b6ee44_2_slc_1f.obj EXP8_33b6ee44_2_slc_2.obj EXP8_33b6ee44_2_dc.obj EXP8_33b6ee44_2_initer_idae_ds.obj EXP8_33b6ee44_2_initer_idae_ds_obs_il.obj EXP8_33b6ee44_2_initer_idae_ds_obs_all.obj EXP8_33b6ee44_2_initer_idae_ds_obs_act.obj EXP8_33b6ee44_2_initer_idae_ds_obs_exp.obj EXP8_33b6ee44_2_initer_idae_ds_log.obj EXP8_33b6ee44_2_initer_idae_ds_f.obj EXP8_33b6ee44_2_initer_idae.obj EXP8_33b6ee44_2_initer.obj EXP8_33b6ee44_2.obj EXP8_33b6ee44_2_simulator.obj EXP8_33b6ee44_1_gmt.obj EXP8_33b6ee44_1_gmtlog.obj EXP8_33b6ee44_1_gmtobs.obj EXP8_33b6ee44_1_slc_0.obj EXP8_33b6ee44_1_slc_1.obj EXP8_33b6ee44_1_slc_1f.obj EXP8_33b6ee44_1_slc_2.obj EXP8_33b6ee44_1_dc.obj EXP8_33b6ee44_1_initer_idae_ds.obj EXP8_33b6ee44_1_initer_idae_ds_obs_il.obj EXP8_33b6ee44_1_initer_idae_ds_obs_all.obj EXP8_33b6ee44_1_initer_idae_ds_obs_act.obj EXP8_33b6ee44_1_initer_idae_ds_obs_exp.obj EXP8_33b6ee44_1_initer_idae_ds_log.obj EXP8_33b6ee44_1_initer_idae_ds_f.obj EXP8_33b6ee44_1_initer_idae.obj EXP8_33b6ee44_1_initer.obj EXP8_33b6ee44_1_simulator.obj rt_logging.obj rt_backsubrr_dbl.obj rt_forwardsubrr_dbl.obj rt_lu_real.obj rt_matrixlib_dbl.obj EXP8.obj EXP8_data.obj rtGetInf.obj rtGetNaN.obj rt_nonfinite.obj rt_zcfcn.obj

MAIN_OBJ = rt_main.obj

ALL_OBJS = $(OBJS) $(MAIN_OBJ)

###########################################################################
## PREBUILT OBJECT FILES
###########################################################################

PREBUILT_OBJS = 

###########################################################################
## LIBRARIES
###########################################################################

LIBS = $(MATLAB_ROOT)\toolbox\physmod\sm\ssci\lib\win64\sm_ssci_vcx64.lib $(MATLAB_ROOT)\toolbox\physmod\sm\core\lib\win64\sm_vcx64.lib $(MATLAB_ROOT)\toolbox\physmod\sm\math\lib\win64\pm_math_vcx64.lib $(MATLAB_ROOT)\toolbox\physmod\simscape\engine\sli\lib\win64\ssc_sli_vcx64.lib $(MATLAB_ROOT)\toolbox\physmod\simscape\engine\core\lib\win64\ssc_core_vcx64.lib $(MATLAB_ROOT)\toolbox\physmod\network_engine\lib\win64\ne_vcx64.lib $(MATLAB_ROOT)\toolbox\physmod\common\math\core\lib\win64\mc_vcx64.lib $(MATLAB_ROOT)\toolbox\physmod\common\external\library\lib\win64\ex_vcx64.lib $(MATLAB_ROOT)\toolbox\physmod\common\foundation\core\lib\win64\pm_vcx64.lib

###########################################################################
## SYSTEM LIBRARIES
###########################################################################

SYSTEM_LIBS = 

###########################################################################
## ADDITIONAL TOOLCHAIN FLAGS
###########################################################################

#---------------
# C Compiler
#---------------

CFLAGS_BASIC = $(DEFINES) @$(COMPILER_COMMAND_FILE)

CFLAGS = $(CFLAGS) $(CFLAGS_BASIC)

#-----------------
# C++ Compiler
#-----------------

CPPFLAGS_BASIC = $(DEFINES) @$(COMPILER_COMMAND_FILE)

CPPFLAGS = $(CPPFLAGS) $(CPPFLAGS_BASIC)

###########################################################################
## INLINED COMMANDS
###########################################################################


!include $(MATLAB_ROOT)\rtw\c\tools\vcdefs.mak


###########################################################################
## PHONY TARGETS
###########################################################################

.PHONY : all build buildobj clean info prebuild download execute set_environment_variables


all : build
	@cmd /C "@echo ### Successfully generated all binary outputs."


build : set_environment_variables prebuild $(PRODUCT)


buildobj : set_environment_variables prebuild $(OBJS) $(PREBUILT_OBJS) $(LIBS)
	@cmd /C "@echo ### Successfully generated all binary outputs."


prebuild : 


download : $(PRODUCT)


execute : download
	@cmd /C "@echo ### Invoking postbuild tool "Execute" ..."
	$(EXECUTE) $(EXECUTE_FLAGS)
	@cmd /C "@echo ### Done invoking postbuild tool."


set_environment_variables : 
	@set INCLUDE=$(INCLUDES);$(INCLUDE)
	@set LIB=$(LIB)


###########################################################################
## FINAL TARGET
###########################################################################

#-------------------------------------------
# Create a standalone executable            
#-------------------------------------------

$(PRODUCT) : $(OBJS) $(PREBUILT_OBJS) $(LIBS) $(MAIN_OBJ)
	@cmd /C "@echo ### Creating standalone executable "$(PRODUCT)" ..."
	$(LD) $(LDFLAGS) -out:$(PRODUCT) @$(CMD_FILE) $(LIBS) $(SYSTEM_LIBS) $(TOOLCHAIN_LIBS)
	@cmd /C "@echo ### Created: $(PRODUCT)"


###########################################################################
## INTERMEDIATE TARGETS
###########################################################################

#---------------------
# SOURCE-TO-OBJECT
#---------------------

.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(RELATIVE_PATH_TO_ANCHOR)}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(RELATIVE_PATH_TO_ANCHOR)}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\sm\ssci\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\sm\ssci\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\sm\core\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\sm\core\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\sm\math\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\sm\math\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\simscape\engine\sli\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\simscape\engine\sli\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\simscape\engine\core\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\simscape\engine\core\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\simscape\compiler\core\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\simscape\compiler\core\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\network_engine\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\network_engine\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\common\math\core\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\common\math\core\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\common\lang\core\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\common\lang\core\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\common\external\library\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\common\external\library\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\common\foundation\core\c\win64}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\toolbox\physmod\common\foundation\core\c\win64}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(START_DIR)}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(START_DIR)}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(START_DIR)\EXP8_grt_rtw}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(START_DIR)\EXP8_grt_rtw}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\rtw\c\src}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\rtw\c\src}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\simulink\src}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(MATLAB_ROOT)\simulink\src}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


EXP8_33b6ee44_1.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1.c


EXP8_33b6ee44_1_create.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_create.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_create.c


EXP8_33b6ee44_1_setParameters.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_setParameters.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_setParameters.c


EXP8_33b6ee44_1_asserts.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_asserts.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_asserts.c


EXP8_33b6ee44_1_deriv.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_deriv.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_deriv.c


EXP8_33b6ee44_1_checkDynamics.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_checkDynamics.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_checkDynamics.c


EXP8_33b6ee44_1_compOutputs.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_compOutputs.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_compOutputs.c


EXP8_33b6ee44_1_asm_delegate.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_asm_delegate.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_asm_delegate.c


EXP8_33b6ee44_1_sim_delegate.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_sim_delegate.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_sim_delegate.c


EXP8_33b6ee44_1_mode_zero_crossings.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_mode_zero_crossings.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_mode_zero_crossings.c


EXP8_33b6ee44_1_logging.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_logging.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_logging.c


EXP8_33b6ee44_1_geometries.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_geometries.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_geometries.c


EXP8_33b6ee44_1_gateway.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gateway.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gateway.c


pm_printf.obj : $(START_DIR)\EXP8_grt_rtw\pm_printf.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\pm_printf.c


EXP8_33b6ee44_4_gmt.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmt.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmt.c


EXP8_33b6ee44_4_gmtlog.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmtlog.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmtlog.c


EXP8_33b6ee44_4_gmtobs.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmtobs.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_gmtobs.c


EXP8_33b6ee44_4_slc_0.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_0.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_0.c


EXP8_33b6ee44_4_slc_1.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_1.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_1.c


EXP8_33b6ee44_4_slc_1f.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_1f.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_1f.c


EXP8_33b6ee44_4_slc_2.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_2.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_slc_2.c


EXP8_33b6ee44_4_dc.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_dc.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_dc.c


EXP8_33b6ee44_4_initer_idae_ds.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds.c


EXP8_33b6ee44_4_initer_idae_ds_obs_il.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_il.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_il.c


EXP8_33b6ee44_4_initer_idae_ds_obs_all.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_all.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_all.c


EXP8_33b6ee44_4_initer_idae_ds_obs_act.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_act.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_act.c


EXP8_33b6ee44_4_initer_idae_ds_obs_exp.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_exp.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_obs_exp.c


EXP8_33b6ee44_4_initer_idae_ds_log.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_log.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_log.c


EXP8_33b6ee44_4_initer_idae_ds_f.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_f.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae_ds_f.c


EXP8_33b6ee44_4_initer_idae.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer_idae.c


EXP8_33b6ee44_4_initer.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_initer.c


EXP8_33b6ee44_4.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4.c


EXP8_33b6ee44_4_simulator.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_simulator.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_4_simulator.c


EXP8_33b6ee44_3_gmt.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmt.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmt.c


EXP8_33b6ee44_3_gmtlog.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmtlog.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmtlog.c


EXP8_33b6ee44_3_gmtobs.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmtobs.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_gmtobs.c


EXP8_33b6ee44_3_slc_0.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_0.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_0.c


EXP8_33b6ee44_3_slc_1.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_1.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_1.c


EXP8_33b6ee44_3_slc_1f.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_1f.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_1f.c


EXP8_33b6ee44_3_slc_2.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_2.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_slc_2.c


EXP8_33b6ee44_3_dc.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_dc.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_dc.c


EXP8_33b6ee44_3_initer_idae_ds.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds.c


EXP8_33b6ee44_3_initer_idae_ds_obs_il.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_il.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_il.c


EXP8_33b6ee44_3_initer_idae_ds_obs_all.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_all.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_all.c


EXP8_33b6ee44_3_initer_idae_ds_obs_act.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_act.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_act.c


EXP8_33b6ee44_3_initer_idae_ds_obs_exp.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_exp.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_obs_exp.c


EXP8_33b6ee44_3_initer_idae_ds_log.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_log.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_log.c


EXP8_33b6ee44_3_initer_idae_ds_f.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_f.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae_ds_f.c


EXP8_33b6ee44_3_initer_idae.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer_idae.c


EXP8_33b6ee44_3_initer.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_initer.c


EXP8_33b6ee44_3.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3.c


EXP8_33b6ee44_3_simulator.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_simulator.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_3_simulator.c


EXP8_33b6ee44_2_gmt.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmt.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmt.c


EXP8_33b6ee44_2_gmtlog.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmtlog.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmtlog.c


EXP8_33b6ee44_2_gmtobs.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmtobs.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_gmtobs.c


EXP8_33b6ee44_2_slc_0.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_0.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_0.c


EXP8_33b6ee44_2_slc_1.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_1.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_1.c


EXP8_33b6ee44_2_slc_1f.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_1f.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_1f.c


EXP8_33b6ee44_2_slc_2.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_2.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_slc_2.c


EXP8_33b6ee44_2_dc.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_dc.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_dc.c


EXP8_33b6ee44_2_initer_idae_ds.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds.c


EXP8_33b6ee44_2_initer_idae_ds_obs_il.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_il.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_il.c


EXP8_33b6ee44_2_initer_idae_ds_obs_all.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_all.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_all.c


EXP8_33b6ee44_2_initer_idae_ds_obs_act.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_act.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_act.c


EXP8_33b6ee44_2_initer_idae_ds_obs_exp.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_exp.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_obs_exp.c


EXP8_33b6ee44_2_initer_idae_ds_log.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_log.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_log.c


EXP8_33b6ee44_2_initer_idae_ds_f.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_f.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae_ds_f.c


EXP8_33b6ee44_2_initer_idae.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer_idae.c


EXP8_33b6ee44_2_initer.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_initer.c


EXP8_33b6ee44_2.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2.c


EXP8_33b6ee44_2_simulator.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_simulator.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_2_simulator.c


EXP8_33b6ee44_1_gmt.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmt.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmt.c


EXP8_33b6ee44_1_gmtlog.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmtlog.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmtlog.c


EXP8_33b6ee44_1_gmtobs.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmtobs.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_gmtobs.c


EXP8_33b6ee44_1_slc_0.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_0.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_0.c


EXP8_33b6ee44_1_slc_1.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_1.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_1.c


EXP8_33b6ee44_1_slc_1f.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_1f.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_1f.c


EXP8_33b6ee44_1_slc_2.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_2.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_slc_2.c


EXP8_33b6ee44_1_dc.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_dc.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_dc.c


EXP8_33b6ee44_1_initer_idae_ds.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds.c


EXP8_33b6ee44_1_initer_idae_ds_obs_il.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_il.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_il.c


EXP8_33b6ee44_1_initer_idae_ds_obs_all.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_all.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_all.c


EXP8_33b6ee44_1_initer_idae_ds_obs_act.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_act.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_act.c


EXP8_33b6ee44_1_initer_idae_ds_obs_exp.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_exp.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_obs_exp.c


EXP8_33b6ee44_1_initer_idae_ds_log.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_log.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_log.c


EXP8_33b6ee44_1_initer_idae_ds_f.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_f.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae_ds_f.c


EXP8_33b6ee44_1_initer_idae.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer_idae.c


EXP8_33b6ee44_1_initer.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_initer.c


EXP8_33b6ee44_1_simulator.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_simulator.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_33b6ee44_1_simulator.c


rt_logging.obj : $(MATLAB_ROOT)\rtw\c\src\rt_logging.c
	$(CC) $(CFLAGS) -Fo"$@" $(MATLAB_ROOT)\rtw\c\src\rt_logging.c


rt_backsubrr_dbl.obj : $(START_DIR)\EXP8_grt_rtw\rt_backsubrr_dbl.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\rt_backsubrr_dbl.c


rt_forwardsubrr_dbl.obj : $(START_DIR)\EXP8_grt_rtw\rt_forwardsubrr_dbl.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\rt_forwardsubrr_dbl.c


rt_lu_real.obj : $(START_DIR)\EXP8_grt_rtw\rt_lu_real.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\rt_lu_real.c


rt_matrixlib_dbl.obj : $(START_DIR)\EXP8_grt_rtw\rt_matrixlib_dbl.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\rt_matrixlib_dbl.c


EXP8.obj : $(START_DIR)\EXP8_grt_rtw\EXP8.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8.c


EXP8_data.obj : $(START_DIR)\EXP8_grt_rtw\EXP8_data.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\EXP8_data.c


rtGetInf.obj : $(START_DIR)\EXP8_grt_rtw\rtGetInf.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\rtGetInf.c


rtGetNaN.obj : $(START_DIR)\EXP8_grt_rtw\rtGetNaN.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\rtGetNaN.c


rt_nonfinite.obj : $(START_DIR)\EXP8_grt_rtw\rt_nonfinite.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\rt_nonfinite.c


rt_zcfcn.obj : $(START_DIR)\EXP8_grt_rtw\rt_zcfcn.c
	$(CC) $(CFLAGS) -Fo"$@" $(START_DIR)\EXP8_grt_rtw\rt_zcfcn.c


rt_main.obj : $(MATLAB_ROOT)\rtw\c\src\common\rt_main.c
	$(CC) $(CFLAGS) -Fo"$@" $(MATLAB_ROOT)\rtw\c\src\common\rt_main.c


#------------------------
# BUILDABLE LIBRARIES
#------------------------

$(MATLAB_ROOT)\toolbox\physmod\sm\ssci\lib\win64\sm_ssci_vcx64.lib : $(LIBSM_SSCI_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBSM_SSCI_VCX64_OBJS)


$(MATLAB_ROOT)\toolbox\physmod\sm\core\lib\win64\sm_vcx64.lib : $(LIBSM_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBSM_VCX64_OBJS)


$(MATLAB_ROOT)\toolbox\physmod\sm\math\lib\win64\pm_math_vcx64.lib : $(LIBPM_MATH_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBPM_MATH_VCX64_OBJS)


$(MATLAB_ROOT)\toolbox\physmod\simscape\engine\sli\lib\win64\ssc_sli_vcx64.lib : $(LIBSSC_SLI_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBSSC_SLI_VCX64_OBJS)


$(MATLAB_ROOT)\toolbox\physmod\simscape\engine\core\lib\win64\ssc_core_vcx64.lib : $(LIBSSC_CORE_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBSSC_CORE_VCX64_OBJS)


$(MATLAB_ROOT)\toolbox\physmod\network_engine\lib\win64\ne_vcx64.lib : $(LIBNE_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBNE_VCX64_OBJS)


$(MATLAB_ROOT)\toolbox\physmod\common\math\core\lib\win64\mc_vcx64.lib : $(LIBMC_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBMC_VCX64_OBJS)


$(MATLAB_ROOT)\toolbox\physmod\common\external\library\lib\win64\ex_vcx64.lib : $(LIBEX_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBEX_VCX64_OBJS)


$(MATLAB_ROOT)\toolbox\physmod\common\foundation\core\lib\win64\pm_vcx64.lib : $(LIBPM_VCX64_OBJS)
	@cmd /C "@echo ### Creating static library $@ ..."
	$(AR) $(ARFLAGS) -out:$@ $(LIBPM_VCX64_OBJS)


###########################################################################
## DEPENDENCIES
###########################################################################

$(ALL_OBJS) : rtw_proj.tmw $(COMPILER_COMMAND_FILE) $(MAKEFILE)


###########################################################################
## MISCELLANEOUS TARGETS
###########################################################################

info : 
	@cmd /C "@echo ### PRODUCT = $(PRODUCT)"
	@cmd /C "@echo ### PRODUCT_TYPE = $(PRODUCT_TYPE)"
	@cmd /C "@echo ### BUILD_TYPE = $(BUILD_TYPE)"
	@cmd /C "@echo ### INCLUDES = $(INCLUDES)"
	@cmd /C "@echo ### DEFINES = $(DEFINES)"
	@cmd /C "@echo ### ALL_SRCS = $(ALL_SRCS)"
	@cmd /C "@echo ### ALL_OBJS = $(ALL_OBJS)"
	@cmd /C "@echo ### LIBS = $(LIBS)"
	@cmd /C "@echo ### MODELREF_LIBS = $(MODELREF_LIBS)"
	@cmd /C "@echo ### SYSTEM_LIBS = $(SYSTEM_LIBS)"
	@cmd /C "@echo ### TOOLCHAIN_LIBS = $(TOOLCHAIN_LIBS)"
	@cmd /C "@echo ### CFLAGS = $(CFLAGS)"
	@cmd /C "@echo ### LDFLAGS = $(LDFLAGS)"
	@cmd /C "@echo ### SHAREDLIB_LDFLAGS = $(SHAREDLIB_LDFLAGS)"
	@cmd /C "@echo ### CPPFLAGS = $(CPPFLAGS)"
	@cmd /C "@echo ### CPP_LDFLAGS = $(CPP_LDFLAGS)"
	@cmd /C "@echo ### CPP_SHAREDLIB_LDFLAGS = $(CPP_SHAREDLIB_LDFLAGS)"
	@cmd /C "@echo ### ARFLAGS = $(ARFLAGS)"
	@cmd /C "@echo ### MEX_CFLAGS = $(MEX_CFLAGS)"
	@cmd /C "@echo ### MEX_CPPFLAGS = $(MEX_CPPFLAGS)"
	@cmd /C "@echo ### MEX_LDFLAGS = $(MEX_LDFLAGS)"
	@cmd /C "@echo ### MEX_CPPLDFLAGS = $(MEX_CPPLDFLAGS)"
	@cmd /C "@echo ### DOWNLOAD_FLAGS = $(DOWNLOAD_FLAGS)"
	@cmd /C "@echo ### EXECUTE_FLAGS = $(EXECUTE_FLAGS)"
	@cmd /C "@echo ### MAKE_FLAGS = $(MAKE_FLAGS)"


clean : 
	$(ECHO) "### Deleting all derived files..."
	@if exist $(PRODUCT) $(RM) $(PRODUCT)
	$(RM) $(ALL_OBJS)
	$(ECHO) "### Deleted all derived files."


