/*
 * EXP8.h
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

#ifndef RTW_HEADER_EXP8_h_
#define RTW_HEADER_EXP8_h_
#include <string.h>
#include <math.h>
#include <float.h>
#include <stddef.h>
#ifndef EXP8_COMMON_INCLUDES_
#define EXP8_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "zero_crossing_types.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_logging.h"
#include "nesl_rtw.h"
#include "EXP8_33b6ee44_1_gateway.h"
#include "nesl_rtw_swl.h"
#include "EXP8_33b6ee44_4_simulator.h"
#include "EXP8_33b6ee44_3_simulator.h"
#include "EXP8_33b6ee44_2_simulator.h"
#include "EXP8_33b6ee44_1_simulator.h"
#endif                                 /* EXP8_COMMON_INCLUDES_ */

#include "EXP8_types.h"

/* Shared type includes */
#include "multiword_types.h"
#include "rt_zcfcn.h"
#include "rt_nonfinite.h"
#include "rt_defines.h"
#include "rtGetInf.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetContStateDisabled
#define rtmGetContStateDisabled(rtm)   ((rtm)->contStateDisabled)
#endif

#ifndef rtmSetContStateDisabled
#define rtmSetContStateDisabled(rtm, val) ((rtm)->contStateDisabled = (val))
#endif

#ifndef rtmGetContStates
#define rtmGetContStates(rtm)          ((rtm)->contStates)
#endif

#ifndef rtmSetContStates
#define rtmSetContStates(rtm, val)     ((rtm)->contStates = (val))
#endif

#ifndef rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm) ((rtm)->CTOutputIncnstWithState)
#endif

#ifndef rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm, val) ((rtm)->CTOutputIncnstWithState = (val))
#endif

#ifndef rtmGetDerivCacheNeedsReset
#define rtmGetDerivCacheNeedsReset(rtm) ((rtm)->derivCacheNeedsReset)
#endif

#ifndef rtmSetDerivCacheNeedsReset
#define rtmSetDerivCacheNeedsReset(rtm, val) ((rtm)->derivCacheNeedsReset = (val))
#endif

#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetIntgData
#define rtmGetIntgData(rtm)            ((rtm)->intgData)
#endif

#ifndef rtmSetIntgData
#define rtmSetIntgData(rtm, val)       ((rtm)->intgData = (val))
#endif

#ifndef rtmGetOdeF
#define rtmGetOdeF(rtm)                ((rtm)->odeF)
#endif

#ifndef rtmSetOdeF
#define rtmSetOdeF(rtm, val)           ((rtm)->odeF = (val))
#endif

#ifndef rtmGetOdeY
#define rtmGetOdeY(rtm)                ((rtm)->odeY)
#endif

#ifndef rtmSetOdeY
#define rtmSetOdeY(rtm, val)           ((rtm)->odeY = (val))
#endif

#ifndef rtmGetPeriodicContStateIndices
#define rtmGetPeriodicContStateIndices(rtm) ((rtm)->periodicContStateIndices)
#endif

#ifndef rtmSetPeriodicContStateIndices
#define rtmSetPeriodicContStateIndices(rtm, val) ((rtm)->periodicContStateIndices = (val))
#endif

#ifndef rtmGetPeriodicContStateRanges
#define rtmGetPeriodicContStateRanges(rtm) ((rtm)->periodicContStateRanges)
#endif

#ifndef rtmSetPeriodicContStateRanges
#define rtmSetPeriodicContStateRanges(rtm, val) ((rtm)->periodicContStateRanges = (val))
#endif

#ifndef rtmGetRTWLogInfo
#define rtmGetRTWLogInfo(rtm)          ((rtm)->rtwLogInfo)
#endif

#ifndef rtmGetZCCacheNeedsReset
#define rtmGetZCCacheNeedsReset(rtm)   ((rtm)->zCCacheNeedsReset)
#endif

#ifndef rtmSetZCCacheNeedsReset
#define rtmSetZCCacheNeedsReset(rtm, val) ((rtm)->zCCacheNeedsReset = (val))
#endif

#ifndef rtmGetdX
#define rtmGetdX(rtm)                  ((rtm)->derivs)
#endif

#ifndef rtmSetdX
#define rtmSetdX(rtm, val)             ((rtm)->derivs = (val))
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

/* Block signals for system '<S13>/Subsystem' */
typedef struct {
  real_T Add;                          /* '<S14>/Add' */
} B_Subsystem_EXP8_T;

/* Zero-crossing (trigger) state for system '<S13>/Subsystem' */
typedef struct {
  ZCSigState Subsystem_Trig_ZCE;       /* '<S13>/Subsystem' */
} ZCE_Subsystem_EXP8_T;

/* Block signals for system '<S19>/MATLAB Function' */
typedef struct {
  real_T TRIG;                         /* '<S19>/MATLAB Function' */
} B_MATLABFunction_EXP8_T;

/* Block states (default storage) for system '<S19>/MATLAB Function' */
typedef struct {
  boolean_T trigger_state;             /* '<S19>/MATLAB Function' */
  boolean_T trigger_state_not_empty;   /* '<S19>/MATLAB Function' */
} DW_MATLABFunction_EXP8_T;

/* Block signals for system '<S18>/MATLAB Function' */
typedef struct {
  real_T TRIG;                         /* '<S18>/MATLAB Function' */
} B_MATLABFunction_EXP8_a_T;

/* Block states (default storage) for system '<S18>/MATLAB Function' */
typedef struct {
  boolean_T trigger_state;             /* '<S18>/MATLAB Function' */
  boolean_T trigger_state_not_empty;   /* '<S18>/MATLAB Function' */
} DW_MATLABFunction_EXP8_j_T;

/* Block signals for system '<S23>/NEGATIVE Edge' */
typedef struct {
  boolean_T RelationalOperator1;       /* '<S24>/Relational Operator1' */
} B_NEGATIVEEdge_EXP8_T;

/* Block signals for system '<S23>/POSITIVE Edge' */
typedef struct {
  boolean_T RelationalOperator1;       /* '<S25>/Relational Operator1' */
} B_POSITIVEEdge_EXP8_T;

/* Block signals for system '<S97>/Deadzone' */
typedef struct {
  real_T y;                            /* '<S97>/Deadzone' */
} B_Deadzone_EXP8_T;

