/*
 * EXP8_private.h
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

#ifndef RTW_HEADER_EXP8_private_h_
#define RTW_HEADER_EXP8_private_h_
#include "rtwtypes.h"
#include "builtin_typeid_types.h"
#include "multiword_types.h"
#include "zero_crossing_types.h"
#include "EXP8.h"

/* Private macros used by the generated code to access rtModel */
#ifndef rtmIsMajorTimeStep
#define rtmIsMajorTimeStep(rtm)        (((rtm)->Timing.simTimeStep) == MAJOR_TIME_STEP)
#endif

#ifndef rtmIsMinorTimeStep
#define rtmIsMinorTimeStep(rtm)        (((rtm)->Timing.simTimeStep) == MINOR_TIME_STEP)
#endif

#ifndef rtmSetTFinal
#define rtmSetTFinal(rtm, val)         ((rtm)->Timing.tFinal = (val))
#endif

#ifndef rtmSetTPtr
#define rtmSetTPtr(rtm, val)           ((rtm)->Timing.t = (val))
#endif

extern real_T rt_atan2d_snf(real_T u0, real_T u1);
extern void EXP8_Subsystem_Init(B_Subsystem_EXP8_T *localB, P_Subsystem_EXP8_T
  *localP);
extern void EXP8_Subsystem(RT_MODEL_EXP8_T * const EXP8_M, real_T rtu_Trigger,
  B_Subsystem_EXP8_T *localB, P_Subsystem_EXP8_T *localP, ZCE_Subsystem_EXP8_T
  *localZCE);
extern void EXP8_MATLABFunction_Init(DW_MATLABFunction_EXP8_T *localDW);
extern void EXP8_MATLABFunction(real_T rtu_IN, B_MATLABFunction_EXP8_T *localB,
  DW_MATLABFunction_EXP8_T *localDW);
extern void EXP8_MATLABFunction_e_Init(DW_MATLABFunction_EXP8_j_T *localDW);
extern void EXP8_MATLABFunction_b(boolean_T rtu_IN, B_MATLABFunction_EXP8_a_T
  *localB, DW_MATLABFunction_EXP8_j_T *localDW);
extern void EXP8_NEGATIVEEdge_Init(B_NEGATIVEEdge_EXP8_T *localB,
  P_NEGATIVEEdge_EXP8_T *localP);
extern void EXP8_NEGATIVEEdge(real_T rtu_Enable, boolean_T rtu_IN, boolean_T
  rtu_INprevious, B_NEGATIVEEdge_EXP8_T *localB);
extern void EXP8_POSITIVEEdge_Init(B_POSITIVEEdge_EXP8_T *localB,
  P_POSITIVEEdge_EXP8_T *localP);
extern void EXP8_POSITIVEEdge(real_T rtu_Enable, boolean_T rtu_IN, boolean_T
  rtu_INprevious, B_POSITIVEEdge_EXP8_T *localB);
extern void EXP8_Deadzone(real_T rtu_u_min, real_T rtu_u, B_Deadzone_EXP8_T
  *localB);

/* private model entry point functions */
extern void EXP8_derivatives(void);

#endif                                 /* RTW_HEADER_EXP8_private_h_ */
