/*
 * EXP8_types.h
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "EXP8".
 *
 * Model version              : 3.124
 * Simulink Coder version : 9.6 (R2021b) 14-May-2021
 * C source code generated on : Wed Jun 22 15:31:11 2022
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_EXP8_types_h_
#define RTW_HEADER_EXP8_types_h_
#include "rtwtypes.h"
#include "builtin_typeid_types.h"
#include "multiword_types.h"
#include "zero_crossing_types.h"

/* Model Code Variants */
#ifndef DEFINED_TYPEDEF_FOR_packet_CA_BUS_
#define DEFINED_TYPEDEF_FOR_packet_CA_BUS_

typedef struct {
  real_T id;
  real_T data[30];
} packet_CA_BUS;

#endif

#ifndef DEFINED_TYPEDEF_FOR_packet_SC_BUS_
#define DEFINED_TYPEDEF_FOR_packet_SC_BUS_

typedef struct {
  real_T id;
  real_T data[9];
  real_T id_ca;
  real_T k;
} packet_SC_BUS;

#endif

#ifndef struct_tag_WbtaDBrhZRfpuEBiDNtZUB
#define struct_tag_WbtaDBrhZRfpuEBiDNtZUB

struct tag_WbtaDBrhZRfpuEBiDNtZUB
{
  int32_T isInitialized;
};

#endif                                 /* struct_tag_WbtaDBrhZRfpuEBiDNtZUB */

#ifndef typedef_comm_internal_BernoulliBinary_T
#define typedef_comm_internal_BernoulliBinary_T

typedef struct tag_WbtaDBrhZRfpuEBiDNtZUB comm_internal_BernoulliBinary_T;

#endif                             /* typedef_comm_internal_BernoulliBinary_T */

/* Parameters for system: '<S13>/Subsystem' */
typedef struct P_Subsystem_EXP8_T_ P_Subsystem_EXP8_T;

/* Parameters for system: '<S23>/NEGATIVE Edge' */
typedef struct P_NEGATIVEEdge_EXP8_T_ P_NEGATIVEEdge_EXP8_T;

/* Parameters for system: '<S23>/POSITIVE Edge' */
typedef struct P_POSITIVEEdge_EXP8_T_ P_POSITIVEEdge_EXP8_T;

/* Parameters (default storage) */
typedef struct P_EXP8_T_ P_EXP8_T;

/* Forward declaration for rtModel */
typedef struct tag_RTM_EXP8_T RT_MODEL_EXP8_T;

#endif                                 /* RTW_HEADER_EXP8_types_h_ */