/* Block signals (default storage) */
typedef struct {
  packet_SC_BUS P_CH_IN;               /* '<S208>/P_CH_IN' */
  real_T BASECLOCKT;                   /* '<S11>/BASE CLOCK T' */
  real_T Gain;                         /* '<S54>/Gain' */
  real_T INPUT_9_1_1[4];               /* '<S204>/INPUT_9_1_1' */
  real_T Gain1;                        /* '<S54>/Gain1' */
  real_T INPUT_10_1_1[4];              /* '<S204>/INPUT_10_1_1' */
  real_T STATE_1[93];                  /* '<S204>/STATE_1' */
  real_T OUTPUT_1_0[21];               /* '<S204>/OUTPUT_1_0' */
  real_T UnitConversion;               /* '<S96>/Unit Conversion' */
  real_T ZeroOrderHold1;               /* '<S87>/Zero-Order Hold1' */
  real_T Internal;                     /* '<S93>/Internal' */
  real_T ZeroOrderHold4;               /* '<S11>/Zero-Order Hold4' */
  real_T UnitConversion_a;             /* '<S122>/Unit Conversion' */
  real_T ZeroOrderHold1_p;             /* '<S88>/Zero-Order Hold1' */
  real_T Gain1_f;                      /* '<S88>/Gain1' */
  real_T ZeroOrderHold5;               /* '<S11>/Zero-Order Hold5' */
  real_T UnitConversion_i;             /* '<S148>/Unit Conversion' */
  real_T ZeroOrderHold1_f;             /* '<S89>/Zero-Order Hold1' */
  real_T Internal_p;                   /* '<S145>/Internal' */
  real_T ZeroOrderHold6;               /* '<S11>/Zero-Order Hold6' */
  real_T UnitConversion_p;             /* '<S174>/Unit Conversion' */
  real_T ZeroOrderHold1_n;             /* '<S90>/Zero-Order Hold1' */
  real_T Gain1_h;                      /* '<S90>/Gain1' */
  real_T ZeroOrderHold7;               /* '<S11>/Zero-Order Hold7' */
  real_T Unwrap;                       /* '<S51>/Unwrap' */
  real_T ZeroOrderHold10;              /* '<S11>/Zero-Order Hold10' */
  real_T ZeroOrderHold6_o;             /* '<S47>/Zero-Order Hold6' */
  real_T ZeroOrderHold11;              /* '<S11>/Zero-Order Hold11' */
  real_T ZeroOrderHold4_m;             /* '<S47>/Zero-Order Hold4' */
  real_T ZeroOrderHold18;              /* '<S11>/Zero-Order Hold18' */
  real_T ZeroOrderHold5_f;             /* '<S47>/Zero-Order Hold5' */
  real_T ZeroOrderHold17;              /* '<S11>/Zero-Order Hold17' */
  real_T ZeroOrderHold7_o;             /* '<S47>/Zero-Order Hold7' */
  real_T ZeroOrderHold16;              /* '<S11>/Zero-Order Hold16' */
  real_T RateTransition;               /* '<S87>/Rate Transition' */
  real_T Gain_b;                       /* '<S97>/Gain' */
  real_T Sign;                         /* '<S97>/Sign' */
  real_T RateTransition_a;             /* '<S88>/Rate Transition' */
  real_T Gain_a;                       /* '<S123>/Gain' */
  real_T Sign_a;                       /* '<S123>/Sign' */
  real_T RateTransition_p;             /* '<S89>/Rate Transition' */
  real_T Gain_c;                       /* '<S149>/Gain' */
  real_T Sign_c;                       /* '<S149>/Sign' */
  real_T RateTransition_i;             /* '<S90>/Rate Transition' */
  real_T Gain_f;                       /* '<S175>/Gain' */
  real_T Sign_ar;                      /* '<S175>/Sign' */
  real_T INPUT_1_1_1[4];               /* '<S204>/INPUT_1_1_1' */
  real_T INPUT_2_1_1[4];               /* '<S204>/INPUT_2_1_1' */
  real_T SWL_STATE_4[3];               /* '<S204>/SWL_STATE_4' */
  real_T INTERNAL_1_1_1[4];            /* '<S204>/INTERNAL_1_1_1' */
  real_T INPUT_3_1_1[4];               /* '<S204>/INPUT_3_1_1' */
  real_T INPUT_4_1_1[4];               /* '<S204>/INPUT_4_1_1' */
  real_T SWL_STATE_3[3];               /* '<S204>/SWL_STATE_3' */
  real_T INTERNAL_2_1_1[4];            /* '<S204>/INTERNAL_2_1_1' */
  real_T INPUT_5_1_1[4];               /* '<S204>/INPUT_5_1_1' */
  real_T INPUT_6_1_1[4];               /* '<S204>/INPUT_6_1_1' */
  real_T SWL_STATE_2[3];               /* '<S204>/SWL_STATE_2' */
  real_T INTERNAL_3_1_1[4];            /* '<S204>/INTERNAL_3_1_1' */
  real_T INPUT_7_1_1[4];               /* '<S204>/INPUT_7_1_1' */
  real_T INPUT_8_1_1[4];               /* '<S204>/INPUT_8_1_1' */
  real_T SWL_STATE_1[3];               /* '<S204>/SWL_STATE_1' */
  real_T INTERNAL_4_1_1[4];            /* '<S204>/INTERNAL_4_1_1' */
  real_T BernoulliBinaryGenerator;     /* '<S206>/Bernoulli Binary Generator' */
  real_T BernoulliBinaryGenerator_b;   /* '<S19>/Bernoulli Binary Generator' */
  B_MATLABFunction_EXP8_a_T sf_MATLABFunction_f;/* '<S205>/MATLAB Function' */
  B_MATLABFunction_EXP8_T sf_MATLABFunction_ap;/* '<S206>/MATLAB Function' */
  B_Subsystem_EXP8_T Subsystem_b;      /* '<S11>/Subsystem' */
  B_Deadzone_EXP8_T sf_Deadzone_m;     /* '<S175>/Deadzone' */
  B_Deadzone_EXP8_T sf_Deadzone_p;     /* '<S149>/Deadzone' */
  B_Deadzone_EXP8_T sf_Deadzone_l;     /* '<S123>/Deadzone' */
  B_Deadzone_EXP8_T sf_Deadzone;       /* '<S97>/Deadzone' */
  B_POSITIVEEdge_EXP8_T POSITIVEEdge_k;/* '<S44>/POSITIVE Edge' */
  B_NEGATIVEEdge_EXP8_T NEGATIVEEdge_dv;/* '<S44>/NEGATIVE Edge' */
  B_POSITIVEEdge_EXP8_T POSITIVEEdge_hs;/* '<S41>/POSITIVE Edge' */
  B_NEGATIVEEdge_EXP8_T NEGATIVEEdge_o5;/* '<S41>/NEGATIVE Edge' */
  B_POSITIVEEdge_EXP8_T POSITIVEEdge_d;/* '<S38>/POSITIVE Edge' */
  B_NEGATIVEEdge_EXP8_T NEGATIVEEdge_dn;/* '<S38>/NEGATIVE Edge' */
  B_POSITIVEEdge_EXP8_T POSITIVEEdge_h;/* '<S35>/POSITIVE Edge' */
  B_NEGATIVEEdge_EXP8_T NEGATIVEEdge_h;/* '<S35>/NEGATIVE Edge' */
  B_POSITIVEEdge_EXP8_T POSITIVEEdge_ou;/* '<S32>/POSITIVE Edge' */
  B_NEGATIVEEdge_EXP8_T NEGATIVEEdge_c;/* '<S32>/NEGATIVE Edge' */
  B_POSITIVEEdge_EXP8_T POSITIVEEdge_o;/* '<S29>/POSITIVE Edge' */
  B_NEGATIVEEdge_EXP8_T NEGATIVEEdge_d;/* '<S29>/NEGATIVE Edge' */
  B_POSITIVEEdge_EXP8_T POSITIVEEdge_p;/* '<S26>/POSITIVE Edge' */
  B_NEGATIVEEdge_EXP8_T NEGATIVEEdge_o;/* '<S26>/NEGATIVE Edge' */
  B_POSITIVEEdge_EXP8_T POSITIVEEdge;  /* '<S23>/POSITIVE Edge' */
  B_NEGATIVEEdge_EXP8_T NEGATIVEEdge;  /* '<S23>/NEGATIVE Edge' */
  B_MATLABFunction_EXP8_a_T sf_MATLABFunction;/* '<S18>/MATLAB Function' */
  B_MATLABFunction_EXP8_T sf_MATLABFunction_a;/* '<S19>/MATLAB Function' */
  B_Subsystem_EXP8_T Subsystem;        /* '<S13>/Subsystem' */
} B_EXP8_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T INPUT_9_1_1_Discrete;         /* '<S204>/INPUT_9_1_1' */
  real_T INPUT_9_1_1_FirstOutput;      /* '<S204>/INPUT_9_1_1' */
  real_T INPUT_10_1_1_Discrete;        /* '<S204>/INPUT_10_1_1' */
  real_T INPUT_10_1_1_FirstOutput;     /* '<S204>/INPUT_10_1_1' */
  real_T UD_DSTATE;                    /* '<S112>/UD' */
  real_T Internal_DSTATE;              /* '<S93>/Internal' */
  real_T UD_DSTATE_o;                  /* '<S138>/UD' */
  real_T Internal_DSTATE_d;            /* '<S119>/Internal' */
  real_T UD_DSTATE_e;                  /* '<S164>/UD' */
  real_T Internal_DSTATE_o;            /* '<S145>/Internal' */
  real_T UD_DSTATE_b;                  /* '<S190>/UD' */
  real_T Internal_DSTATE_h;            /* '<S171>/Internal' */
  real_T UD_DSTATE_a;                  /* '<S116>/UD' */
  real_T DiscreteTimeIntegrator1_DSTATE;/* '<S94>/Discrete-Time Integrator1' */
  real_T UD_DSTATE_bz;                 /* '<S142>/UD' */
  real_T DiscreteTimeIntegrator1_DSTAT_a;/* '<S120>/Discrete-Time Integrator1' */
  real_T UD_DSTATE_o3;                 /* '<S168>/UD' */
  real_T DiscreteTimeIntegrator1_DSTAT_j;/* '<S146>/Discrete-Time Integrator1' */
  real_T UD_DSTATE_l;                  /* '<S194>/UD' */
  real_T DiscreteTimeIntegrator1_DSTA_jd;/* '<S172>/Discrete-Time Integrator1' */
  real_T INPUT_1_1_1_Discrete[2];      /* '<S204>/INPUT_1_1_1' */
  real_T INPUT_2_1_1_Discrete[2];      /* '<S204>/INPUT_2_1_1' */
  real_T SWL_STATE_4_Discrete[19];     /* '<S204>/SWL_STATE_4' */
  real_T SWL_STATE_4_FirstOutput;      /* '<S204>/SWL_STATE_4' */
  real_T INTERNAL_1_1_1_Discrete[2];   /* '<S204>/INTERNAL_1_1_1' */
  real_T INPUT_3_1_1_Discrete[2];      /* '<S204>/INPUT_3_1_1' */
  real_T INPUT_4_1_1_Discrete[2];      /* '<S204>/INPUT_4_1_1' */
  real_T SWL_STATE_3_Discrete[19];     /* '<S204>/SWL_STATE_3' */
  real_T SWL_STATE_3_FirstOutput;      /* '<S204>/SWL_STATE_3' */
  real_T INTERNAL_2_1_1_Discrete[2];   /* '<S204>/INTERNAL_2_1_1' */
  real_T INPUT_5_1_1_Discrete[2];      /* '<S204>/INPUT_5_1_1' */
  real_T INPUT_6_1_1_Discrete[2];      /* '<S204>/INPUT_6_1_1' */
  real_T SWL_STATE_2_Discrete[19];     /* '<S204>/SWL_STATE_2' */
  real_T SWL_STATE_2_FirstOutput;      /* '<S204>/SWL_STATE_2' */
  real_T INTERNAL_3_1_1_Discrete[2];   /* '<S204>/INTERNAL_3_1_1' */
  real_T INPUT_7_1_1_Discrete[2];      /* '<S204>/INPUT_7_1_1' */
  real_T INPUT_8_1_1_Discrete[2];      /* '<S204>/INPUT_8_1_1' */
  real_T SWL_STATE_1_Discrete[19];     /* '<S204>/SWL_STATE_1' */
  real_T SWL_STATE_1_FirstOutput;      /* '<S204>/SWL_STATE_1' */
  real_T INTERNAL_4_1_1_Discrete[2];   /* '<S204>/INTERNAL_4_1_1' */
  real_T STATE_1_Discrete;             /* '<S204>/STATE_1' */
  real_T OUTPUT_1_0_Discrete;          /* '<S204>/OUTPUT_1_0' */
  real_T Unwrap_Prev;                  /* '<S51>/Unwrap' */
  real_T Unwrap_Cumsum;                /* '<S51>/Unwrap' */
  real_T RateTransition_Buffer0;       /* '<S87>/Rate Transition' */
  real_T RateTransition_Buffer0_i;     /* '<S88>/Rate Transition' */
  real_T RateTransition_Buffer0_d;     /* '<S89>/Rate Transition' */
  real_T RateTransition_Buffer0_dj;    /* '<S90>/Rate Transition' */
  real_T SWL_STATE_4_Inputs[2];        /* '<S204>/SWL_STATE_4' */
  real_T SWL_STATE_3_Inputs[2];        /* '<S204>/SWL_STATE_3' */
  real_T SWL_STATE_2_Inputs[2];        /* '<S204>/SWL_STATE_2' */
  real_T SWL_STATE_1_Inputs[2];        /* '<S204>/SWL_STATE_1' */
  real_T prev_id;                      /* '<S15>/MATLAB Function' */
  void* STATE_1_Simulator;             /* '<S204>/STATE_1' */
  void* STATE_1_SimData;               /* '<S204>/STATE_1' */
  void* STATE_1_DiagMgr;               /* '<S204>/STATE_1' */
  void* STATE_1_ZcLogger;              /* '<S204>/STATE_1' */
  void* STATE_1_TsIndex;               /* '<S204>/STATE_1' */
  void* OUTPUT_1_0_Simulator;          /* '<S204>/OUTPUT_1_0' */
  void* OUTPUT_1_0_SimData;            /* '<S204>/OUTPUT_1_0' */
  void* OUTPUT_1_0_DiagMgr;            /* '<S204>/OUTPUT_1_0' */
  void* OUTPUT_1_0_ZcLogger;           /* '<S204>/OUTPUT_1_0' */
  void* OUTPUT_1_0_TsIndex;            /* '<S204>/OUTPUT_1_0' */
  void* SWL_STATE_4_DiagMgr;           /* '<S204>/SWL_STATE_4' */
  void* SWL_STATE_4_DiagTree;          /* '<S204>/SWL_STATE_4' */
  void* SWL_STATE_4_SimulatorPtr;      /* '<S204>/SWL_STATE_4' */
  void* SWL_STATE_4_StateDirPtr;       /* '<S204>/SWL_STATE_4' */
  void* SWL_STATE_3_DiagMgr;           /* '<S204>/SWL_STATE_3' */
  void* SWL_STATE_3_DiagTree;          /* '<S204>/SWL_STATE_3' */
  void* SWL_STATE_3_SimulatorPtr;      /* '<S204>/SWL_STATE_3' */
  void* SWL_STATE_3_StateDirPtr;       /* '<S204>/SWL_STATE_3' */
  void* SWL_STATE_2_DiagMgr;           /* '<S204>/SWL_STATE_2' */
  void* SWL_STATE_2_DiagTree;          /* '<S204>/SWL_STATE_2' */
  void* SWL_STATE_2_SimulatorPtr;      /* '<S204>/SWL_STATE_2' */
  void* SWL_STATE_2_StateDirPtr;       /* '<S204>/SWL_STATE_2' */
  void* SWL_STATE_1_DiagMgr;           /* '<S204>/SWL_STATE_1' */
  void* SWL_STATE_1_DiagTree;          /* '<S204>/SWL_STATE_1' */
  void* SWL_STATE_1_SimulatorPtr;      /* '<S204>/SWL_STATE_1' */
  void* SWL_STATE_1_StateDirPtr;       /* '<S204>/SWL_STATE_1' */
  void* SINK_1_RtwLogger;              /* '<S204>/SINK_1' */
  void* SINK_1_RtwLogBuffer;           /* '<S204>/SINK_1' */
  void* SINK_1_RtwLogFcnManager;       /* '<S204>/SINK_1' */
  int32_T clockTickCounter;            /* '<S11>/BASE CLOCK T' */
  uint32_T method;                     /* '<S206>/Bernoulli Binary Generator' */
  uint32_T state[625];                 /* '<S206>/Bernoulli Binary Generator' */
  uint32_T state_l[2];                 /* '<S206>/Bernoulli Binary Generator' */
  uint32_T state_j;                    /* '<S206>/Bernoulli Binary Generator' */
  uint32_T method_o;                   /* '<S206>/Bernoulli Binary Generator' */
  uint32_T state_b[2];                 /* '<S206>/Bernoulli Binary Generator' */
  uint32_T seed;                       /* '<S206>/Bernoulli Binary Generator' */
  uint32_T method_f;                   /* '<S19>/Bernoulli Binary Generator' */
  uint32_T state_bh[625];              /* '<S19>/Bernoulli Binary Generator' */
  uint32_T state_c[2];                 /* '<S19>/Bernoulli Binary Generator' */
  uint32_T state_m;                    /* '<S19>/Bernoulli Binary Generator' */
  uint32_T method_i;                   /* '<S19>/Bernoulli Binary Generator' */
  uint32_T state_n[2];                 /* '<S19>/Bernoulli Binary Generator' */
  uint32_T seed_l;                     /* '<S19>/Bernoulli Binary Generator' */
  comm_internal_BernoulliBinary_T obj; /* '<S206>/Bernoulli Binary Generator' */
  comm_internal_BernoulliBinary_T obj_e;/* '<S19>/Bernoulli Binary Generator' */
  int_T STATE_1_Modes;                 /* '<S204>/STATE_1' */
  int_T OUTPUT_1_0_Modes;              /* '<S204>/OUTPUT_1_0' */
  boolean_T UnitDelay_DSTATE;          /* '<S38>/Unit Delay' */
  boolean_T UnitDelay_DSTATE_a;        /* '<S41>/Unit Delay' */
  boolean_T UnitDelay_DSTATE_h;        /* '<S44>/Unit Delay' */
  boolean_T UnitDelay_DSTATE_i;        /* '<S35>/Unit Delay' */
  boolean_T UnitDelay_DSTATE_o;        /* '<S26>/Unit Delay' */
  boolean_T UnitDelay_DSTATE_p;        /* '<S29>/Unit Delay' */
  boolean_T UnitDelay_DSTATE_c;        /* '<S32>/Unit Delay' */
  boolean_T UnitDelay_DSTATE_d;        /* '<S23>/Unit Delay' */
  int8_T If_ActiveSubsystem;           /* '<S80>/If' */
  boolean_T STATE_1_FirstOutput;       /* '<S204>/STATE_1' */
  boolean_T OUTPUT_1_0_FirstOutput;    /* '<S204>/OUTPUT_1_0' */
  boolean_T Unwrap_FirstStep;          /* '<S51>/Unwrap' */
  boolean_T objisempty;                /* '<S206>/Bernoulli Binary Generator' */
  boolean_T method_not_empty;          /* '<S206>/Bernoulli Binary Generator' */
  boolean_T state_not_empty;           /* '<S206>/Bernoulli Binary Generator' */
  boolean_T state_not_empty_m;         /* '<S206>/Bernoulli Binary Generator' */
  boolean_T state_not_empty_m2;        /* '<S206>/Bernoulli Binary Generator' */
  boolean_T method_not_empty_d;        /* '<S206>/Bernoulli Binary Generator' */
  boolean_T state_not_empty_a;         /* '<S206>/Bernoulli Binary Generator' */
  boolean_T seed_not_empty;            /* '<S206>/Bernoulli Binary Generator' */
  boolean_T objisempty_h;              /* '<S19>/Bernoulli Binary Generator' */
  boolean_T method_not_empty_e;        /* '<S19>/Bernoulli Binary Generator' */
  boolean_T state_not_empty_e;         /* '<S19>/Bernoulli Binary Generator' */
  boolean_T state_not_empty_d;         /* '<S19>/Bernoulli Binary Generator' */
  boolean_T state_not_empty_n;         /* '<S19>/Bernoulli Binary Generator' */
  boolean_T method_not_empty_a;        /* '<S19>/Bernoulli Binary Generator' */
  boolean_T state_not_empty_p;         /* '<S19>/Bernoulli Binary Generator' */
  boolean_T seed_not_empty_d;          /* '<S19>/Bernoulli Binary Generator' */
  DW_MATLABFunction_EXP8_j_T sf_MATLABFunction_f;/* '<S205>/MATLAB Function' */
  DW_MATLABFunction_EXP8_T sf_MATLABFunction_ap;/* '<S206>/MATLAB Function' */
  DW_MATLABFunction_EXP8_j_T sf_MATLABFunction;/* '<S18>/MATLAB Function' */
  DW_MATLABFunction_EXP8_T sf_MATLABFunction_a;/* '<S19>/MATLAB Function' */
} DW_EXP8_T;

/* Continuous states (default storage) */
typedef struct {
  real_T EXP8PLANTANexusTrajectory_Plot_[2];/* '<S204>/INPUT_9_1_1' */
  real_T EXP8PLANTANexusTrajectory_Plo_j[2];/* '<S204>/INPUT_10_1_1' */
  real_T EXP8PLANTANexusx6_DOF_JointPxp[93];/* '<S204>/STATE_1' */
} X_EXP8_T;

/* State derivatives (default storage) */
typedef struct {
  real_T EXP8PLANTANexusTrajectory_Plot_[2];/* '<S204>/INPUT_9_1_1' */
  real_T EXP8PLANTANexusTrajectory_Plo_j[2];/* '<S204>/INPUT_10_1_1' */
  real_T EXP8PLANTANexusx6_DOF_JointPxp[93];/* '<S204>/STATE_1' */
} XDot_EXP8_T;

/* State disabled  */
typedef struct {
  boolean_T EXP8PLANTANexusTrajectory_Plot_[2];/* '<S204>/INPUT_9_1_1' */
  boolean_T EXP8PLANTANexusTrajectory_Plo_j[2];/* '<S204>/INPUT_10_1_1' */
  boolean_T EXP8PLANTANexusx6_DOF_JointPxp[93];/* '<S204>/STATE_1' */
} XDis_EXP8_T;

/* Zero-crossing (trigger) state */
typedef struct {
  ZCSigState TriggeredSubsystem_Trig_ZCE;/* '<S205>/Triggered Subsystem' */
  ZCSigState DropChannel_Trig_ZCE;     /* '<S205>/Drop Channel' */
  ZCE_Subsystem_EXP8_T Subsystem_b;    /* '<S11>/Subsystem' */
  ZCSigState TriggeredSubsystem_Trig_ZCE_j;/* '<S18>/Triggered Subsystem' */
  ZCSigState DropChannel_Trig_ZCE_b;   /* '<S18>/Drop Channel' */
  ZCSigState TriggeredSubsystem_Trig_ZCE_e;/* '<S13>/Triggered Subsystem' */
  ZCE_Subsystem_EXP8_T Subsystem;      /* '<S13>/Subsystem' */
} PrevZCX_EXP8_T;

#ifndef ODE3_INTG
#define ODE3_INTG

/* ODE3 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[3];                        /* derivatives */
} ODE3_IntgData;

#endif

/* Parameters for system: '<S13>/Subsystem' */
struct P_Subsystem_EXP8_T_ {
  real_T id_Y0;                        /* Computed Parameter: id_Y0
                                        * Referenced by: '<S14>/id'
                                        */
  real_T Constant_Value;               /* Expression: 1
                                        * Referenced by: '<S14>/Constant'
                                        */
  real_T Memory_InitialCondition;      /* Expression: 0
                                        * Referenced by: '<S14>/Memory'
                                        */
};

/* Parameters for system: '<S23>/NEGATIVE Edge' */
struct P_NEGATIVEEdge_EXP8_T_ {
  boolean_T OUT_Y0;                    /* Computed Parameter: OUT_Y0
                                        * Referenced by: '<S24>/OUT'
                                        */
};

/* Parameters for system: '<S23>/POSITIVE Edge' */
struct P_POSITIVEEdge_EXP8_T_ {
  boolean_T OUT_Y0;                    /* Computed Parameter: OUT_Y0
                                        * Referenced by: '<S25>/OUT'
                                        */
};

/* Parameters (default storage) */
struct P_EXP8_T_ {
  real_T DC_Motor_D;                   /* Variable: DC_Motor_D
                                        * Referenced by:
                                        *   '<S94>/Gain3'
                                        *   '<S120>/Gain3'
                                        *   '<S146>/Gain3'
                                        *   '<S172>/Gain3'
                                        */
  real_T DC_Motor_I;                   /* Variable: DC_Motor_I
                                        * Referenced by:
                                        *   '<S94>/Gain2'
                                        *   '<S120>/Gain2'
                                        *   '<S146>/Gain2'
                                        *   '<S172>/Gain2'
                                        */
  real_T DC_Motor_P;                   /* Variable: DC_Motor_P
                                        * Referenced by:
                                        *   '<S94>/Gain1'
                                        *   '<S120>/Gain1'
                                        *   '<S146>/Gain1'
                                        *   '<S172>/Gain1'
                                        */
  real_T DRV_Deadzone_U;               /* Variable: DRV_Deadzone_U
                                        * Referenced by:
                                        *   '<S97>/Constant'
                                        *   '<S123>/Constant'
                                        *   '<S149>/Constant'
                                        *   '<S175>/Constant'
                                        */
  real_T MOTOR_Period_T;               /* Variable: MOTOR_Period_T
                                        * Referenced by:
                                        *   '<S92>/Gain2'
                                        *   '<S118>/Gain2'
                                        *   '<S144>/Gain2'
                                        *   '<S170>/Gain2'
                                        */
  real_T NMA;                          /* Variable: NMA
                                        * Referenced by: '<S15>/Gain'
                                        */
  real_T Encoder_CPR;                  /* Mask Parameter: Encoder_CPR
                                        * Referenced by:
                                        *   '<S92>/Gain'
                                        *   '<S92>/Gain1'
                                        */
  real_T Encoder_CPR_b;                /* Mask Parameter: Encoder_CPR_b
                                        * Referenced by:
                                        *   '<S118>/Gain'
                                        *   '<S118>/Gain1'
                                        */
  real_T Encoder_CPR_m;                /* Mask Parameter: Encoder_CPR_m
                                        * Referenced by:
                                        *   '<S144>/Gain'
                                        *   '<S144>/Gain1'
                                        */
  real_T Encoder_CPR_f;                /* Mask Parameter: Encoder_CPR_f
                                        * Referenced by:
                                        *   '<S170>/Gain'
                                        *   '<S170>/Gain1'
                                        */
  real_T Difference_ICPrevInput;       /* Mask Parameter: Difference_ICPrevInput
                                        * Referenced by: '<S112>/UD'
                                        */
  real_T Difference_ICPrevInput_n;   /* Mask Parameter: Difference_ICPrevInput_n
                                      * Referenced by: '<S138>/UD'
                                      */
  real_T Difference_ICPrevInput_g;   /* Mask Parameter: Difference_ICPrevInput_g
                                      * Referenced by: '<S164>/UD'
                                      */
  real_T Difference_ICPrevInput_j;   /* Mask Parameter: Difference_ICPrevInput_j
                                      * Referenced by: '<S190>/UD'
                                      */
  real_T DiscreteDerivative_ICPrevScaled;
                              /* Mask Parameter: DiscreteDerivative_ICPrevScaled
                               * Referenced by: '<S116>/UD'
                               */
  real_T DiscreteDerivative_ICPrevScal_i;
                              /* Mask Parameter: DiscreteDerivative_ICPrevScal_i
                               * Referenced by: '<S142>/UD'
                               */
  real_T DiscreteDerivative_ICPrevScal_f;
                              /* Mask Parameter: DiscreteDerivative_ICPrevScal_f
                               * Referenced by: '<S168>/UD'
                               */
  real_T DiscreteDerivative_ICPrevScal_e;
                              /* Mask Parameter: DiscreteDerivative_ICPrevScal_e
                               * Referenced by: '<S194>/UD'
                               */
  real_T EdgeDetector6_model;          /* Mask Parameter: EdgeDetector6_model
                                        * Referenced by: '<S38>/Constant1'
                                        */
  real_T EdgeDetector7_model;          /* Mask Parameter: EdgeDetector7_model
                                        * Referenced by: '<S41>/Constant1'
                                        */
  real_T EdgeDetector8_model;          /* Mask Parameter: EdgeDetector8_model
                                        * Referenced by: '<S44>/Constant1'
                                        */
  real_T EdgeDetector5_model;          /* Mask Parameter: EdgeDetector5_model
                                        * Referenced by: '<S35>/Constant1'
                                        */
  real_T EdgeDetector2_model;          /* Mask Parameter: EdgeDetector2_model
                                        * Referenced by: '<S26>/Constant1'
                                        */
  real_T EdgeDetector3_model;          /* Mask Parameter: EdgeDetector3_model
                                        * Referenced by: '<S29>/Constant1'
                                        */
  real_T EdgeDetector4_model;          /* Mask Parameter: EdgeDetector4_model
                                        * Referenced by: '<S32>/Constant1'
                                        */
  real_T EdgeDetector1_model;          /* Mask Parameter: EdgeDetector1_model
                                        * Referenced by: '<S23>/Constant1'
                                        */
  boolean_T EdgeDetector6_ic;          /* Mask Parameter: EdgeDetector6_ic
                                        * Referenced by: '<S38>/Unit Delay'
                                        */
  boolean_T EdgeDetector7_ic;          /* Mask Parameter: EdgeDetector7_ic
                                        * Referenced by: '<S41>/Unit Delay'
                                        */
  boolean_T EdgeDetector8_ic;          /* Mask Parameter: EdgeDetector8_ic
                                        * Referenced by: '<S44>/Unit Delay'
                                        */
  boolean_T EdgeDetector5_ic;          /* Mask Parameter: EdgeDetector5_ic
                                        * Referenced by: '<S35>/Unit Delay'
                                        */
  boolean_T EdgeDetector2_ic;          /* Mask Parameter: EdgeDetector2_ic
                                        * Referenced by: '<S26>/Unit Delay'
                                        */
  boolean_T EdgeDetector3_ic;          /* Mask Parameter: EdgeDetector3_ic
                                        * Referenced by: '<S29>/Unit Delay'
                                        */
  boolean_T EdgeDetector4_ic;          /* Mask Parameter: EdgeDetector4_ic
                                        * Referenced by: '<S32>/Unit Delay'
                                        */
  boolean_T EdgeDetector1_ic;          /* Mask Parameter: EdgeDetector1_ic
                                        * Referenced by: '<S23>/Unit Delay'
                                        */
  packet_CA_BUS P_CH_OUT_Y0;           /* Computed Parameter: P_CH_OUT_Y0
                                        * Referenced by: '<S21>/P_CH_OUT'
                                        */
  packet_SC_BUS P_CH_OUT_Y0_f;         /* Computed Parameter: P_CH_OUT_Y0_f
                                        * Referenced by: '<S208>/P_CH_OUT'
                                        */
  real_T Pk_InitialCondition[500];     /* Expression: zeros(Nx, Nx, NMA*hA)
                                        * Referenced by: '<S15>/Pk'
                                        */
  real_T DROP_Y0;                      /* Computed Parameter: DROP_Y0
                                        * Referenced by: '<S19>/DROP'
                                        */
  real_T EV_DROP_Y0;                   /* Computed Parameter: EV_DROP_Y0
                                        * Referenced by: '<S19>/EV_DROP'
                                        */
  real_T posedge_Value[2];             /* Expression: [1 0]
                                        * Referenced by: '<S23>/pos. edge'
                                        */
  real_T negedge_Value[2];             /* Expression: [0 1]
                                        * Referenced by: '<S23>/neg. edge'
                                        */
  real_T eitheredge_Value[2];          /* Expression: [1 1]
                                        * Referenced by: '<S23>/either edge'
                                        */
  real_T posedge_Value_b[2];           /* Expression: [1 0]
                                        * Referenced by: '<S26>/pos. edge'
                                        */
  real_T negedge_Value_m[2];           /* Expression: [0 1]
                                        * Referenced by: '<S26>/neg. edge'
                                        */
  real_T eitheredge_Value_o[2];        /* Expression: [1 1]
                                        * Referenced by: '<S26>/either edge'
                                        */
  real_T posedge_Value_a[2];           /* Expression: [1 0]
                                        * Referenced by: '<S29>/pos. edge'
                                        */
  real_T negedge_Value_d[2];           /* Expression: [0 1]
                                        * Referenced by: '<S29>/neg. edge'
                                        */
  real_T eitheredge_Value_j[2];        /* Expression: [1 1]
                                        * Referenced by: '<S29>/either edge'
                                        */
  real_T posedge_Value_bw[2];          /* Expression: [1 0]
                                        * Referenced by: '<S32>/pos. edge'
                                        */
  real_T negedge_Value_i[2];           /* Expression: [0 1]
                                        * Referenced by: '<S32>/neg. edge'
                                        */
  real_T eitheredge_Value_h[2];        /* Expression: [1 1]
                                        * Referenced by: '<S32>/either edge'
                                        */
  real_T posedge_Value_g[2];           /* Expression: [1 0]
                                        * Referenced by: '<S35>/pos. edge'
                                        */
  real_T negedge_Value_i5[2];          /* Expression: [0 1]
                                        * Referenced by: '<S35>/neg. edge'
                                        */
  real_T eitheredge_Value_a[2];        /* Expression: [1 1]
                                        * Referenced by: '<S35>/either edge'
                                        */
  real_T posedge_Value_c[2];           /* Expression: [1 0]
                                        * Referenced by: '<S38>/pos. edge'
                                        */
  real_T negedge_Value_dj[2];          /* Expression: [0 1]
                                        * Referenced by: '<S38>/neg. edge'
                                        */
  real_T eitheredge_Value_b[2];        /* Expression: [1 1]
                                        * Referenced by: '<S38>/either edge'
                                        */
  real_T posedge_Value_j[2];           /* Expression: [1 0]
                                        * Referenced by: '<S41>/pos. edge'
                                        */
  real_T negedge_Value_o[2];           /* Expression: [0 1]
                                        * Referenced by: '<S41>/neg. edge'
                                        */
  real_T eitheredge_Value_l[2];        /* Expression: [1 1]
                                        * Referenced by: '<S41>/either edge'
                                        */
  real_T posedge_Value_l[2];           /* Expression: [1 0]
                                        * Referenced by: '<S44>/pos. edge'
                                        */
  real_T negedge_Value_ox[2];          /* Expression: [0 1]
                                        * Referenced by: '<S44>/neg. edge'
                                        */
  real_T eitheredge_Value_hy[2];       /* Expression: [1 1]
                                        * Referenced by: '<S44>/either edge'
                                        */
  real_T Constant_Value;               /* Expression: 1
                                        * Referenced by: '<S81>/Constant'
                                        */
  real_T Constant_Value_i;             /* Expression: 1
                                        * Referenced by: '<S82>/Constant'
                                        */
  real_T DROP_Y0_h;                    /* Computed Parameter: DROP_Y0_h
                                        * Referenced by: '<S206>/DROP'
                                        */
  real_T EV_DROP_Y0_k;                 /* Computed Parameter: EV_DROP_Y0_k
                                        * Referenced by: '<S206>/EV_DROP'
                                        */
  real_T BASECLOCKT_Amp;               /* Expression: 1
                                        * Referenced by: '<S11>/BASE CLOCK T'
                                        */
  real_T BASECLOCKT_Period;            /* Expression: 2
                                        * Referenced by: '<S11>/BASE CLOCK T'
                                        */
  real_T BASECLOCKT_Duty;              /* Expression: 1
                                        * Referenced by: '<S11>/BASE CLOCK T'
                                        */
  real_T BASECLOCKT_PhaseDelay;        /* Expression: 0
                                        * Referenced by: '<S11>/BASE CLOCK T'
                                        */
  real_T Gain_Gain;                    /* Expression: -1
                                        * Referenced by: '<S54>/Gain'
                                        */
  real_T Gain1_Gain;                   /* Expression: -1
                                        * Referenced by: '<S54>/Gain1'
                                        */
  real_T GAIN_Gain;               /* Expression: pm_unit('rad', 'deg', 'linear')
                                   * Referenced by: '<S108>/GAIN'
                                   */
  real_T Internal_A;                   /* Computed Parameter: Internal_A
                                        * Referenced by: '<S93>/Internal'
                                        */
  real_T Internal_B;                   /* Computed Parameter: Internal_B
                                        * Referenced by: '<S93>/Internal'
                                        */
  real_T Internal_C;                   /* Computed Parameter: Internal_C
                                        * Referenced by: '<S93>/Internal'
                                        */
  real_T Internal_D;                   /* Computed Parameter: Internal_D
                                        * Referenced by: '<S93>/Internal'
                                        */
  real_T Internal_InitialCondition;    /* Expression: 0
                                        * Referenced by: '<S93>/Internal'
                                        */
  real_T GAIN_Gain_k;             /* Expression: pm_unit('rad', 'deg', 'linear')
                                   * Referenced by: '<S134>/GAIN'
                                   */
  real_T Internal_A_e;                 /* Computed Parameter: Internal_A_e
                                        * Referenced by: '<S119>/Internal'
                                        */
  real_T Internal_B_i;                 /* Computed Parameter: Internal_B_i
                                        * Referenced by: '<S119>/Internal'
                                        */
  real_T Internal_C_o;                 /* Computed Parameter: Internal_C_o
                                        * Referenced by: '<S119>/Internal'
                                        */
  real_T Internal_D_m;                 /* Computed Parameter: Internal_D_m
                                        * Referenced by: '<S119>/Internal'
                                        */
  real_T Internal_InitialCondition_d;  /* Expression: 0
                                        * Referenced by: '<S119>/Internal'
                                        */
  real_T Gain1_Gain_j;                 /* Expression: -1
                                        * Referenced by: '<S88>/Gain1'
                                        */
  real_T GAIN_Gain_f;             /* Expression: pm_unit('rad', 'deg', 'linear')
                                   * Referenced by: '<S160>/GAIN'
                                   */
  real_T Internal_A_d;                 /* Computed Parameter: Internal_A_d
                                        * Referenced by: '<S145>/Internal'
                                        */
  real_T Internal_B_j;                 /* Computed Parameter: Internal_B_j
                                        * Referenced by: '<S145>/Internal'
                                        */
  real_T Internal_C_d;                 /* Computed Parameter: Internal_C_d
                                        * Referenced by: '<S145>/Internal'
                                        */
  real_T Internal_D_a;                 /* Computed Parameter: Internal_D_a
                                        * Referenced by: '<S145>/Internal'
                                        */
  real_T Internal_InitialCondition_h;  /* Expression: 0
                                        * Referenced by: '<S145>/Internal'
                                        */
  real_T GAIN_Gain_m;             /* Expression: pm_unit('rad', 'deg', 'linear')
                                   * Referenced by: '<S186>/GAIN'
                                   */
  real_T Internal_A_p;                 /* Computed Parameter: Internal_A_p
                                        * Referenced by: '<S171>/Internal'
                                        */
  real_T Internal_B_d;                 /* Computed Parameter: Internal_B_d
                                        * Referenced by: '<S171>/Internal'
                                        */
  real_T Internal_C_og;                /* Computed Parameter: Internal_C_og
                                        * Referenced by: '<S171>/Internal'
                                        */
  real_T Internal_D_i;                 /* Computed Parameter: Internal_D_i
                                        * Referenced by: '<S171>/Internal'
                                        */
  real_T Internal_InitialCondition_k;  /* Expression: 0
                                        * Referenced by: '<S171>/Internal'
                                        */
  real_T Gain1_Gain_g;                 /* Expression: -1
                                        * Referenced by: '<S90>/Gain1'
                                        */
  real_T RateTransition_InitialCondition;/* Expression: 0
                                          * Referenced by: '<S87>/Rate Transition'
                                          */
  real_T Saturation_UpperSat;          /* Expression: 4096
                                        * Referenced by: '<S97>/Saturation'
                                        */
  real_T Saturation_LowerSat;          /* Expression: -4096
                                        * Referenced by: '<S97>/Saturation'
                                        */
  real_T Gain_Gain_i;                  /* Expression: 1/2^12
                                        * Referenced by: '<S97>/Gain'
                                        */
  real_T Gain1_Gain_e;                 /* Expression: -1
                                        * Referenced by: '<S97>/Gain1'
                                        */
  real_T TSamp_WtEt;                   /* Computed Parameter: TSamp_WtEt
                                        * Referenced by: '<S116>/TSamp'
                                        */
  real_T DiscreteTimeIntegrator1_gainval;
                          /* Computed Parameter: DiscreteTimeIntegrator1_gainval
                           * Referenced by: '<S94>/Discrete-Time Integrator1'
                           */
  real_T DiscreteTimeIntegrator1_IC;   /* Expression: 0
                                        * Referenced by: '<S94>/Discrete-Time Integrator1'
                                        */
  real_T Gain_Gain_p;                  /* Expression: 4096/12
                                        * Referenced by: '<S94>/Gain'
                                        */
  real_T RateTransition_InitialConditi_n;/* Expression: 0
                                          * Referenced by: '<S88>/Rate Transition'
                                          */
  real_T Saturation_UpperSat_e;        /* Expression: 4096
                                        * Referenced by: '<S123>/Saturation'
                                        */
  real_T Saturation_LowerSat_g;        /* Expression: -4096
                                        * Referenced by: '<S123>/Saturation'
                                        */
  real_T Gain_Gain_pr;                 /* Expression: 1/2^12
                                        * Referenced by: '<S123>/Gain'
                                        */
  real_T Gain1_Gain_n;                 /* Expression: -1
                                        * Referenced by: '<S123>/Gain1'
                                        */
  real_T Gain2_Gain;                   /* Expression: -1
                                        * Referenced by: '<S88>/Gain2'
                                        */
  real_T TSamp_WtEt_a;                 /* Computed Parameter: TSamp_WtEt_a
                                        * Referenced by: '<S142>/TSamp'
                                        */
  real_T DiscreteTimeIntegrator1_gainv_g;
                          /* Computed Parameter: DiscreteTimeIntegrator1_gainv_g
                           * Referenced by: '<S120>/Discrete-Time Integrator1'
                           */
  real_T DiscreteTimeIntegrator1_IC_m; /* Expression: 0
                                        * Referenced by: '<S120>/Discrete-Time Integrator1'
                                        */
  real_T Gain_Gain_e;                  /* Expression: 4096/12
                                        * Referenced by: '<S120>/Gain'
                                        */
  real_T RateTransition_InitialConditi_l;/* Expression: 0
                                          * Referenced by: '<S89>/Rate Transition'
                                          */
  real_T Saturation_UpperSat_g;        /* Expression: 4096
                                        * Referenced by: '<S149>/Saturation'
                                        */
  real_T Saturation_LowerSat_c;        /* Expression: -4096
                                        * Referenced by: '<S149>/Saturation'
                                        */
  real_T Gain_Gain_a;                  /* Expression: 1/2^12
                                        * Referenced by: '<S149>/Gain'
                                        */
  real_T Gain1_Gain_h;                 /* Expression: -1
                                        * Referenced by: '<S149>/Gain1'
                                        */
  real_T TSamp_WtEt_c;                 /* Computed Parameter: TSamp_WtEt_c
                                        * Referenced by: '<S168>/TSamp'
                                        */
  real_T DiscreteTimeIntegrator1_gainv_h;
                          /* Computed Parameter: DiscreteTimeIntegrator1_gainv_h
                           * Referenced by: '<S146>/Discrete-Time Integrator1'
                           */
  real_T DiscreteTimeIntegrator1_IC_l; /* Expression: 0
                                        * Referenced by: '<S146>/Discrete-Time Integrator1'
                                        */
  real_T Gain_Gain_k;                  /* Expression: 4096/12
                                        * Referenced by: '<S146>/Gain'
                                        */
  real_T RateTransition_InitialConditi_f;/* Expression: 0
                                          * Referenced by: '<S90>/Rate Transition'
                                          */
  real_T Saturation_UpperSat_eo;       /* Expression: 4096
                                        * Referenced by: '<S175>/Saturation'
                                        */
  real_T Saturation_LowerSat_h;        /* Expression: -4096
                                        * Referenced by: '<S175>/Saturation'
                                        */
  real_T Gain_Gain_pb;                 /* Expression: 1/2^12
                                        * Referenced by: '<S175>/Gain'
                                        */
  real_T Gain1_Gain_p;                 /* Expression: -1
                                        * Referenced by: '<S175>/Gain1'
                                        */
  real_T Gain2_Gain_g;                 /* Expression: -1
                                        * Referenced by: '<S90>/Gain2'
                                        */
  real_T TSamp_WtEt_l;                 /* Computed Parameter: TSamp_WtEt_l
                                        * Referenced by: '<S194>/TSamp'
                                        */
  real_T DiscreteTimeIntegrator1_gain_hu;
                          /* Computed Parameter: DiscreteTimeIntegrator1_gain_hu
                           * Referenced by: '<S172>/Discrete-Time Integrator1'
                           */
  real_T DiscreteTimeIntegrator1_IC_f; /* Expression: 0
                                        * Referenced by: '<S172>/Discrete-Time Integrator1'
                                        */
  real_T Gain_Gain_ap;                 /* Expression: 4096/12
                                        * Referenced by: '<S172>/Gain'
                                        */
  P_Subsystem_EXP8_T Subsystem_b;      /* '<S11>/Subsystem' */
  P_POSITIVEEdge_EXP8_T POSITIVEEdge_k;/* '<S44>/POSITIVE Edge' */
  P_NEGATIVEEdge_EXP8_T NEGATIVEEdge_dv;/* '<S44>/NEGATIVE Edge' */
  P_POSITIVEEdge_EXP8_T POSITIVEEdge_hs;/* '<S41>/POSITIVE Edge' */
  P_NEGATIVEEdge_EXP8_T NEGATIVEEdge_o5;/* '<S41>/NEGATIVE Edge' */
  P_POSITIVEEdge_EXP8_T POSITIVEEdge_d;/* '<S38>/POSITIVE Edge' */
  P_NEGATIVEEdge_EXP8_T NEGATIVEEdge_dn;/* '<S38>/NEGATIVE Edge' */
  P_POSITIVEEdge_EXP8_T POSITIVEEdge_h;/* '<S35>/POSITIVE Edge' */
  P_NEGATIVEEdge_EXP8_T NEGATIVEEdge_h;/* '<S35>/NEGATIVE Edge' */
  P_POSITIVEEdge_EXP8_T POSITIVEEdge_ou;/* '<S32>/POSITIVE Edge' */
  P_NEGATIVEEdge_EXP8_T NEGATIVEEdge_c;/* '<S32>/NEGATIVE Edge' */
  P_POSITIVEEdge_EXP8_T POSITIVEEdge_o;/* '<S29>/POSITIVE Edge' */
  P_NEGATIVEEdge_EXP8_T NEGATIVEEdge_d;/* '<S29>/NEGATIVE Edge' */
  P_POSITIVEEdge_EXP8_T POSITIVEEdge_p;/* '<S26>/POSITIVE Edge' */
  P_NEGATIVEEdge_EXP8_T NEGATIVEEdge_o;/* '<S26>/NEGATIVE Edge' */
  P_POSITIVEEdge_EXP8_T POSITIVEEdge;  /* '<S23>/POSITIVE Edge' */
  P_NEGATIVEEdge_EXP8_T NEGATIVEEdge;  /* '<S23>/NEGATIVE Edge' */
  P_Subsystem_EXP8_T Subsystem;        /* '<S13>/Subsystem' */
};

/* Real-time Model Data Structure */
struct tag_RTM_EXP8_T {
  const char_T *errorStatus;
  RTWLogInfo *rtwLogInfo;
  RTWSolverInfo solverInfo;
  X_EXP8_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  boolean_T *contStateDisabled;
  boolean_T zCCacheNeedsReset;
  boolean_T derivCacheNeedsReset;
  boolean_T CTOutputIncnstWithState;
  real_T odeY[97];
  real_T odeF[3][97];
  ODE3_IntgData intgData;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    int_T numContStates;
    int_T numPeriodicContStates;
    int_T numSampTimes;
  } Sizes;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    uint32_T clockTickH0;
    time_T stepSize0;
    uint32_T clockTick1;
    uint32_T clockTickH1;
    struct {
      uint8_T TID[4];
    } TaskCounters;

    time_T tFinal;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[4];
  } Timing;
};

/* Block parameters (default storage) */
extern P_EXP8_T EXP8_P;

/* Block signals (default storage) */
extern B_EXP8_T EXP8_B;

/* Continuous states (default storage) */
extern X_EXP8_T EXP8_X;

/* Block states (default storage) */
extern DW_EXP8_T EXP8_DW;

/* Zero-crossing (trigger) state */
extern PrevZCX_EXP8_T EXP8_PrevZCX;

/* Model entry point functions */
extern void EXP8_initialize(void);
extern void EXP8_step(void);
extern void EXP8_terminate(void);

/* Real-time Model object */
extern RT_MODEL_EXP8_T *const EXP8_M;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'EXP8'
 * '<S1>'   : 'EXP8/CONTROLLER'
 * '<S2>'   : 'EXP8/CONTROLLER ACTUATOR CHANNEL'
 * '<S3>'   : 'EXP8/Edge Detector1'
 * '<S4>'   : 'EXP8/Edge Detector2'
 * '<S5>'   : 'EXP8/Edge Detector3'
 * '<S6>'   : 'EXP8/Edge Detector4'
 * '<S7>'   : 'EXP8/Edge Detector5'
 * '<S8>'   : 'EXP8/Edge Detector6'
 * '<S9>'   : 'EXP8/Edge Detector7'
 * '<S10>'  : 'EXP8/Edge Detector8'
 * '<S11>'  : 'EXP8/PLANTA'
 * '<S12>'  : 'EXP8/SENSOR CONTROLLER CHANNEL'
 * '<S13>'  : 'EXP8/CONTROLLER/PE CTRL V1'
 * '<S14>'  : 'EXP8/CONTROLLER/PE CTRL V1/Subsystem'
 * '<S15>'  : 'EXP8/CONTROLLER/PE CTRL V1/Triggered Subsystem'
 * '<S16>'  : 'EXP8/CONTROLLER/PE CTRL V1/Triggered Subsystem/MATLAB Function'
 * '<S17>'  : 'EXP8/CONTROLLER/PE CTRL V1/Triggered Subsystem/Select Page'
 * '<S18>'  : 'EXP8/CONTROLLER ACTUATOR CHANNEL/DROPS'
 * '<S19>'  : 'EXP8/CONTROLLER ACTUATOR CHANNEL/DROPS/Drop Channel'
 * '<S20>'  : 'EXP8/CONTROLLER ACTUATOR CHANNEL/DROPS/MATLAB Function'
 * '<S21>'  : 'EXP8/CONTROLLER ACTUATOR CHANNEL/DROPS/Triggered Subsystem'
 * '<S22>'  : 'EXP8/CONTROLLER ACTUATOR CHANNEL/DROPS/Drop Channel/MATLAB Function'
 * '<S23>'  : 'EXP8/Edge Detector1/Model'
 * '<S24>'  : 'EXP8/Edge Detector1/Model/NEGATIVE Edge'
 * '<S25>'  : 'EXP8/Edge Detector1/Model/POSITIVE Edge'
 * '<S26>'  : 'EXP8/Edge Detector2/Model'
 * '<S27>'  : 'EXP8/Edge Detector2/Model/NEGATIVE Edge'
 * '<S28>'  : 'EXP8/Edge Detector2/Model/POSITIVE Edge'
 * '<S29>'  : 'EXP8/Edge Detector3/Model'
 * '<S30>'  : 'EXP8/Edge Detector3/Model/NEGATIVE Edge'
 * '<S31>'  : 'EXP8/Edge Detector3/Model/POSITIVE Edge'
 * '<S32>'  : 'EXP8/Edge Detector4/Model'
 * '<S33>'  : 'EXP8/Edge Detector4/Model/NEGATIVE Edge'
 * '<S34>'  : 'EXP8/Edge Detector4/Model/POSITIVE Edge'
 * '<S35>'  : 'EXP8/Edge Detector5/Model'
 * '<S36>'  : 'EXP8/Edge Detector5/Model/NEGATIVE Edge'
 * '<S37>'  : 'EXP8/Edge Detector5/Model/POSITIVE Edge'
 * '<S38>'  : 'EXP8/Edge Detector6/Model'
 * '<S39>'  : 'EXP8/Edge Detector6/Model/NEGATIVE Edge'
 * '<S40>'  : 'EXP8/Edge Detector6/Model/POSITIVE Edge'
 * '<S41>'  : 'EXP8/Edge Detector7/Model'
 * '<S42>'  : 'EXP8/Edge Detector7/Model/NEGATIVE Edge'
 * '<S43>'  : 'EXP8/Edge Detector7/Model/POSITIVE Edge'
 * '<S44>'  : 'EXP8/Edge Detector8/Model'
 * '<S45>'  : 'EXP8/Edge Detector8/Model/NEGATIVE Edge'
 * '<S46>'  : 'EXP8/Edge Detector8/Model/POSITIVE Edge'
 * '<S47>'  : 'EXP8/PLANTA/Nexus'
 * '<S48>'  : 'EXP8/PLANTA/Subsystem'
 * '<S49>'  : 'EXP8/PLANTA/Nexus/Beacon_Mobile'
 * '<S50>'  : 'EXP8/PLANTA/Nexus/Distance Measurement'
 * '<S51>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor'
 * '<S52>'  : 'EXP8/PLANTA/Nexus/Ground'
 * '<S53>'  : 'EXP8/PLANTA/Nexus/Nexus Robot'
 * '<S54>'  : 'EXP8/PLANTA/Nexus/Trajectory Plot V.Casanova'
 * '<S55>'  : 'EXP8/PLANTA/Nexus/Walls'
 * '<S56>'  : 'EXP8/PLANTA/Nexus/World Frame with gravity'
 * '<S57>'  : 'EXP8/PLANTA/Nexus/Distance Measurement/PS-Simulink Converter1'
 * '<S58>'  : 'EXP8/PLANTA/Nexus/Distance Measurement/PS-Simulink Converter2'
 * '<S59>'  : 'EXP8/PLANTA/Nexus/Distance Measurement/PS-Simulink Converter3'
 * '<S60>'  : 'EXP8/PLANTA/Nexus/Distance Measurement/PS-Simulink Converter4'
 * '<S61>'  : 'EXP8/PLANTA/Nexus/Distance Measurement/PS-Simulink Converter1/EVAL_KEY'
 * '<S62>'  : 'EXP8/PLANTA/Nexus/Distance Measurement/PS-Simulink Converter2/EVAL_KEY'
 * '<S63>'  : 'EXP8/PLANTA/Nexus/Distance Measurement/PS-Simulink Converter3/EVAL_KEY'
 * '<S64>'  : 'EXP8/PLANTA/Nexus/Distance Measurement/PS-Simulink Converter4/EVAL_KEY'
 * '<S65>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter'
 * '<S66>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter1'
 * '<S67>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter2'
 * '<S68>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter3'
 * '<S69>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter4'
 * '<S70>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter5'
 * '<S71>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles'
 * '<S72>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter/EVAL_KEY'
 * '<S73>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter1/EVAL_KEY'
 * '<S74>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter2/EVAL_KEY'
 * '<S75>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter3/EVAL_KEY'
 * '<S76>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter4/EVAL_KEY'
 * '<S77>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/PS-Simulink Converter5/EVAL_KEY'
 * '<S78>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles/Angle Calculation'
 * '<S79>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles/Quaternion Normalize'
 * '<S80>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles/Angle Calculation/Protect asincos input'
 * '<S81>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles/Angle Calculation/Protect asincos input/If Action Subsystem'
 * '<S82>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles/Angle Calculation/Protect asincos input/If Action Subsystem1'
 * '<S83>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles/Angle Calculation/Protect asincos input/If Action Subsystem2'
 * '<S84>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles/Quaternion Normalize/Quaternion Modulus'
 * '<S85>'  : 'EXP8/PLANTA/Nexus/Global Position Sensor/Quaternions to Rotation Angles/Quaternion Normalize/Quaternion Modulus/Quaternion Norm'
 * '<S86>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Sensors'
 * '<S87>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1'
 * '<S88>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2'
 * '<S89>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3'
 * '<S90>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4'
 * '<S91>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR'
 * '<S92>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/Encoder'
 * '<S93>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/LTI System1'
 * '<S94>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/PID Controller'
 * '<S95>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/Wheel'
 * '<S96>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Angle Conversion'
 * '<S97>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical'
 * '<S98>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Mechanics'
 * '<S99>'  : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter'
 * '<S100>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter1'
 * '<S101>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter2'
 * '<S102>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter3'
 * '<S103>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Deadzone'
 * '<S104>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter'
 * '<S105>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter1'
 * '<S106>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter/EVAL_KEY'
 * '<S107>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter1/EVAL_KEY'
 * '<S108>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter/EVAL_KEY'
 * '<S109>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter1/EVAL_KEY'
 * '<S110>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter2/EVAL_KEY'
 * '<S111>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter3/EVAL_KEY'
 * '<S112>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/Encoder/Difference'
 * '<S113>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/LTI System1/IO Delay'
 * '<S114>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/LTI System1/Input Delay'
 * '<S115>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/LTI System1/Output Delay'
 * '<S116>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;1/PID Controller/Discrete Derivative'
 * '<S117>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR'
 * '<S118>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/Encoder'
 * '<S119>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/LTI System2'
 * '<S120>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/PID Controller'
 * '<S121>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/Wheel'
 * '<S122>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Angle Conversion'
 * '<S123>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical'
 * '<S124>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Mechanics'
 * '<S125>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter'
 * '<S126>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter1'
 * '<S127>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter2'
 * '<S128>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter3'
 * '<S129>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Deadzone'
 * '<S130>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter'
 * '<S131>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter1'
 * '<S132>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter/EVAL_KEY'
 * '<S133>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter1/EVAL_KEY'
 * '<S134>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter/EVAL_KEY'
 * '<S135>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter1/EVAL_KEY'
 * '<S136>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter2/EVAL_KEY'
 * '<S137>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter3/EVAL_KEY'
 * '<S138>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/Encoder/Difference'
 * '<S139>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/LTI System2/IO Delay'
 * '<S140>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/LTI System2/Input Delay'
 * '<S141>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/LTI System2/Output Delay'
 * '<S142>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;2/PID Controller/Discrete Derivative'
 * '<S143>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR'
 * '<S144>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/Encoder'
 * '<S145>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/LTI System1'
 * '<S146>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/PID Controller'
 * '<S147>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/Wheel'
 * '<S148>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Angle Conversion'
 * '<S149>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical'
 * '<S150>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Mechanics'
 * '<S151>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter'
 * '<S152>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter1'
 * '<S153>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter2'
 * '<S154>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter3'
 * '<S155>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Deadzone'
 * '<S156>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter'
 * '<S157>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter1'
 * '<S158>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter/EVAL_KEY'
 * '<S159>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter1/EVAL_KEY'
 * '<S160>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter/EVAL_KEY'
 * '<S161>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter1/EVAL_KEY'
 * '<S162>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter2/EVAL_KEY'
 * '<S163>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter3/EVAL_KEY'
 * '<S164>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/Encoder/Difference'
 * '<S165>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/LTI System1/IO Delay'
 * '<S166>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/LTI System1/Input Delay'
 * '<S167>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/LTI System1/Output Delay'
 * '<S168>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;3/PID Controller/Discrete Derivative'
 * '<S169>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR'
 * '<S170>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/Encoder'
 * '<S171>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/LTI System2'
 * '<S172>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/PID Controller'
 * '<S173>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/Wheel'
 * '<S174>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Angle Conversion'
 * '<S175>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical'
 * '<S176>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Mechanics'
 * '<S177>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter'
 * '<S178>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter1'
 * '<S179>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter2'
 * '<S180>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter3'
 * '<S181>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Deadzone'
 * '<S182>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter'
 * '<S183>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter1'
 * '<S184>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter/EVAL_KEY'
 * '<S185>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Simulink-PS Converter1/EVAL_KEY'
 * '<S186>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter/EVAL_KEY'
 * '<S187>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter1/EVAL_KEY'
 * '<S188>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter2/EVAL_KEY'
 * '<S189>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/PS-Simulink Converter3/EVAL_KEY'
 * '<S190>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/Encoder/Difference'
 * '<S191>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/LTI System2/IO Delay'
 * '<S192>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/LTI System2/Input Delay'
 * '<S193>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/LTI System2/Output Delay'
 * '<S194>' : 'EXP8/PLANTA/Nexus/Nexus Robot/Wheel &#x3C9;4/PID Controller/Discrete Derivative'
 * '<S195>' : 'EXP8/PLANTA/Nexus/Trajectory Plot V.Casanova/Simulink-PS Converter'
 * '<S196>' : 'EXP8/PLANTA/Nexus/Trajectory Plot V.Casanova/Simulink-PS Converter1'
 * '<S197>' : 'EXP8/PLANTA/Nexus/Trajectory Plot V.Casanova/Simulink-PS Converter/EVAL_KEY'
 * '<S198>' : 'EXP8/PLANTA/Nexus/Trajectory Plot V.Casanova/Simulink-PS Converter1/EVAL_KEY'
 * '<S199>' : 'EXP8/PLANTA/Nexus/Walls/Beacon_1'
 * '<S200>' : 'EXP8/PLANTA/Nexus/Walls/Beacon_2'
 * '<S201>' : 'EXP8/PLANTA/Nexus/Walls/Beacon_3'
 * '<S202>' : 'EXP8/PLANTA/Nexus/Walls/Beacon_4'
 * '<S203>' : 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'
 * '<S204>' : 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration/EVAL_KEY'
 * '<S205>' : 'EXP8/SENSOR CONTROLLER CHANNEL/DROPS'
 * '<S206>' : 'EXP8/SENSOR CONTROLLER CHANNEL/DROPS/Drop Channel'
 * '<S207>' : 'EXP8/SENSOR CONTROLLER CHANNEL/DROPS/MATLAB Function'
 * '<S208>' : 'EXP8/SENSOR CONTROLLER CHANNEL/DROPS/Triggered Subsystem'
 * '<S209>' : 'EXP8/SENSOR CONTROLLER CHANNEL/DROPS/Drop Channel/MATLAB Function'
 */
#endif                                 /* RTW_HEADER_EXP8_h_ */
