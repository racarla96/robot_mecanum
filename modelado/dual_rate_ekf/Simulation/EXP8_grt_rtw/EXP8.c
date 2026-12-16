/*
 * EXP8.c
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

#include "EXP8.h"
#include "EXP8_private.h"

/* Block signals (default storage) */
B_EXP8_T EXP8_B;

/* Continuous states */
X_EXP8_T EXP8_X;

/* Block states (default storage) */
DW_EXP8_T EXP8_DW;

/* Previous zero-crossings (trigger) states */
PrevZCX_EXP8_T EXP8_PrevZCX;

/* Real-time model */
static RT_MODEL_EXP8_T EXP8_M_;
RT_MODEL_EXP8_T *const EXP8_M = &EXP8_M_;

/* Forward declaration for local functions */
static void EXP8_rng_b(real_T varargin_1);
static void EXP8_rng(real_T varargin_1);
static real_T EXP8_rand_b(void);
static real_T EXP8_rand(void);
static void rate_scheduler(void);

/*
 *         This function updates active task flag for each subrate.
 *         The function is called at model base rate, hence the
 *         generated code self-manages all its subrates.
 */
static void rate_scheduler(void)
{
  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (EXP8_M->Timing.TaskCounters.TID[2])++;
  if ((EXP8_M->Timing.TaskCounters.TID[2]) > 9) {/* Sample time: [0.01s, 0.0s] */
    EXP8_M->Timing.TaskCounters.TID[2] = 0;
  }

  (EXP8_M->Timing.TaskCounters.TID[3])++;
  if ((EXP8_M->Timing.TaskCounters.TID[3]) > 99) {/* Sample time: [0.1s, 0.0s] */
    EXP8_M->Timing.TaskCounters.TID[3] = 0;
  }
}

/* Projection for root system: '<Root>' */
void EXP8_projection(void)
{
  NeslSimulationData *simulationData;
  NeuDiagnosticManager *diagnosticManager;
  NeuDiagnosticTree *diagnosticTree;
  real_T tmp_1[24];
  real_T time;
  int32_T tmp_3;
  int_T tmp_2[7];
  boolean_T tmp;
  boolean_T tmp_0;

  /* Projection for SimscapeExecutionBlock: '<S204>/STATE_1' */
  simulationData = (NeslSimulationData *)EXP8_DW.STATE_1_SimData;
  time = EXP8_M->Timing.t[0];
  simulationData->mData->mTime.mN = 1;
  simulationData->mData->mTime.mX = &time;
  simulationData->mData->mContStates.mN = 93;
  simulationData->mData->mContStates.mX =
    &EXP8_X.EXP8PLANTANexusx6_DOF_JointPxp[0];
  simulationData->mData->mDiscStates.mN = 0;
  simulationData->mData->mDiscStates.mX = &EXP8_DW.STATE_1_Discrete;
  simulationData->mData->mModeVector.mN = 0;
  simulationData->mData->mModeVector.mX = &EXP8_DW.STATE_1_Modes;
  tmp = false;
  simulationData->mData->mFoundZcEvents = tmp;
  tmp = rtmIsMajorTimeStep(EXP8_M);
  simulationData->mData->mIsMajorTimeStep = tmp;
  tmp_0 = false;
  simulationData->mData->mIsSolverAssertCheck = tmp_0;
  simulationData->mData->mIsSolverCheckingCIC = false;
  tmp_0 = rtsiIsSolverComputingJacobian(&EXP8_M->solverInfo);
  simulationData->mData->mIsComputingJacobian = tmp_0;
  simulationData->mData->mIsEvaluatingF0 = false;
  simulationData->mData->mIsSolverRequestingReset = false;
  simulationData->mData->mIsOkayToUpdateMode = tmp;
  tmp_2[0] = 0;
  tmp_1[0] = EXP8_B.INTERNAL_1_1_1[0];
  tmp_1[1] = EXP8_B.INTERNAL_1_1_1[1];
  tmp_1[2] = EXP8_B.INTERNAL_1_1_1[2];
  tmp_1[3] = EXP8_B.INTERNAL_1_1_1[3];
  tmp_2[1] = 4;
  tmp_1[4] = EXP8_B.INTERNAL_2_1_1[0];
  tmp_1[5] = EXP8_B.INTERNAL_2_1_1[1];
  tmp_1[6] = EXP8_B.INTERNAL_2_1_1[2];
  tmp_1[7] = EXP8_B.INTERNAL_2_1_1[3];
  tmp_2[2] = 8;
  tmp_1[8] = EXP8_B.INTERNAL_3_1_1[0];
  tmp_1[9] = EXP8_B.INTERNAL_3_1_1[1];
  tmp_1[10] = EXP8_B.INTERNAL_3_1_1[2];
  tmp_1[11] = EXP8_B.INTERNAL_3_1_1[3];
  tmp_2[3] = 12;
  tmp_1[12] = EXP8_B.INTERNAL_4_1_1[0];
  tmp_1[13] = EXP8_B.INTERNAL_4_1_1[1];
  tmp_1[14] = EXP8_B.INTERNAL_4_1_1[2];
  tmp_1[15] = EXP8_B.INTERNAL_4_1_1[3];
  tmp_2[4] = 16;
  tmp_1[16] = EXP8_B.INPUT_9_1_1[0];
  tmp_1[17] = EXP8_B.INPUT_9_1_1[1];
  tmp_1[18] = EXP8_B.INPUT_9_1_1[2];
  tmp_1[19] = EXP8_B.INPUT_9_1_1[3];
  tmp_2[5] = 20;
  tmp_1[20] = EXP8_B.INPUT_10_1_1[0];
  tmp_1[21] = EXP8_B.INPUT_10_1_1[1];
  tmp_1[22] = EXP8_B.INPUT_10_1_1[2];
  tmp_1[23] = EXP8_B.INPUT_10_1_1[3];
  tmp_2[6] = 24;
  simulationData->mData->mInputValues.mN = 24;
  simulationData->mData->mInputValues.mX = &tmp_1[0];
  simulationData->mData->mInputOffsets.mN = 7;
  simulationData->mData->mInputOffsets.mX = &tmp_2[0];
  diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.STATE_1_DiagMgr;
  diagnosticTree = neu_diagnostic_manager_get_initial_tree(diagnosticManager);
  tmp_3 = ne_simulator_method((NeslSimulator *)EXP8_DW.STATE_1_Simulator,
    NESL_SIM_PROJECTION, simulationData, diagnosticManager);
  if (tmp_3 != 0) {
    tmp = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
    if (tmp) {
      char *msg;
      msg = rtw_diagnostics_msg(diagnosticTree);
      rtmSetErrorStatus(EXP8_M, msg);
    }
  }

  /* End of Projection for SimscapeExecutionBlock: '<S204>/STATE_1' */
}

/*
 * This function updates continuous states using the ODE3 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  /* Solver Matrices */
  static const real_T rt_ODE3_A[3] = {
    1.0/2.0, 3.0/4.0, 1.0
  };

  static const real_T rt_ODE3_B[3][3] = {
    { 1.0/2.0, 0.0, 0.0 },

    { 0.0, 3.0/4.0, 0.0 },

    { 2.0/9.0, 1.0/3.0, 4.0/9.0 }
  };

  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE3_IntgData *id = (ODE3_IntgData *)rtsiGetSolverData(si);
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T hB[3];
  int_T i;
  int_T nXc = 97;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  EXP8_derivatives();

  /* f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*)); */
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  EXP8_step();
  EXP8_derivatives();

  /* f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*)); */
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  EXP8_step();
  EXP8_derivatives();

  /* tnew = t + hA(3);
     ynew = y + f*hB(:,3); */
  for (i = 0; i <= 2; i++) {
    hB[i] = h * rt_ODE3_B[2][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1] + f2[i]*hB[2]);
  }

  rtsiSetT(si, tnew);
  EXP8_step();
  EXP8_projection();
  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

/*
 * System initialize for trigger system:
 *    '<S13>/Subsystem'
 *    '<S11>/Subsystem'
 */
void EXP8_Subsystem_Init(B_Subsystem_EXP8_T *localB, P_Subsystem_EXP8_T *localP)
{
  /* SystemInitialize for Sum: '<S14>/Add' incorporates:
   *  Outport: '<S14>/id'
   */
  localB->Add = localP->id_Y0;
}

/*
 * Output and update for trigger system:
 *    '<S13>/Subsystem'
 *    '<S11>/Subsystem'
 */
void EXP8_Subsystem(RT_MODEL_EXP8_T * const EXP8_M, real_T rtu_Trigger,
                    B_Subsystem_EXP8_T *localB, P_Subsystem_EXP8_T *localP,
                    ZCE_Subsystem_EXP8_T *localZCE)
{
  /* Outputs for Triggered SubSystem: '<S13>/Subsystem' incorporates:
   *  TriggerPort: '<S14>/Trigger'
   */
  if (rtmIsMajorTimeStep(EXP8_M)) {
    ZCEventType zcEvent;
    zcEvent = rt_ZCFcn(ANY_ZERO_CROSSING,&localZCE->Subsystem_Trig_ZCE,
                       (rtu_Trigger));
    if (zcEvent != NO_ZCEVENT) {
      /* Sum: '<S14>/Add' incorporates:
       *  Constant: '<S14>/Constant'
       *  Memory: '<S14>/Memory'
       */
      localB->Add += localP->Constant_Value;
    }
  }

  /* End of Outputs for SubSystem: '<S13>/Subsystem' */
}

/*
 * System initialize for atomic system:
 *    '<S19>/MATLAB Function'
 *    '<S206>/MATLAB Function'
 */
void EXP8_MATLABFunction_Init(DW_MATLABFunction_EXP8_T *localDW)
{
  localDW->trigger_state_not_empty = false;
}

/*
 * Output and update for atomic system:
 *    '<S19>/MATLAB Function'
 *    '<S206>/MATLAB Function'
 */
void EXP8_MATLABFunction(real_T rtu_IN, B_MATLABFunction_EXP8_T *localB,
  DW_MATLABFunction_EXP8_T *localDW)
{
  if (!localDW->trigger_state_not_empty) {
    if (rtu_IN != 0.0) {
      localDW->trigger_state = true;
      localDW->trigger_state_not_empty = true;
    } else {
      localDW->trigger_state = false;
      localDW->trigger_state_not_empty = true;
    }
  } else if (rtu_IN != 0.0) {
    localDW->trigger_state = !localDW->trigger_state;
  }

  localB->TRIG = localDW->trigger_state;
}

/*
 * System initialize for atomic system:
 *    '<S18>/MATLAB Function'
 *    '<S205>/MATLAB Function'
 */
void EXP8_MATLABFunction_e_Init(DW_MATLABFunction_EXP8_j_T *localDW)
{
  localDW->trigger_state_not_empty = false;
}

/*
 * Output and update for atomic system:
 *    '<S18>/MATLAB Function'
 *    '<S205>/MATLAB Function'
 */
void EXP8_MATLABFunction_b(boolean_T rtu_IN, B_MATLABFunction_EXP8_a_T *localB,
  DW_MATLABFunction_EXP8_j_T *localDW)
{
  if (!localDW->trigger_state_not_empty) {
    if (rtu_IN) {
      localDW->trigger_state = true;
      localDW->trigger_state_not_empty = true;
    } else {
      localDW->trigger_state = false;
      localDW->trigger_state_not_empty = true;
    }
  }

  if (rtu_IN) {
    localDW->trigger_state = !localDW->trigger_state;
  }

  localB->TRIG = localDW->trigger_state;
}

/*
 * System initialize for enable system:
 *    '<S23>/NEGATIVE Edge'
 *    '<S26>/NEGATIVE Edge'
 *    '<S29>/NEGATIVE Edge'
 *    '<S32>/NEGATIVE Edge'
 *    '<S35>/NEGATIVE Edge'
 *    '<S38>/NEGATIVE Edge'
 *    '<S41>/NEGATIVE Edge'
 *    '<S44>/NEGATIVE Edge'
 */
void EXP8_NEGATIVEEdge_Init(B_NEGATIVEEdge_EXP8_T *localB, P_NEGATIVEEdge_EXP8_T
  *localP)
{
  /* SystemInitialize for RelationalOperator: '<S24>/Relational Operator1' incorporates:
   *  Outport: '<S24>/OUT'
   */
  localB->RelationalOperator1 = localP->OUT_Y0;
}

/*
 * Output and update for enable system:
 *    '<S23>/NEGATIVE Edge'
 *    '<S26>/NEGATIVE Edge'
 *    '<S29>/NEGATIVE Edge'
 *    '<S32>/NEGATIVE Edge'
 *    '<S35>/NEGATIVE Edge'
 *    '<S38>/NEGATIVE Edge'
 *    '<S41>/NEGATIVE Edge'
 *    '<S44>/NEGATIVE Edge'
 */
void EXP8_NEGATIVEEdge(real_T rtu_Enable, boolean_T rtu_IN, boolean_T
  rtu_INprevious, B_NEGATIVEEdge_EXP8_T *localB)
{
  /* Outputs for Enabled SubSystem: '<S23>/NEGATIVE Edge' incorporates:
   *  EnablePort: '<S24>/Enable'
   */
  if (rtu_Enable > 0.0) {
    /* RelationalOperator: '<S24>/Relational Operator1' */
    localB->RelationalOperator1 = ((int32_T)rtu_INprevious > (int32_T)rtu_IN);
  }

  /* End of Outputs for SubSystem: '<S23>/NEGATIVE Edge' */
}

/*
 * System initialize for enable system:
 *    '<S23>/POSITIVE Edge'
 *    '<S26>/POSITIVE Edge'
 *    '<S29>/POSITIVE Edge'
 *    '<S32>/POSITIVE Edge'
 *    '<S35>/POSITIVE Edge'
 *    '<S38>/POSITIVE Edge'
 *    '<S41>/POSITIVE Edge'
 *    '<S44>/POSITIVE Edge'
 */
void EXP8_POSITIVEEdge_Init(B_POSITIVEEdge_EXP8_T *localB, P_POSITIVEEdge_EXP8_T
  *localP)
{
  /* SystemInitialize for RelationalOperator: '<S25>/Relational Operator1' incorporates:
   *  Outport: '<S25>/OUT'
   */
  localB->RelationalOperator1 = localP->OUT_Y0;
}

/*
 * Output and update for enable system:
 *    '<S23>/POSITIVE Edge'
 *    '<S26>/POSITIVE Edge'
 *    '<S29>/POSITIVE Edge'
 *    '<S32>/POSITIVE Edge'
 *    '<S35>/POSITIVE Edge'
 *    '<S38>/POSITIVE Edge'
 *    '<S41>/POSITIVE Edge'
 *    '<S44>/POSITIVE Edge'
 */
void EXP8_POSITIVEEdge(real_T rtu_Enable, boolean_T rtu_IN, boolean_T
  rtu_INprevious, B_POSITIVEEdge_EXP8_T *localB)
{
  /* Outputs for Enabled SubSystem: '<S23>/POSITIVE Edge' incorporates:
   *  EnablePort: '<S25>/Enable'
   */
  if (rtu_Enable > 0.0) {
    /* RelationalOperator: '<S25>/Relational Operator1' */
    localB->RelationalOperator1 = ((int32_T)rtu_IN > (int32_T)rtu_INprevious);
  }

  /* End of Outputs for SubSystem: '<S23>/POSITIVE Edge' */
}

/*
 * Output and update for atomic system:
 *    '<S97>/Deadzone'
 *    '<S123>/Deadzone'
 *    '<S149>/Deadzone'
 *    '<S175>/Deadzone'
 */
void EXP8_Deadzone(real_T rtu_u_min, real_T rtu_u, B_Deadzone_EXP8_T *localB)
{
  localB->y = rtu_u;
  if (rtu_u < rtu_u_min) {
    localB->y = 0.0;
  }
}

static void EXP8_rng_b(real_T varargin_1)
{
  int32_T t;
  if (varargin_1 < 4.294967296E+9) {
    if (varargin_1 >= 0.0) {
      EXP8_DW.state_j = (uint32_T)varargin_1;
    } else {
      EXP8_DW.state_j = 0U;
    }
  } else {
    EXP8_DW.state_j = MAX_uint32_T;
  }

  if (EXP8_DW.method == 7U) {
    uint32_T r;
    if (EXP8_DW.state_j == 0U) {
      EXP8_DW.state_j = 5489U;
    }

    r = EXP8_DW.state_j;
    EXP8_DW.state[0] = EXP8_DW.state_j;
    for (t = 0; t < 623; t++) {
      r = ((r >> 30U ^ r) * 1812433253U + t) + 1U;
      EXP8_DW.state[t + 1] = r;
    }

    EXP8_DW.state[624] = 624U;
  } else if (EXP8_DW.method == 5U) {
    EXP8_DW.state_l[0] = 362436069U;
    EXP8_DW.state_l[1] = EXP8_DW.state_j;
    if (EXP8_DW.state_l[1] == 0U) {
      EXP8_DW.state_l[1] = 521288629U;
    }
  } else {
    uint32_T r;
    r = EXP8_DW.state_j >> 16U;
    t = (int32_T)(EXP8_DW.state_j & 32768U);
    r += (((EXP8_DW.state_j - (r << 16U)) - t) << 16U) + t;
    if (r < 1U) {
      r = 1144108930U;
    } else if (r > 2147483646U) {
      r = 2147483646U;
    }

    EXP8_DW.seed = r;
  }

  EXP8_DW.method_o = 0U;
}

static void EXP8_rng(real_T varargin_1)
{
  int32_T t;
  if (varargin_1 < 4.294967296E+9) {
    if (varargin_1 >= 0.0) {
      EXP8_DW.state_m = (uint32_T)varargin_1;
    } else {
      EXP8_DW.state_m = 0U;
    }
  } else {
    EXP8_DW.state_m = MAX_uint32_T;
  }

  if (EXP8_DW.method_f == 7U) {
    uint32_T r;
    if (EXP8_DW.state_m == 0U) {
      EXP8_DW.state_m = 5489U;
    }

    r = EXP8_DW.state_m;
    EXP8_DW.state_bh[0] = EXP8_DW.state_m;
    for (t = 0; t < 623; t++) {
      r = ((r >> 30U ^ r) * 1812433253U + t) + 1U;
      EXP8_DW.state_bh[t + 1] = r;
    }

    EXP8_DW.state_bh[624] = 624U;
  } else if (EXP8_DW.method_f == 5U) {
    EXP8_DW.state_c[0] = 362436069U;
    EXP8_DW.state_c[1] = EXP8_DW.state_m;
    if (EXP8_DW.state_c[1] == 0U) {
      EXP8_DW.state_c[1] = 521288629U;
    }
  } else {
    uint32_T r;
    r = EXP8_DW.state_m >> 16U;
    t = (int32_T)(EXP8_DW.state_m & 32768U);
    r += (((EXP8_DW.state_m - (r << 16U)) - t) << 16U) + t;
    if (r < 1U) {
      r = 1144108930U;
    } else if (r > 2147483646U) {
      r = 2147483646U;
    }

    EXP8_DW.seed_l = r;
  }

  EXP8_DW.method_i = 0U;
}

static real_T EXP8_rand_b(void)
{
  real_T r;
  int32_T b_kk;
  int32_T i;
  uint32_T c_state[625];
  uint32_T b_u[2];
  if (EXP8_DW.method == 4U) {
    uint32_T mti;
    uint32_T y;
    y = EXP8_DW.seed / 127773U;
    mti = (EXP8_DW.seed - y * 127773U) * 16807U;
    y *= 2836U;
    if (mti < y) {
      mti = ~(y - mti) & 2147483647U;
    } else {
      mti -= y;
    }

    EXP8_DW.seed = mti;
    r = (real_T)mti * 4.6566128752457969E-10;
  } else if (EXP8_DW.method == 5U) {
    uint32_T mti;
    uint32_T y;
    mti = 69069U * EXP8_DW.state_l[0] + 1234567U;
    y = EXP8_DW.state_l[1] << 13 ^ EXP8_DW.state_l[1];
    y ^= y >> 17;
    y ^= y << 5;
    EXP8_DW.state_l[0] = mti;
    EXP8_DW.state_l[1] = y;
    r = (real_T)(mti + y) * 2.328306436538696E-10;
  } else {
    memcpy(&c_state[0], &EXP8_DW.state[0], 625U * sizeof(uint32_T));

    /* ========================= COPYRIGHT NOTICE ============================ */
    /*  This is a uniform (0,1) pseudorandom number generator based on:        */
    /*                                                                         */
    /*  A C-program for MT19937, with initialization improved 2002/1/26.       */
    /*  Coded by Takuji Nishimura and Makoto Matsumoto.                        */
    /*                                                                         */
    /*  Copyright (C) 1997 - 2002, Makoto Matsumoto and Takuji Nishimura,      */
    /*  All rights reserved.                                                   */
    /*                                                                         */
    /*  Redistribution and use in source and binary forms, with or without     */
    /*  modification, are permitted provided that the following conditions     */
    /*  are met:                                                               */
    /*                                                                         */
    /*    1. Redistributions of source code must retain the above copyright    */
    /*       notice, this list of conditions and the following disclaimer.     */
    /*                                                                         */
    /*    2. Redistributions in binary form must reproduce the above copyright */
    /*       notice, this list of conditions and the following disclaimer      */
    /*       in the documentation and/or other materials provided with the     */
    /*       distribution.                                                     */
    /*                                                                         */
    /*    3. The names of its contributors may not be used to endorse or       */
    /*       promote products derived from this software without specific      */
    /*       prior written permission.                                         */
    /*                                                                         */
    /*  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS    */
    /*  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT      */
    /*  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR  */
    /*  A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT  */
    /*  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,  */
    /*  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT       */
    /*  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,  */
    /*  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY  */
    /*  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT    */
    /*  (INCLUDING  NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE */
    /*  OF THIS  SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.  */
    /*                                                                         */
    /* =============================   END   ================================= */
    int32_T exitg1;
    do {
      uint32_T mti;
      exitg1 = 0;
      for (i = 0; i < 2; i++) {
        uint32_T y;
        mti = c_state[624] + 1U;
        if (c_state[624] + 1U >= 625U) {
          for (b_kk = 0; b_kk < 227; b_kk++) {
            y = (c_state[b_kk + 1] & 2147483647U) | (c_state[b_kk] & 2147483648U);
            if ((y & 1U) == 0U) {
              y >>= 1U;
            } else {
              y = y >> 1U ^ 2567483615U;
            }

            c_state[b_kk] = c_state[b_kk + 397] ^ y;
          }

          for (b_kk = 0; b_kk < 396; b_kk++) {
            y = (c_state[b_kk + 227] & 2147483648U) | (c_state[b_kk + 228] &
              2147483647U);
            if ((y & 1U) == 0U) {
              y >>= 1U;
            } else {
              y = y >> 1U ^ 2567483615U;
            }

            c_state[b_kk + 227] = c_state[b_kk] ^ y;
          }

          y = (c_state[623] & 2147483648U) | (c_state[0] & 2147483647U);
          if ((y & 1U) == 0U) {
            y >>= 1U;
          } else {
            y = y >> 1U ^ 2567483615U;
          }

          c_state[623] = c_state[396] ^ y;
          mti = 1U;
        }

        y = c_state[(int32_T)mti - 1];
        c_state[624] = mti;
        y ^= y >> 11U;
        y ^= y << 7U & 2636928640U;
        y ^= y << 15U & 4022730752U;
        b_u[i] = y >> 18U ^ y;
      }

      r = ((real_T)(b_u[0] >> 5U) * 6.7108864E+7 + (real_T)(b_u[1] >> 6U)) *
        1.1102230246251565E-16;
      if (r == 0.0) {
        boolean_T b_isvalid;
        if ((c_state[624] >= 1U) && (c_state[624] < 625U)) {
          boolean_T exitg2;
          b_isvalid = false;
          i = 0;
          exitg2 = false;
          while ((!exitg2) && (i + 1 < 625)) {
            if (c_state[i] == 0U) {
              i++;
            } else {
              b_isvalid = true;
              exitg2 = true;
            }
          }
        } else {
          b_isvalid = false;
        }

        if (!b_isvalid) {
          mti = 5489U;
          c_state[0] = 5489U;
          for (i = 0; i < 623; i++) {
            mti = ((mti >> 30U ^ mti) * 1812433253U + i) + 1U;
            c_state[i + 1] = mti;
          }

          c_state[624] = 624U;
        }
      } else {
        exitg1 = 1;
      }
    } while (exitg1 == 0);

    memcpy(&EXP8_DW.state[0], &c_state[0], 625U * sizeof(uint32_T));
  }

  return r;
}

static real_T EXP8_rand(void)
{
  real_T r;
  int32_T b_kk;
  int32_T i;
  uint32_T c_state[625];
  uint32_T b_u[2];
  if (EXP8_DW.method_f == 4U) {
    uint32_T mti;
    uint32_T y;
    y = EXP8_DW.seed_l / 127773U;
    mti = (EXP8_DW.seed_l - y * 127773U) * 16807U;
    y *= 2836U;
    if (mti < y) {
      mti = ~(y - mti) & 2147483647U;
    } else {
      mti -= y;
    }

    EXP8_DW.seed_l = mti;
    r = (real_T)mti * 4.6566128752457969E-10;
  } else if (EXP8_DW.method_f == 5U) {
    uint32_T mti;
    uint32_T y;
    mti = 69069U * EXP8_DW.state_c[0] + 1234567U;
    y = EXP8_DW.state_c[1] << 13 ^ EXP8_DW.state_c[1];
    y ^= y >> 17;
    y ^= y << 5;
    EXP8_DW.state_c[0] = mti;
    EXP8_DW.state_c[1] = y;
    r = (real_T)(mti + y) * 2.328306436538696E-10;
  } else {
    memcpy(&c_state[0], &EXP8_DW.state_bh[0], 625U * sizeof(uint32_T));

    /* ========================= COPYRIGHT NOTICE ============================ */
    /*  This is a uniform (0,1) pseudorandom number generator based on:        */
    /*                                                                         */
    /*  A C-program for MT19937, with initialization improved 2002/1/26.       */
    /*  Coded by Takuji Nishimura and Makoto Matsumoto.                        */
    /*                                                                         */
    /*  Copyright (C) 1997 - 2002, Makoto Matsumoto and Takuji Nishimura,      */
    /*  All rights reserved.                                                   */
    /*                                                                         */
    /*  Redistribution and use in source and binary forms, with or without     */
    /*  modification, are permitted provided that the following conditions     */
    /*  are met:                                                               */
    /*                                                                         */
    /*    1. Redistributions of source code must retain the above copyright    */
    /*       notice, this list of conditions and the following disclaimer.     */
    /*                                                                         */
    /*    2. Redistributions in binary form must reproduce the above copyright */
    /*       notice, this list of conditions and the following disclaimer      */
    /*       in the documentation and/or other materials provided with the     */
    /*       distribution.                                                     */
    /*                                                                         */
    /*    3. The names of its contributors may not be used to endorse or       */
    /*       promote products derived from this software without specific      */
    /*       prior written permission.                                         */
    /*                                                                         */
    /*  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS    */
    /*  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT      */
    /*  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR  */
    /*  A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT  */
    /*  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,  */
    /*  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT       */
    /*  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,  */
    /*  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY  */
    /*  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT    */
    /*  (INCLUDING  NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE */
    /*  OF THIS  SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.  */
    /*                                                                         */
    /* =============================   END   ================================= */
    int32_T exitg1;
    do {
      uint32_T mti;
      exitg1 = 0;
      for (i = 0; i < 2; i++) {
        uint32_T y;
        mti = c_state[624] + 1U;
        if (c_state[624] + 1U >= 625U) {
          for (b_kk = 0; b_kk < 227; b_kk++) {
            y = (c_state[b_kk + 1] & 2147483647U) | (c_state[b_kk] & 2147483648U);
            if ((y & 1U) == 0U) {
              y >>= 1U;
            } else {
              y = y >> 1U ^ 2567483615U;
            }

            c_state[b_kk] = c_state[b_kk + 397] ^ y;
          }

          for (b_kk = 0; b_kk < 396; b_kk++) {
            y = (c_state[b_kk + 227] & 2147483648U) | (c_state[b_kk + 228] &
              2147483647U);
            if ((y & 1U) == 0U) {
              y >>= 1U;
            } else {
              y = y >> 1U ^ 2567483615U;
            }

            c_state[b_kk + 227] = c_state[b_kk] ^ y;
          }

          y = (c_state[623] & 2147483648U) | (c_state[0] & 2147483647U);
          if ((y & 1U) == 0U) {
            y >>= 1U;
          } else {
            y = y >> 1U ^ 2567483615U;
          }

          c_state[623] = c_state[396] ^ y;
          mti = 1U;
        }

        y = c_state[(int32_T)mti - 1];
        c_state[624] = mti;
        y ^= y >> 11U;
        y ^= y << 7U & 2636928640U;
        y ^= y << 15U & 4022730752U;
        b_u[i] = y >> 18U ^ y;
      }

      r = ((real_T)(b_u[0] >> 5U) * 6.7108864E+7 + (real_T)(b_u[1] >> 6U)) *
        1.1102230246251565E-16;
      if (r == 0.0) {
        boolean_T b_isvalid;
        if ((c_state[624] >= 1U) && (c_state[624] < 625U)) {
          boolean_T exitg2;
          b_isvalid = false;
          i = 0;
          exitg2 = false;
          while ((!exitg2) && (i + 1 < 625)) {
            if (c_state[i] == 0U) {
              i++;
            } else {
              b_isvalid = true;
              exitg2 = true;
            }
          }
        } else {
          b_isvalid = false;
        }

        if (!b_isvalid) {
          mti = 5489U;
          c_state[0] = 5489U;
          for (i = 0; i < 623; i++) {
            mti = ((mti >> 30U ^ mti) * 1812433253U + i) + 1U;
            c_state[i + 1] = mti;
          }

          c_state[624] = 624U;
        }
      } else {
        exitg1 = 1;
      }
    } while (exitg1 == 0);

    memcpy(&EXP8_DW.state_bh[0], &c_state[0], 625U * sizeof(uint32_T));
  }

  return r;
}

real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    int32_T u0_0;
    int32_T u1_0;
    if (u0 > 0.0) {
      u0_0 = 1;
    } else {
      u0_0 = -1;
    }

    if (u1 > 0.0) {
      u1_0 = 1;
    } else {
      u1_0 = -1;
    }

    y = atan2(u0_0, u1_0);
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

/* Model step function */
void EXP8_step(void)
{
  /* local block i/o variables */
  real_T rtb_MultiportSwitch[2];
  real_T rtb_MultiportSwitch_h[2];
  real_T rtb_MultiportSwitch_n[2];
  real_T rtb_MultiportSwitch_p[2];
  real_T rtb_MultiportSwitch_k[2];
  real_T rtb_MultiportSwitch_o[2];
  real_T rtb_MultiportSwitch_h0[2];
  real_T rtb_MultiportSwitch_f[2];
  real_T rtb_Abs;
  real_T rtb_Abs_k;
  real_T rtb_Abs_e;
  real_T rtb_Abs_c;
  boolean_T rtb_DataTypeConversion2;
  boolean_T rtb_UnitDelay;
  boolean_T rtb_DataTypeConversion2_c;
  boolean_T rtb_UnitDelay_j;
  boolean_T rtb_DataTypeConversion2_h;
  boolean_T rtb_UnitDelay_p;
  boolean_T rtb_UnitDelay_i;
  boolean_T rtb_DataTypeConversion2_ce;
  boolean_T rtb_UnitDelay_a;
  boolean_T rtb_DataTypeConversion2_o;
  boolean_T rtb_UnitDelay_k;
  boolean_T rtb_DataTypeConversion2_a;
  boolean_T rtb_UnitDelay_b;
  boolean_T rtb_UnitDelay_l;
  real_T rtb_Gain1;
  real_T rtb_Gain2;
  real_T rtb_Gain1_j;
  real_T rtb_Gain2_h;
  real_T rtb_Gain1_p;
  real_T rtb_Gain2_o;
  real_T rtb_Gain1_f;
  real_T rtb_Gain2_j;
  real_T rtb_TSamp;
  real_T rtb_Gain;
  real_T rtb_Gain2_c;
  real_T rtb_TSamp_d;
  real_T rtb_Gain_p;
  real_T rtb_Gain2_ho;
  real_T rtb_TSamp_c;
  real_T rtb_Gain_j;
  real_T rtb_Gain2_i;
  real_T rtb_TSamp_f;
  real_T rtb_Gain_n;
  real_T rtb_Gain2_k;
  real_T rtb_DiscreteTimeIntegrator1_e;
  real_T rtb_DiscreteTimeIntegrator1_j;
  boolean_T rtb_NOT;
  boolean_T rtb_NOT_g;
  if (rtmIsMajorTimeStep(EXP8_M)) {
    /* set solver stop time */
    if (!(EXP8_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&EXP8_M->solverInfo, ((EXP8_M->Timing.clockTickH0 +
        1) * EXP8_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&EXP8_M->solverInfo, ((EXP8_M->Timing.clockTick0 + 1)
        * EXP8_M->Timing.stepSize0 + EXP8_M->Timing.clockTickH0 *
        EXP8_M->Timing.stepSize0 * 4294967296.0));
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(EXP8_M)) {
    EXP8_M->Timing.t[0] = rtsiGetT(&EXP8_M->solverInfo);
  }

  {
    NeslSimulationData *simulationData;
    NeuDiagnosticManager *diagnosticManager;
    NeuDiagnosticTree *diagnosticTree;
    NeuDiagnosticTree *diagnosticTree_0;
    PmRealVector inputs;
    PmRealVector inputs_0;
    PmRealVector inputs_1;
    PmRealVector inputs_2;
    PmRealVector outputs;
    PmRealVector outputs_0;
    PmRealVector outputs_1;
    PmRealVector outputs_2;
    PmRealVector states;
    PmRealVector states_0;
    PmRealVector states_1;
    PmRealVector states_2;
    const Simulator *simulator;
    real_T tmp_1[117];
    real_T tmp[24];
    real_T rtb_GAIN;
    real_T rtb_ZeroOrderHold3_idx_0;
    real_T rtb_ZeroOrderHold3_idx_1;
    real_T time;
    real_T time_0;
    int32_T i;
    int_T tmp_2[8];
    int_T tmp_0[7];
    boolean_T rtb_LogicalOperator1;
    boolean_T rtb_LogicalOperator1_bd;
    boolean_T rtb_LogicalOperator1_e;
    boolean_T rtb_LogicalOperator1_n;
    ZCEventType zcEvent;
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[3] == 0) {
      /* DiscretePulseGenerator: '<S11>/BASE CLOCK T' */
      EXP8_B.BASECLOCKT = (EXP8_DW.clockTickCounter < EXP8_P.BASECLOCKT_Duty) &&
        (EXP8_DW.clockTickCounter >= 0) ? EXP8_P.BASECLOCKT_Amp : 0.0;

      /* DiscretePulseGenerator: '<S11>/BASE CLOCK T' */
      if (EXP8_DW.clockTickCounter >= EXP8_P.BASECLOCKT_Period - 1.0) {
        EXP8_DW.clockTickCounter = 0;
      } else {
        EXP8_DW.clockTickCounter++;
      }

      /* Outputs for Triggered SubSystem: '<S205>/Drop Channel' incorporates:
       *  TriggerPort: '<S206>/Trigger'
       */
      if (rtmIsMajorTimeStep(EXP8_M)) {
        zcEvent = rt_ZCFcn(ANY_ZERO_CROSSING,&EXP8_PrevZCX.DropChannel_Trig_ZCE,
                           (EXP8_B.BASECLOCKT));
        if (zcEvent != NO_ZCEVENT) {
          /* MATLABSystem: '<S206>/Bernoulli Binary Generator' */
          EXP8_B.BernoulliBinaryGenerator = (EXP8_rand_b() > 0.6);

          /* MATLAB Function: '<S206>/MATLAB Function' */
          EXP8_MATLABFunction(EXP8_B.BernoulliBinaryGenerator,
                              &EXP8_B.sf_MATLABFunction_ap,
                              &EXP8_DW.sf_MATLABFunction_ap);
        }
      }

      /* End of Outputs for SubSystem: '<S205>/Drop Channel' */
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      /* DataTypeConversion: '<S38>/Data Type Conversion2' */
      rtb_DataTypeConversion2 = (EXP8_B.sf_MATLABFunction_ap.TRIG != 0.0);

      /* UnitDelay: '<S38>/Unit Delay' */
      rtb_UnitDelay = EXP8_DW.UnitDelay_DSTATE;

      /* MultiPortSwitch: '<S38>/Multiport Switch' incorporates:
       *  Constant: '<S38>/Constant1'
       */
      switch ((int32_T)EXP8_P.EdgeDetector6_model) {
       case 1:
        /* MultiPortSwitch: '<S38>/Multiport Switch' incorporates:
         *  Constant: '<S38>/pos. edge'
         */
        rtb_MultiportSwitch[0] = EXP8_P.posedge_Value_c[0];
        rtb_MultiportSwitch[1] = EXP8_P.posedge_Value_c[1];
        break;

       case 2:
        /* MultiPortSwitch: '<S38>/Multiport Switch' incorporates:
         *  Constant: '<S38>/neg. edge'
         */
        rtb_MultiportSwitch[0] = EXP8_P.negedge_Value_dj[0];
        rtb_MultiportSwitch[1] = EXP8_P.negedge_Value_dj[1];
        break;

       default:
        /* MultiPortSwitch: '<S38>/Multiport Switch' incorporates:
         *  Constant: '<S38>/either edge'
         */
        rtb_MultiportSwitch[0] = EXP8_P.eitheredge_Value_b[0];
        rtb_MultiportSwitch[1] = EXP8_P.eitheredge_Value_b[1];
        break;
      }

      /* End of MultiPortSwitch: '<S38>/Multiport Switch' */

      /* Outputs for Enabled SubSystem: '<S38>/POSITIVE Edge' */
      EXP8_POSITIVEEdge(rtb_MultiportSwitch[0], rtb_DataTypeConversion2,
                        rtb_UnitDelay, &EXP8_B.POSITIVEEdge_d);

      /* End of Outputs for SubSystem: '<S38>/POSITIVE Edge' */

      /* Outputs for Enabled SubSystem: '<S38>/NEGATIVE Edge' */
      EXP8_NEGATIVEEdge(rtb_MultiportSwitch[1], rtb_DataTypeConversion2,
                        rtb_UnitDelay, &EXP8_B.NEGATIVEEdge_dn);

      /* End of Outputs for SubSystem: '<S38>/NEGATIVE Edge' */

      /* Logic: '<S38>/Logical Operator1' */
      rtb_LogicalOperator1 = (EXP8_B.POSITIVEEdge_d.RelationalOperator1 ||
        EXP8_B.NEGATIVEEdge_dn.RelationalOperator1);
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[3] == 0) {
      /* Outputs for Triggered SubSystem: '<S18>/Drop Channel' incorporates:
       *  TriggerPort: '<S19>/Trigger'
       */
      if (rtmIsMajorTimeStep(EXP8_M)) {
        zcEvent = rt_ZCFcn(ANY_ZERO_CROSSING,
                           &EXP8_PrevZCX.DropChannel_Trig_ZCE_b,
                           (EXP8_B.sf_MATLABFunction_ap.TRIG));
        if (zcEvent != NO_ZCEVENT) {
          /* MATLABSystem: '<S19>/Bernoulli Binary Generator' */
          EXP8_B.BernoulliBinaryGenerator_b = (EXP8_rand() > 0.6);

          /* MATLAB Function: '<S19>/MATLAB Function' */
          EXP8_MATLABFunction(EXP8_B.BernoulliBinaryGenerator_b,
                              &EXP8_B.sf_MATLABFunction_a,
                              &EXP8_DW.sf_MATLABFunction_a);
        }
      }

      /* End of Outputs for SubSystem: '<S18>/Drop Channel' */
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      /* DataTypeConversion: '<S41>/Data Type Conversion2' */
      rtb_DataTypeConversion2_c = (EXP8_B.sf_MATLABFunction_a.TRIG != 0.0);

      /* UnitDelay: '<S41>/Unit Delay' */
      rtb_UnitDelay_j = EXP8_DW.UnitDelay_DSTATE_a;

      /* MultiPortSwitch: '<S41>/Multiport Switch' incorporates:
       *  Constant: '<S41>/Constant1'
       */
      switch ((int32_T)EXP8_P.EdgeDetector7_model) {
       case 1:
        /* MultiPortSwitch: '<S41>/Multiport Switch' incorporates:
         *  Constant: '<S41>/pos. edge'
         */
        rtb_MultiportSwitch_h[0] = EXP8_P.posedge_Value_j[0];
        rtb_MultiportSwitch_h[1] = EXP8_P.posedge_Value_j[1];
        break;

       case 2:
        /* MultiPortSwitch: '<S41>/Multiport Switch' incorporates:
         *  Constant: '<S41>/neg. edge'
         */
        rtb_MultiportSwitch_h[0] = EXP8_P.negedge_Value_o[0];
        rtb_MultiportSwitch_h[1] = EXP8_P.negedge_Value_o[1];
        break;

       default:
        /* MultiPortSwitch: '<S41>/Multiport Switch' incorporates:
         *  Constant: '<S41>/either edge'
         */
        rtb_MultiportSwitch_h[0] = EXP8_P.eitheredge_Value_l[0];
        rtb_MultiportSwitch_h[1] = EXP8_P.eitheredge_Value_l[1];
        break;
      }

      /* End of MultiPortSwitch: '<S41>/Multiport Switch' */

      /* Outputs for Enabled SubSystem: '<S41>/POSITIVE Edge' */
      EXP8_POSITIVEEdge(rtb_MultiportSwitch_h[0], rtb_DataTypeConversion2_c,
                        rtb_UnitDelay_j, &EXP8_B.POSITIVEEdge_hs);

      /* End of Outputs for SubSystem: '<S41>/POSITIVE Edge' */

      /* Outputs for Enabled SubSystem: '<S41>/NEGATIVE Edge' */
      EXP8_NEGATIVEEdge(rtb_MultiportSwitch_h[1], rtb_DataTypeConversion2_c,
                        rtb_UnitDelay_j, &EXP8_B.NEGATIVEEdge_o5);

      /* End of Outputs for SubSystem: '<S41>/NEGATIVE Edge' */

      /* Logic: '<S41>/Logical Operator1' */
      rtb_LogicalOperator1_e = (EXP8_B.POSITIVEEdge_hs.RelationalOperator1 ||
        EXP8_B.NEGATIVEEdge_o5.RelationalOperator1);
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[3] == 0) {
      /* Logic: '<S18>/NOT' */
      rtb_NOT = !(EXP8_B.BernoulliBinaryGenerator_b != 0.0);

      /* MATLAB Function: '<S18>/MATLAB Function' */
      EXP8_MATLABFunction_b(rtb_NOT, &EXP8_B.sf_MATLABFunction,
                            &EXP8_DW.sf_MATLABFunction);
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      /* DataTypeConversion: '<S44>/Data Type Conversion2' */
      rtb_DataTypeConversion2_h = (EXP8_B.sf_MATLABFunction.TRIG != 0.0);

      /* UnitDelay: '<S44>/Unit Delay' */
      rtb_UnitDelay_p = EXP8_DW.UnitDelay_DSTATE_h;

      /* MultiPortSwitch: '<S44>/Multiport Switch' incorporates:
       *  Constant: '<S44>/Constant1'
       */
      switch ((int32_T)EXP8_P.EdgeDetector8_model) {
       case 1:
        /* MultiPortSwitch: '<S44>/Multiport Switch' incorporates:
         *  Constant: '<S44>/pos. edge'
         */
        rtb_MultiportSwitch_n[0] = EXP8_P.posedge_Value_l[0];
        rtb_MultiportSwitch_n[1] = EXP8_P.posedge_Value_l[1];
        break;

       case 2:
        /* MultiPortSwitch: '<S44>/Multiport Switch' incorporates:
         *  Constant: '<S44>/neg. edge'
         */
        rtb_MultiportSwitch_n[0] = EXP8_P.negedge_Value_ox[0];
        rtb_MultiportSwitch_n[1] = EXP8_P.negedge_Value_ox[1];
        break;

       default:
        /* MultiPortSwitch: '<S44>/Multiport Switch' incorporates:
         *  Constant: '<S44>/either edge'
         */
        rtb_MultiportSwitch_n[0] = EXP8_P.eitheredge_Value_hy[0];
        rtb_MultiportSwitch_n[1] = EXP8_P.eitheredge_Value_hy[1];
        break;
      }

      /* End of MultiPortSwitch: '<S44>/Multiport Switch' */

      /* Outputs for Enabled SubSystem: '<S44>/POSITIVE Edge' */
      EXP8_POSITIVEEdge(rtb_MultiportSwitch_n[0], rtb_DataTypeConversion2_h,
                        rtb_UnitDelay_p, &EXP8_B.POSITIVEEdge_k);

      /* End of Outputs for SubSystem: '<S44>/POSITIVE Edge' */

      /* Outputs for Enabled SubSystem: '<S44>/NEGATIVE Edge' */
      EXP8_NEGATIVEEdge(rtb_MultiportSwitch_n[1], rtb_DataTypeConversion2_h,
                        rtb_UnitDelay_p, &EXP8_B.NEGATIVEEdge_dv);

      /* End of Outputs for SubSystem: '<S44>/NEGATIVE Edge' */

      /* Logic: '<S44>/Logical Operator1' */
      rtb_LogicalOperator1_bd = (EXP8_B.POSITIVEEdge_k.RelationalOperator1 ||
        EXP8_B.NEGATIVEEdge_dv.RelationalOperator1);

      /* UnitDelay: '<S35>/Unit Delay' */
      rtb_UnitDelay_i = EXP8_DW.UnitDelay_DSTATE_i;

      /* MultiPortSwitch: '<S35>/Multiport Switch' incorporates:
       *  Constant: '<S35>/Constant1'
       */
      switch ((int32_T)EXP8_P.EdgeDetector5_model) {
       case 1:
        /* MultiPortSwitch: '<S35>/Multiport Switch' incorporates:
         *  Constant: '<S35>/pos. edge'
         */
        rtb_MultiportSwitch_p[0] = EXP8_P.posedge_Value_g[0];
        rtb_MultiportSwitch_p[1] = EXP8_P.posedge_Value_g[1];
        break;

       case 2:
        /* MultiPortSwitch: '<S35>/Multiport Switch' incorporates:
         *  Constant: '<S35>/neg. edge'
         */
        rtb_MultiportSwitch_p[0] = EXP8_P.negedge_Value_i5[0];
        rtb_MultiportSwitch_p[1] = EXP8_P.negedge_Value_i5[1];
        break;

       default:
        /* MultiPortSwitch: '<S35>/Multiport Switch' incorporates:
         *  Constant: '<S35>/either edge'
         */
        rtb_MultiportSwitch_p[0] = EXP8_P.eitheredge_Value_a[0];
        rtb_MultiportSwitch_p[1] = EXP8_P.eitheredge_Value_a[1];
        break;
      }

      /* End of MultiPortSwitch: '<S35>/Multiport Switch' */

      /* Outputs for Enabled SubSystem: '<S35>/POSITIVE Edge' */
      EXP8_POSITIVEEdge(rtb_MultiportSwitch_p[0], false, rtb_UnitDelay_i,
                        &EXP8_B.POSITIVEEdge_h);

      /* End of Outputs for SubSystem: '<S35>/POSITIVE Edge' */

      /* Outputs for Enabled SubSystem: '<S35>/NEGATIVE Edge' */
      EXP8_NEGATIVEEdge(rtb_MultiportSwitch_p[1], false, rtb_UnitDelay_i,
                        &EXP8_B.NEGATIVEEdge_h);

      /* End of Outputs for SubSystem: '<S35>/NEGATIVE Edge' */

      /* Logic: '<S35>/Logical Operator1' */
      rtb_LogicalOperator1_n = (EXP8_B.POSITIVEEdge_h.RelationalOperator1 ||
        EXP8_B.NEGATIVEEdge_h.RelationalOperator1);

      /* DataTypeConversion: '<S26>/Data Type Conversion2' */
      rtb_DataTypeConversion2_ce = (EXP8_B.BASECLOCKT != 0.0);

      /* UnitDelay: '<S26>/Unit Delay' */
      rtb_UnitDelay_a = EXP8_DW.UnitDelay_DSTATE_o;

      /* MultiPortSwitch: '<S26>/Multiport Switch' incorporates:
       *  Constant: '<S26>/Constant1'
       */
      switch ((int32_T)EXP8_P.EdgeDetector2_model) {
       case 1:
        /* MultiPortSwitch: '<S26>/Multiport Switch' incorporates:
         *  Constant: '<S26>/pos. edge'
         */
        rtb_MultiportSwitch_k[0] = EXP8_P.posedge_Value_b[0];
        rtb_MultiportSwitch_k[1] = EXP8_P.posedge_Value_b[1];
        break;

       case 2:
        /* MultiPortSwitch: '<S26>/Multiport Switch' incorporates:
         *  Constant: '<S26>/neg. edge'
         */
        rtb_MultiportSwitch_k[0] = EXP8_P.negedge_Value_m[0];
        rtb_MultiportSwitch_k[1] = EXP8_P.negedge_Value_m[1];
        break;

       default:
        /* MultiPortSwitch: '<S26>/Multiport Switch' incorporates:
         *  Constant: '<S26>/either edge'
         */
        rtb_MultiportSwitch_k[0] = EXP8_P.eitheredge_Value_o[0];
        rtb_MultiportSwitch_k[1] = EXP8_P.eitheredge_Value_o[1];
        break;
      }

      /* End of MultiPortSwitch: '<S26>/Multiport Switch' */

      /* Outputs for Enabled SubSystem: '<S26>/POSITIVE Edge' */
      EXP8_POSITIVEEdge(rtb_MultiportSwitch_k[0], rtb_DataTypeConversion2_ce,
                        rtb_UnitDelay_a, &EXP8_B.POSITIVEEdge_p);

      /* End of Outputs for SubSystem: '<S26>/POSITIVE Edge' */

      /* Outputs for Enabled SubSystem: '<S26>/NEGATIVE Edge' */
      EXP8_NEGATIVEEdge(rtb_MultiportSwitch_k[1], rtb_DataTypeConversion2_ce,
                        rtb_UnitDelay_a, &EXP8_B.NEGATIVEEdge_o);

      /* End of Outputs for SubSystem: '<S26>/NEGATIVE Edge' */

      /* Logic: '<S26>/Logical Operator1' */
      rtb_LogicalOperator1_n = (EXP8_B.POSITIVEEdge_p.RelationalOperator1 ||
        EXP8_B.NEGATIVEEdge_o.RelationalOperator1);

      /* DataTypeConversion: '<S29>/Data Type Conversion2' */
      rtb_DataTypeConversion2_o = (EXP8_B.sf_MATLABFunction_ap.TRIG != 0.0);

      /* UnitDelay: '<S29>/Unit Delay' */
      rtb_UnitDelay_k = EXP8_DW.UnitDelay_DSTATE_p;

      /* MultiPortSwitch: '<S29>/Multiport Switch' incorporates:
       *  Constant: '<S29>/Constant1'
       */
      switch ((int32_T)EXP8_P.EdgeDetector3_model) {
       case 1:
        /* MultiPortSwitch: '<S29>/Multiport Switch' incorporates:
         *  Constant: '<S29>/pos. edge'
         */
        rtb_MultiportSwitch_o[0] = EXP8_P.posedge_Value_a[0];
        rtb_MultiportSwitch_o[1] = EXP8_P.posedge_Value_a[1];
        break;

       case 2:
        /* MultiPortSwitch: '<S29>/Multiport Switch' incorporates:
         *  Constant: '<S29>/neg. edge'
         */
        rtb_MultiportSwitch_o[0] = EXP8_P.negedge_Value_d[0];
        rtb_MultiportSwitch_o[1] = EXP8_P.negedge_Value_d[1];
        break;

       default:
        /* MultiPortSwitch: '<S29>/Multiport Switch' incorporates:
         *  Constant: '<S29>/either edge'
         */
        rtb_MultiportSwitch_o[0] = EXP8_P.eitheredge_Value_j[0];
        rtb_MultiportSwitch_o[1] = EXP8_P.eitheredge_Value_j[1];
        break;
      }

      /* End of MultiPortSwitch: '<S29>/Multiport Switch' */

      /* Outputs for Enabled SubSystem: '<S29>/POSITIVE Edge' */
      EXP8_POSITIVEEdge(rtb_MultiportSwitch_o[0], rtb_DataTypeConversion2_o,
                        rtb_UnitDelay_k, &EXP8_B.POSITIVEEdge_o);

      /* End of Outputs for SubSystem: '<S29>/POSITIVE Edge' */

      /* Outputs for Enabled SubSystem: '<S29>/NEGATIVE Edge' */
      EXP8_NEGATIVEEdge(rtb_MultiportSwitch_o[1], rtb_DataTypeConversion2_o,
                        rtb_UnitDelay_k, &EXP8_B.NEGATIVEEdge_d);

      /* End of Outputs for SubSystem: '<S29>/NEGATIVE Edge' */

      /* Logic: '<S29>/Logical Operator1' */
      rtb_LogicalOperator1_bd = (EXP8_B.POSITIVEEdge_o.RelationalOperator1 ||
        EXP8_B.NEGATIVEEdge_d.RelationalOperator1);
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[3] == 0) {
      /* Logic: '<S205>/NOT' */
      rtb_NOT_g = !(EXP8_B.BernoulliBinaryGenerator != 0.0);

      /* MATLAB Function: '<S205>/MATLAB Function' */
      EXP8_MATLABFunction_b(rtb_NOT_g, &EXP8_B.sf_MATLABFunction_f,
                            &EXP8_DW.sf_MATLABFunction_f);
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      /* DataTypeConversion: '<S32>/Data Type Conversion2' */
      rtb_DataTypeConversion2_a = (EXP8_B.sf_MATLABFunction_f.TRIG != 0.0);

      /* UnitDelay: '<S32>/Unit Delay' */
      rtb_UnitDelay_b = EXP8_DW.UnitDelay_DSTATE_c;

      /* MultiPortSwitch: '<S32>/Multiport Switch' incorporates:
       *  Constant: '<S32>/Constant1'
       */
      switch ((int32_T)EXP8_P.EdgeDetector4_model) {
       case 1:
        /* MultiPortSwitch: '<S32>/Multiport Switch' incorporates:
         *  Constant: '<S32>/pos. edge'
         */
        rtb_MultiportSwitch_h0[0] = EXP8_P.posedge_Value_bw[0];
        rtb_MultiportSwitch_h0[1] = EXP8_P.posedge_Value_bw[1];
        break;

       case 2:
        /* MultiPortSwitch: '<S32>/Multiport Switch' incorporates:
         *  Constant: '<S32>/neg. edge'
         */
        rtb_MultiportSwitch_h0[0] = EXP8_P.negedge_Value_i[0];
        rtb_MultiportSwitch_h0[1] = EXP8_P.negedge_Value_i[1];
        break;

       default:
        /* MultiPortSwitch: '<S32>/Multiport Switch' incorporates:
         *  Constant: '<S32>/either edge'
         */
        rtb_MultiportSwitch_h0[0] = EXP8_P.eitheredge_Value_h[0];
        rtb_MultiportSwitch_h0[1] = EXP8_P.eitheredge_Value_h[1];
        break;
      }

      /* End of MultiPortSwitch: '<S32>/Multiport Switch' */

      /* Outputs for Enabled SubSystem: '<S32>/POSITIVE Edge' */
      EXP8_POSITIVEEdge(rtb_MultiportSwitch_h0[0], rtb_DataTypeConversion2_a,
                        rtb_UnitDelay_b, &EXP8_B.POSITIVEEdge_ou);

      /* End of Outputs for SubSystem: '<S32>/POSITIVE Edge' */

      /* Outputs for Enabled SubSystem: '<S32>/NEGATIVE Edge' */
      EXP8_NEGATIVEEdge(rtb_MultiportSwitch_h0[1], rtb_DataTypeConversion2_a,
                        rtb_UnitDelay_b, &EXP8_B.NEGATIVEEdge_c);

      /* End of Outputs for SubSystem: '<S32>/NEGATIVE Edge' */

      /* Logic: '<S32>/Logical Operator1' */
      rtb_LogicalOperator1_e = (EXP8_B.POSITIVEEdge_ou.RelationalOperator1 ||
        EXP8_B.NEGATIVEEdge_c.RelationalOperator1);

      /* UnitDelay: '<S23>/Unit Delay' */
      rtb_UnitDelay_l = EXP8_DW.UnitDelay_DSTATE_d;

      /* MultiPortSwitch: '<S23>/Multiport Switch' incorporates:
       *  Constant: '<S23>/Constant1'
       */
      switch ((int32_T)EXP8_P.EdgeDetector1_model) {
       case 1:
        /* MultiPortSwitch: '<S23>/Multiport Switch' incorporates:
         *  Constant: '<S23>/pos. edge'
         */
        rtb_MultiportSwitch_f[0] = EXP8_P.posedge_Value[0];
        rtb_MultiportSwitch_f[1] = EXP8_P.posedge_Value[1];
        break;

       case 2:
        /* MultiPortSwitch: '<S23>/Multiport Switch' incorporates:
         *  Constant: '<S23>/neg. edge'
         */
        rtb_MultiportSwitch_f[0] = EXP8_P.negedge_Value[0];
        rtb_MultiportSwitch_f[1] = EXP8_P.negedge_Value[1];
        break;

       default:
        /* MultiPortSwitch: '<S23>/Multiport Switch' incorporates:
         *  Constant: '<S23>/either edge'
         */
        rtb_MultiportSwitch_f[0] = EXP8_P.eitheredge_Value[0];
        rtb_MultiportSwitch_f[1] = EXP8_P.eitheredge_Value[1];
        break;
      }

      /* End of MultiPortSwitch: '<S23>/Multiport Switch' */

      /* Outputs for Enabled SubSystem: '<S23>/POSITIVE Edge' */
      EXP8_POSITIVEEdge(rtb_MultiportSwitch_f[0], false, rtb_UnitDelay_l,
                        &EXP8_B.POSITIVEEdge);

      /* End of Outputs for SubSystem: '<S23>/POSITIVE Edge' */

      /* Outputs for Enabled SubSystem: '<S23>/NEGATIVE Edge' */
      EXP8_NEGATIVEEdge(rtb_MultiportSwitch_f[1], false, rtb_UnitDelay_l,
                        &EXP8_B.NEGATIVEEdge);

      /* End of Outputs for SubSystem: '<S23>/NEGATIVE Edge' */

      /* Logic: '<S23>/Logical Operator1' */
      rtb_LogicalOperator1 = (EXP8_B.POSITIVEEdge.RelationalOperator1 ||
        EXP8_B.NEGATIVEEdge.RelationalOperator1);
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[3] == 0) {
      /* Outputs for Triggered SubSystem: '<S13>/Subsystem' */
      EXP8_Subsystem(EXP8_M, EXP8_B.sf_MATLABFunction_ap.TRIG, &EXP8_B.Subsystem,
                     &EXP8_P.Subsystem, &EXP8_PrevZCX.Subsystem);

      /* End of Outputs for SubSystem: '<S13>/Subsystem' */

      /* Outputs for Triggered SubSystem: '<S11>/Subsystem' */
      EXP8_Subsystem(EXP8_M, EXP8_B.BASECLOCKT, &EXP8_B.Subsystem_b,
                     &EXP8_P.Subsystem_b, &EXP8_PrevZCX.Subsystem_b);

      /* End of Outputs for SubSystem: '<S11>/Subsystem' */
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      /* Gain: '<S54>/Gain' */
      EXP8_B.Gain = EXP8_P.Gain_Gain * 0.0;
    }

    /* SimscapeInputBlock: '<S204>/INPUT_9_1_1' */
    if (rtmIsMajorTimeStep(EXP8_M)) {
      EXP8_DW.INPUT_9_1_1_Discrete = EXP8_B.Gain;
    }

    if (EXP8_DW.INPUT_9_1_1_FirstOutput == 0.0) {
      EXP8_DW.INPUT_9_1_1_FirstOutput = 1.0;
      EXP8_X.EXP8PLANTANexusTrajectory_Plot_[0] = EXP8_DW.INPUT_9_1_1_Discrete;
      EXP8_X.EXP8PLANTANexusTrajectory_Plot_[1] = 0.0;
    }

    EXP8_B.INPUT_9_1_1[0] = EXP8_X.EXP8PLANTANexusTrajectory_Plot_[0];
    EXP8_B.INPUT_9_1_1[1] = EXP8_X.EXP8PLANTANexusTrajectory_Plot_[1];
    EXP8_B.INPUT_9_1_1[2] = ((EXP8_DW.INPUT_9_1_1_Discrete -
      EXP8_X.EXP8PLANTANexusTrajectory_Plot_[0]) * 100.0 - 2.0 *
      EXP8_X.EXP8PLANTANexusTrajectory_Plot_[1]) * 100.0;
    EXP8_B.INPUT_9_1_1[3] = 0.0;

    /* End of SimscapeInputBlock: '<S204>/INPUT_9_1_1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      /* Gain: '<S54>/Gain1' */
      EXP8_B.Gain1 = EXP8_P.Gain1_Gain * 0.0;
    }

    /* SimscapeInputBlock: '<S204>/INPUT_10_1_1' */
    if (rtmIsMajorTimeStep(EXP8_M)) {
      EXP8_DW.INPUT_10_1_1_Discrete = EXP8_B.Gain1;
    }

    if (EXP8_DW.INPUT_10_1_1_FirstOutput == 0.0) {
      EXP8_DW.INPUT_10_1_1_FirstOutput = 1.0;
      EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[0] = EXP8_DW.INPUT_10_1_1_Discrete;
      EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[1] = 0.0;
    }

    EXP8_B.INPUT_10_1_1[0] = EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[0];
    EXP8_B.INPUT_10_1_1[1] = EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[1];
    EXP8_B.INPUT_10_1_1[2] = ((EXP8_DW.INPUT_10_1_1_Discrete -
      EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[0]) * 100.0 - 2.0 *
      EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[1]) * 100.0;
    EXP8_B.INPUT_10_1_1[3] = 0.0;

    /* End of SimscapeInputBlock: '<S204>/INPUT_10_1_1' */

    /* SimscapeExecutionBlock: '<S204>/STATE_1' incorporates:
     *  SimscapeExecutionBlock: '<S204>/OUTPUT_1_0'
     */
    simulationData = (NeslSimulationData *)EXP8_DW.STATE_1_SimData;
    rtb_GAIN = EXP8_M->Timing.t[0];
    time = rtb_GAIN;
    simulationData->mData->mTime.mN = 1;
    simulationData->mData->mTime.mX = &time;
    simulationData->mData->mContStates.mN = 93;
    simulationData->mData->mContStates.mX =
      &EXP8_X.EXP8PLANTANexusx6_DOF_JointPxp[0];
    simulationData->mData->mDiscStates.mN = 0;
    simulationData->mData->mDiscStates.mX = &EXP8_DW.STATE_1_Discrete;
    simulationData->mData->mModeVector.mN = 0;
    simulationData->mData->mModeVector.mX = &EXP8_DW.STATE_1_Modes;
    rtb_LogicalOperator1 = false;
    simulationData->mData->mFoundZcEvents = rtb_LogicalOperator1;
    rtb_LogicalOperator1 = rtmIsMajorTimeStep(EXP8_M);
    simulationData->mData->mIsMajorTimeStep = rtb_LogicalOperator1;
    rtb_LogicalOperator1_e = false;
    simulationData->mData->mIsSolverAssertCheck = rtb_LogicalOperator1_e;
    simulationData->mData->mIsSolverCheckingCIC = false;
    rtb_LogicalOperator1_e = rtsiIsSolverComputingJacobian(&EXP8_M->solverInfo);
    simulationData->mData->mIsComputingJacobian = rtb_LogicalOperator1_e;
    simulationData->mData->mIsEvaluatingF0 = false;
    simulationData->mData->mIsSolverRequestingReset = false;
    simulationData->mData->mIsOkayToUpdateMode = rtb_LogicalOperator1;
    tmp_0[0] = 0;
    tmp[0] = EXP8_B.INTERNAL_1_1_1[0];
    tmp[1] = EXP8_B.INTERNAL_1_1_1[1];
    tmp[2] = EXP8_B.INTERNAL_1_1_1[2];
    tmp[3] = EXP8_B.INTERNAL_1_1_1[3];
    tmp_0[1] = 4;
    tmp[4] = EXP8_B.INTERNAL_2_1_1[0];
    tmp[5] = EXP8_B.INTERNAL_2_1_1[1];
    tmp[6] = EXP8_B.INTERNAL_2_1_1[2];
    tmp[7] = EXP8_B.INTERNAL_2_1_1[3];
    tmp_0[2] = 8;
    tmp[8] = EXP8_B.INTERNAL_3_1_1[0];
    tmp[9] = EXP8_B.INTERNAL_3_1_1[1];
    tmp[10] = EXP8_B.INTERNAL_3_1_1[2];
    tmp[11] = EXP8_B.INTERNAL_3_1_1[3];
    tmp_0[3] = 12;
    tmp[12] = EXP8_B.INTERNAL_4_1_1[0];
    tmp[13] = EXP8_B.INTERNAL_4_1_1[1];
    tmp[14] = EXP8_B.INTERNAL_4_1_1[2];
    tmp[15] = EXP8_B.INTERNAL_4_1_1[3];
    tmp_0[4] = 16;
    tmp[16] = EXP8_B.INPUT_9_1_1[0];
    tmp[17] = EXP8_B.INPUT_9_1_1[1];
    tmp[18] = EXP8_B.INPUT_9_1_1[2];
    tmp[19] = EXP8_B.INPUT_9_1_1[3];
    tmp_0[5] = 20;
    tmp[20] = EXP8_B.INPUT_10_1_1[0];
    tmp[21] = EXP8_B.INPUT_10_1_1[1];
    tmp[22] = EXP8_B.INPUT_10_1_1[2];
    tmp[23] = EXP8_B.INPUT_10_1_1[3];
    tmp_0[6] = 24;
    simulationData->mData->mInputValues.mN = 24;
    simulationData->mData->mInputValues.mX = &tmp[0];
    simulationData->mData->mInputOffsets.mN = 7;
    simulationData->mData->mInputOffsets.mX = &tmp_0[0];
    simulationData->mData->mOutputs.mN = 93;
    simulationData->mData->mOutputs.mX = &EXP8_B.STATE_1[0];
    simulationData->mData->mSampleHits.mN = 0;
    simulationData->mData->mSampleHits.mX = NULL;
    simulationData->mData->mIsFundamentalSampleHit = false;
    simulationData->mData->mTolerances.mN = 0;
    simulationData->mData->mTolerances.mX = NULL;
    simulationData->mData->mCstateHasChanged = false;
    diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.STATE_1_DiagMgr;
    diagnosticTree = neu_diagnostic_manager_get_initial_tree(diagnosticManager);
    i = ne_simulator_method((NeslSimulator *)EXP8_DW.STATE_1_Simulator,
      NESL_SIM_OUTPUTS, simulationData, diagnosticManager);
    if (i != 0) {
      rtb_LogicalOperator1_e = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
      if (rtb_LogicalOperator1_e) {
        char *msg;
        msg = rtw_diagnostics_msg(diagnosticTree);
        rtmSetErrorStatus(EXP8_M, msg);
      }
    }

    /* End of SimscapeExecutionBlock: '<S204>/STATE_1' */

    /* SimscapeExecutionBlock: '<S204>/OUTPUT_1_0' */
    simulationData = (NeslSimulationData *)EXP8_DW.OUTPUT_1_0_SimData;
    time_0 = rtb_GAIN;
    simulationData->mData->mTime.mN = 1;
    simulationData->mData->mTime.mX = &time_0;
    simulationData->mData->mContStates.mN = 0;
    simulationData->mData->mContStates.mX = NULL;
    simulationData->mData->mDiscStates.mN = 0;
    simulationData->mData->mDiscStates.mX = &EXP8_DW.OUTPUT_1_0_Discrete;
    simulationData->mData->mModeVector.mN = 0;
    simulationData->mData->mModeVector.mX = &EXP8_DW.OUTPUT_1_0_Modes;
    rtb_LogicalOperator1_e = false;
    simulationData->mData->mFoundZcEvents = rtb_LogicalOperator1_e;
    simulationData->mData->mIsMajorTimeStep = rtb_LogicalOperator1;
    rtb_LogicalOperator1_e = false;
    simulationData->mData->mIsSolverAssertCheck = rtb_LogicalOperator1_e;
    simulationData->mData->mIsSolverCheckingCIC = false;
    simulationData->mData->mIsComputingJacobian = false;
    simulationData->mData->mIsEvaluatingF0 = false;
    simulationData->mData->mIsSolverRequestingReset = false;
    simulationData->mData->mIsOkayToUpdateMode = rtb_LogicalOperator1;
    tmp_2[0] = 0;
    tmp_1[0] = EXP8_B.INTERNAL_1_1_1[0];
    tmp_1[1] = EXP8_B.INTERNAL_1_1_1[1];
    tmp_1[2] = EXP8_B.INTERNAL_1_1_1[2];
    tmp_1[3] = EXP8_B.INTERNAL_1_1_1[3];
    tmp_2[1] = 4;
    tmp_1[4] = EXP8_B.INTERNAL_2_1_1[0];
    tmp_1[5] = EXP8_B.INTERNAL_2_1_1[1];
    tmp_1[6] = EXP8_B.INTERNAL_2_1_1[2];
    tmp_1[7] = EXP8_B.INTERNAL_2_1_1[3];
    tmp_2[2] = 8;
    tmp_1[8] = EXP8_B.INTERNAL_3_1_1[0];
    tmp_1[9] = EXP8_B.INTERNAL_3_1_1[1];
    tmp_1[10] = EXP8_B.INTERNAL_3_1_1[2];
    tmp_1[11] = EXP8_B.INTERNAL_3_1_1[3];
    tmp_2[3] = 12;
    tmp_1[12] = EXP8_B.INTERNAL_4_1_1[0];
    tmp_1[13] = EXP8_B.INTERNAL_4_1_1[1];
    tmp_1[14] = EXP8_B.INTERNAL_4_1_1[2];
    tmp_1[15] = EXP8_B.INTERNAL_4_1_1[3];
    tmp_2[4] = 16;
    tmp_1[16] = EXP8_B.INPUT_9_1_1[0];
    tmp_1[17] = EXP8_B.INPUT_9_1_1[1];
    tmp_1[18] = EXP8_B.INPUT_9_1_1[2];
    tmp_1[19] = EXP8_B.INPUT_9_1_1[3];
    tmp_2[5] = 20;
    tmp_1[20] = EXP8_B.INPUT_10_1_1[0];
    tmp_1[21] = EXP8_B.INPUT_10_1_1[1];
    tmp_1[22] = EXP8_B.INPUT_10_1_1[2];
    tmp_1[23] = EXP8_B.INPUT_10_1_1[3];
    tmp_2[6] = 24;
    memcpy(&tmp_1[24], &EXP8_B.STATE_1[0], 93U * sizeof(real_T));
    tmp_2[7] = 117;
    simulationData->mData->mInputValues.mN = 117;
    simulationData->mData->mInputValues.mX = &tmp_1[0];
    simulationData->mData->mInputOffsets.mN = 8;
    simulationData->mData->mInputOffsets.mX = &tmp_2[0];
    simulationData->mData->mOutputs.mN = 21;
    simulationData->mData->mOutputs.mX = &EXP8_B.OUTPUT_1_0[0];
    simulationData->mData->mSampleHits.mN = 0;
    simulationData->mData->mSampleHits.mX = NULL;
    simulationData->mData->mIsFundamentalSampleHit = false;
    simulationData->mData->mTolerances.mN = 0;
    simulationData->mData->mTolerances.mX = NULL;
    simulationData->mData->mCstateHasChanged = false;
    diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.OUTPUT_1_0_DiagMgr;
    diagnosticTree_0 = neu_diagnostic_manager_get_initial_tree(diagnosticManager);
    i = ne_simulator_method((NeslSimulator *)EXP8_DW.OUTPUT_1_0_Simulator,
      NESL_SIM_OUTPUTS, simulationData, diagnosticManager);
    if (i != 0) {
      rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
      if (rtb_LogicalOperator1) {
        char *msg_0;
        msg_0 = rtw_diagnostics_msg(diagnosticTree_0);
        rtmSetErrorStatus(EXP8_M, msg_0);
      }
    }

    /* Gain: '<S108>/GAIN' */
    rtb_GAIN = EXP8_P.GAIN_Gain * EXP8_B.OUTPUT_1_0[0];

    /* UnitConversion: '<S96>/Unit Conversion' */
    /* Unit Conversion - from: deg to: rad
       Expression: output = (0.0174533*input) + (0) */
    EXP8_B.UnitConversion = 0.017453292519943295 * rtb_GAIN;

    /* ZeroOrderHold: '<S87>/Zero-Order Hold1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* ZeroOrderHold: '<S87>/Zero-Order Hold1' */
      EXP8_B.ZeroOrderHold1 = EXP8_B.UnitConversion;

      /* DiscreteIntegrator: '<S120>/Discrete-Time Integrator1' incorporates:
       *  Gain: '<S92>/Gain'
       *  Rounding: '<S92>/Round'
       */
      rtb_DiscreteTimeIntegrator1_e = EXP8_P.Encoder_CPR / 6.2831853071795862 *
        EXP8_B.ZeroOrderHold1;
      rtb_DiscreteTimeIntegrator1_e = trunc(rtb_DiscreteTimeIntegrator1_e);

      /* Gain: '<S92>/Gain1' */
      rtb_Gain1 = 6.2831853071795862 / EXP8_P.Encoder_CPR *
        rtb_DiscreteTimeIntegrator1_e;

      /* Gain: '<S92>/Gain2' incorporates:
       *  Sum: '<S112>/Diff'
       *  UnitDelay: '<S112>/UD'
       */
      rtb_Gain2 = 1.0 / EXP8_P.MOTOR_Period_T * (rtb_Gain1 - EXP8_DW.UD_DSTATE);

      /* DiscreteStateSpace: '<S93>/Internal' */
      {
        EXP8_B.Internal = EXP8_P.Internal_C*EXP8_DW.Internal_DSTATE;
        EXP8_B.Internal += EXP8_P.Internal_D*rtb_Gain2;
      }

      /* ZeroOrderHold: '<S11>/Zero-Order Hold4' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold4' */
        EXP8_B.ZeroOrderHold4 = EXP8_B.Internal;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold4' */
    }

    /* End of ZeroOrderHold: '<S87>/Zero-Order Hold1' */

    /* Gain: '<S134>/GAIN' */
    rtb_GAIN = EXP8_P.GAIN_Gain_k * EXP8_B.OUTPUT_1_0[2];

    /* UnitConversion: '<S122>/Unit Conversion' */
    /* Unit Conversion - from: deg to: rad
       Expression: output = (0.0174533*input) + (0) */
    EXP8_B.UnitConversion_a = 0.017453292519943295 * rtb_GAIN;

    /* ZeroOrderHold: '<S88>/Zero-Order Hold1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* ZeroOrderHold: '<S88>/Zero-Order Hold1' */
      EXP8_B.ZeroOrderHold1_p = EXP8_B.UnitConversion_a;

      /* DiscreteIntegrator: '<S120>/Discrete-Time Integrator1' incorporates:
       *  Gain: '<S118>/Gain'
       *  Rounding: '<S118>/Round'
       */
      rtb_DiscreteTimeIntegrator1_e = EXP8_P.Encoder_CPR_b / 6.2831853071795862 *
        EXP8_B.ZeroOrderHold1_p;
      rtb_DiscreteTimeIntegrator1_e = trunc(rtb_DiscreteTimeIntegrator1_e);

      /* Gain: '<S118>/Gain1' */
      rtb_Gain1_j = 6.2831853071795862 / EXP8_P.Encoder_CPR_b *
        rtb_DiscreteTimeIntegrator1_e;

      /* Gain: '<S118>/Gain2' incorporates:
       *  Sum: '<S138>/Diff'
       *  UnitDelay: '<S138>/UD'
       */
      rtb_Gain2_h = 1.0 / EXP8_P.MOTOR_Period_T * (rtb_Gain1_j -
        EXP8_DW.UD_DSTATE_o);

      /* DiscreteStateSpace: '<S119>/Internal' */
      {
        rtb_DiscreteTimeIntegrator1_e = EXP8_P.Internal_C_o*
          EXP8_DW.Internal_DSTATE_d;
        rtb_DiscreteTimeIntegrator1_e += EXP8_P.Internal_D_m*rtb_Gain2_h;
      }

      /* Gain: '<S88>/Gain1' */
      EXP8_B.Gain1_f = EXP8_P.Gain1_Gain_j * rtb_DiscreteTimeIntegrator1_e;

      /* ZeroOrderHold: '<S11>/Zero-Order Hold5' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold5' */
        EXP8_B.ZeroOrderHold5 = EXP8_B.Gain1_f;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold5' */
    }

    /* End of ZeroOrderHold: '<S88>/Zero-Order Hold1' */

    /* Gain: '<S160>/GAIN' */
    rtb_GAIN = EXP8_P.GAIN_Gain_f * EXP8_B.OUTPUT_1_0[4];

    /* UnitConversion: '<S148>/Unit Conversion' */
    /* Unit Conversion - from: deg to: rad
       Expression: output = (0.0174533*input) + (0) */
    EXP8_B.UnitConversion_i = 0.017453292519943295 * rtb_GAIN;

    /* ZeroOrderHold: '<S89>/Zero-Order Hold1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* ZeroOrderHold: '<S89>/Zero-Order Hold1' */
      EXP8_B.ZeroOrderHold1_f = EXP8_B.UnitConversion_i;

      /* DiscreteIntegrator: '<S172>/Discrete-Time Integrator1' incorporates:
       *  Gain: '<S144>/Gain'
       *  Rounding: '<S144>/Round'
       */
      rtb_DiscreteTimeIntegrator1_j = EXP8_P.Encoder_CPR_m / 6.2831853071795862 *
        EXP8_B.ZeroOrderHold1_f;
      rtb_DiscreteTimeIntegrator1_j = trunc(rtb_DiscreteTimeIntegrator1_j);

      /* Gain: '<S144>/Gain1' */
      rtb_Gain1_p = 6.2831853071795862 / EXP8_P.Encoder_CPR_m *
        rtb_DiscreteTimeIntegrator1_j;

      /* Gain: '<S144>/Gain2' incorporates:
       *  Sum: '<S164>/Diff'
       *  UnitDelay: '<S164>/UD'
       */
      rtb_Gain2_o = 1.0 / EXP8_P.MOTOR_Period_T * (rtb_Gain1_p -
        EXP8_DW.UD_DSTATE_e);

      /* DiscreteStateSpace: '<S145>/Internal' */
      {
        EXP8_B.Internal_p = EXP8_P.Internal_C_d*EXP8_DW.Internal_DSTATE_o;
        EXP8_B.Internal_p += EXP8_P.Internal_D_a*rtb_Gain2_o;
      }

      /* ZeroOrderHold: '<S11>/Zero-Order Hold6' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold6' */
        EXP8_B.ZeroOrderHold6 = EXP8_B.Internal_p;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold6' */
    }

    /* End of ZeroOrderHold: '<S89>/Zero-Order Hold1' */

    /* Gain: '<S186>/GAIN' */
    rtb_GAIN = EXP8_P.GAIN_Gain_m * EXP8_B.OUTPUT_1_0[6];

    /* UnitConversion: '<S174>/Unit Conversion' */
    /* Unit Conversion - from: deg to: rad
       Expression: output = (0.0174533*input) + (0) */
    EXP8_B.UnitConversion_p = 0.017453292519943295 * rtb_GAIN;

    /* ZeroOrderHold: '<S90>/Zero-Order Hold1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* ZeroOrderHold: '<S90>/Zero-Order Hold1' */
      EXP8_B.ZeroOrderHold1_n = EXP8_B.UnitConversion_p;

      /* DiscreteIntegrator: '<S172>/Discrete-Time Integrator1' incorporates:
       *  Gain: '<S170>/Gain'
       *  Rounding: '<S170>/Round'
       */
      rtb_DiscreteTimeIntegrator1_j = EXP8_P.Encoder_CPR_f / 6.2831853071795862 *
        EXP8_B.ZeroOrderHold1_n;
      rtb_DiscreteTimeIntegrator1_j = trunc(rtb_DiscreteTimeIntegrator1_j);

      /* Gain: '<S170>/Gain1' */
      rtb_Gain1_f = 6.2831853071795862 / EXP8_P.Encoder_CPR_f *
        rtb_DiscreteTimeIntegrator1_j;

      /* Gain: '<S170>/Gain2' incorporates:
       *  Sum: '<S190>/Diff'
       *  UnitDelay: '<S190>/UD'
       */
      rtb_Gain2_j = 1.0 / EXP8_P.MOTOR_Period_T * (rtb_Gain1_f -
        EXP8_DW.UD_DSTATE_b);

      /* DiscreteStateSpace: '<S171>/Internal' */
      {
        rtb_DiscreteTimeIntegrator1_j = EXP8_P.Internal_C_og*
          EXP8_DW.Internal_DSTATE_h;
        rtb_DiscreteTimeIntegrator1_j += EXP8_P.Internal_D_i*rtb_Gain2_j;
      }

      /* Gain: '<S90>/Gain1' */
      EXP8_B.Gain1_h = EXP8_P.Gain1_Gain_g * rtb_DiscreteTimeIntegrator1_j;

      /* ZeroOrderHold: '<S11>/Zero-Order Hold7' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold7' */
        EXP8_B.ZeroOrderHold7 = EXP8_B.Gain1_h;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold7' */
    }

    /* End of ZeroOrderHold: '<S90>/Zero-Order Hold1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      real_T rtb_ZeroOrderHold3_idx_2;
      real_T rtb_ZeroOrderHold3_idx_3;

      /* ZeroOrderHold: '<S51>/Zero-Order Hold3' */
      rtb_ZeroOrderHold3_idx_0 = EXP8_B.OUTPUT_1_0[12];
      rtb_ZeroOrderHold3_idx_1 = EXP8_B.OUTPUT_1_0[13];
      rtb_ZeroOrderHold3_idx_2 = EXP8_B.OUTPUT_1_0[14];
      rtb_ZeroOrderHold3_idx_3 = EXP8_B.OUTPUT_1_0[15];

      /* Sqrt: '<S84>/sqrt' incorporates:
       *  Product: '<S85>/Product'
       *  Product: '<S85>/Product1'
       *  Product: '<S85>/Product2'
       *  Product: '<S85>/Product3'
       *  Sum: '<S85>/Sum'
       */
      rtb_GAIN = sqrt(((rtb_ZeroOrderHold3_idx_0 * rtb_ZeroOrderHold3_idx_0 +
                        rtb_ZeroOrderHold3_idx_1 * rtb_ZeroOrderHold3_idx_1) +
                       rtb_ZeroOrderHold3_idx_2 * rtb_ZeroOrderHold3_idx_2) +
                      rtb_ZeroOrderHold3_idx_3 * rtb_ZeroOrderHold3_idx_3);

      /* Product: '<S79>/Product' */
      rtb_ZeroOrderHold3_idx_0 /= rtb_GAIN;

      /* Product: '<S79>/Product1' */
      rtb_ZeroOrderHold3_idx_1 /= rtb_GAIN;

      /* Product: '<S79>/Product2' */
      rtb_ZeroOrderHold3_idx_2 /= rtb_GAIN;

      /* Product: '<S79>/Product3' */
      rtb_GAIN = rtb_ZeroOrderHold3_idx_3 / rtb_GAIN;

      /* Trigonometry: '<S78>/Trigonometric Function1' incorporates:
       *  Fcn: '<S71>/fcn1'
       *  Fcn: '<S71>/fcn2'
       */
      rtb_ZeroOrderHold3_idx_3 = rt_atan2d_snf((rtb_ZeroOrderHold3_idx_1 *
        rtb_ZeroOrderHold3_idx_2 + rtb_ZeroOrderHold3_idx_0 * rtb_GAIN) * 2.0,
        ((rtb_ZeroOrderHold3_idx_0 * rtb_ZeroOrderHold3_idx_0 +
          rtb_ZeroOrderHold3_idx_1 * rtb_ZeroOrderHold3_idx_1) -
         rtb_ZeroOrderHold3_idx_2 * rtb_ZeroOrderHold3_idx_2) - rtb_GAIN *
        rtb_GAIN);

      /* Fcn: '<S71>/fcn3' */
      rtb_GAIN = (rtb_ZeroOrderHold3_idx_1 * rtb_GAIN - rtb_ZeroOrderHold3_idx_0
                  * rtb_ZeroOrderHold3_idx_2) * -2.0;

      /* If: '<S80>/If' */
      if (rtmIsMajorTimeStep(EXP8_M)) {
        if (rtb_GAIN > 1.0) {
          EXP8_DW.If_ActiveSubsystem = 0;
        } else if (rtb_GAIN < -1.0) {
          EXP8_DW.If_ActiveSubsystem = 1;
        } else {
          EXP8_DW.If_ActiveSubsystem = 2;
        }
      }

      /* End of If: '<S80>/If' */

      /* S-Function (sdspunwrap2): '<S51>/Unwrap' */
      if (EXP8_DW.Unwrap_FirstStep) {
        EXP8_DW.Unwrap_Prev = rtb_ZeroOrderHold3_idx_3;
        EXP8_DW.Unwrap_FirstStep = false;
      }

      rtb_GAIN = EXP8_DW.Unwrap_Cumsum;
      rtb_ZeroOrderHold3_idx_0 = EXP8_DW.Unwrap_Prev;
      rtb_ZeroOrderHold3_idx_0 = rtb_ZeroOrderHold3_idx_3 -
        rtb_ZeroOrderHold3_idx_0;
      rtb_ZeroOrderHold3_idx_1 = rtb_ZeroOrderHold3_idx_0 - floor
        ((rtb_ZeroOrderHold3_idx_0 + 3.1415926535897931) / 6.2831853071795862) *
        6.2831853071795862;
      if ((rtb_ZeroOrderHold3_idx_1 == -3.1415926535897931) &&
          (rtb_ZeroOrderHold3_idx_0 > 0.0)) {
        rtb_ZeroOrderHold3_idx_1 = 3.1415926535897931;
      }

      rtb_ZeroOrderHold3_idx_0 = rtb_ZeroOrderHold3_idx_1 -
        rtb_ZeroOrderHold3_idx_0;
      if (fabs(rtb_ZeroOrderHold3_idx_0) > 3.1415926535897931) {
        rtb_GAIN += rtb_ZeroOrderHold3_idx_0;
      }

      EXP8_DW.Unwrap_Prev = rtb_ZeroOrderHold3_idx_3;

      /* S-Function (sdspunwrap2): '<S51>/Unwrap' */
      EXP8_B.Unwrap = rtb_ZeroOrderHold3_idx_3 + rtb_GAIN;

      /* S-Function (sdspunwrap2): '<S51>/Unwrap' */
      EXP8_DW.Unwrap_Cumsum = rtb_GAIN;

      /* ZeroOrderHold: '<S11>/Zero-Order Hold10' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold10' */
        EXP8_B.ZeroOrderHold10 = EXP8_B.Unwrap;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold10' */

      /* ZeroOrderHold: '<S47>/Zero-Order Hold6' */
      EXP8_B.ZeroOrderHold6_o = EXP8_B.OUTPUT_1_0[8];

      /* ZeroOrderHold: '<S11>/Zero-Order Hold11' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold11' */
        EXP8_B.ZeroOrderHold11 = EXP8_B.ZeroOrderHold6_o;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold11' */

      /* ZeroOrderHold: '<S47>/Zero-Order Hold4' */
      EXP8_B.ZeroOrderHold4_m = EXP8_B.OUTPUT_1_0[9];

      /* ZeroOrderHold: '<S11>/Zero-Order Hold18' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold18' */
        EXP8_B.ZeroOrderHold18 = EXP8_B.ZeroOrderHold4_m;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold18' */

      /* ZeroOrderHold: '<S47>/Zero-Order Hold5' */
      EXP8_B.ZeroOrderHold5_f = EXP8_B.OUTPUT_1_0[10];

      /* ZeroOrderHold: '<S11>/Zero-Order Hold17' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold17' */
        EXP8_B.ZeroOrderHold17 = EXP8_B.ZeroOrderHold5_f;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold17' */

      /* ZeroOrderHold: '<S47>/Zero-Order Hold7' */
      EXP8_B.ZeroOrderHold7_o = EXP8_B.OUTPUT_1_0[11];

      /* ZeroOrderHold: '<S11>/Zero-Order Hold16' */
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[3] == 0) {
        /* ZeroOrderHold: '<S11>/Zero-Order Hold16' */
        EXP8_B.ZeroOrderHold16 = EXP8_B.ZeroOrderHold7_o;
      }

      /* End of ZeroOrderHold: '<S11>/Zero-Order Hold16' */
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[3] == 0) {
      /* Outputs for Triggered SubSystem: '<S18>/Triggered Subsystem' incorporates:
       *  TriggerPort: '<S21>/Trigger'
       */
      /* Outputs for Triggered SubSystem: '<S13>/Triggered Subsystem' incorporates:
       *  TriggerPort: '<S15>/Trigger'
       */
      /* Outputs for Triggered SubSystem: '<S205>/Triggered Subsystem' incorporates:
       *  TriggerPort: '<S208>/Trigger'
       */
      if (rtmIsMajorTimeStep(EXP8_M)) {
        zcEvent = rt_ZCFcn(ANY_ZERO_CROSSING,
                           &EXP8_PrevZCX.TriggeredSubsystem_Trig_ZCE,
                           (EXP8_B.sf_MATLABFunction_ap.TRIG));
        if (zcEvent != NO_ZCEVENT) {
          /* Inport: '<S208>/P_CH_IN' incorporates:
           *  BusCreator: '<S11>/bus_packet_SC'
           *  SignalConversion generated from: '<S11>/bus_packet_SC'
           */
          EXP8_B.P_CH_IN.id = EXP8_B.Subsystem_b.Add;
          EXP8_B.P_CH_IN.data[0] = EXP8_B.ZeroOrderHold4;
          EXP8_B.P_CH_IN.data[1] = EXP8_B.ZeroOrderHold5;
          EXP8_B.P_CH_IN.data[2] = EXP8_B.ZeroOrderHold6;
          EXP8_B.P_CH_IN.data[3] = EXP8_B.ZeroOrderHold7;
          EXP8_B.P_CH_IN.data[4] = EXP8_B.ZeroOrderHold10;
          EXP8_B.P_CH_IN.data[5] = EXP8_B.ZeroOrderHold11;
          EXP8_B.P_CH_IN.data[6] = EXP8_B.ZeroOrderHold18;
          EXP8_B.P_CH_IN.data[7] = EXP8_B.ZeroOrderHold17;
          EXP8_B.P_CH_IN.data[8] = EXP8_B.ZeroOrderHold16;
          EXP8_B.P_CH_IN.id_ca = 0.0;
          EXP8_B.P_CH_IN.k = 0.0;
        }

        zcEvent = rt_ZCFcn(ANY_ZERO_CROSSING,
                           &EXP8_PrevZCX.TriggeredSubsystem_Trig_ZCE_e,
                           (EXP8_B.sf_MATLABFunction_ap.TRIG));
        if (zcEvent != NO_ZCEVENT) {
          /* SignalConversion generated from: '<S15>/Bus Selector' */
          rtb_GAIN = EXP8_B.P_CH_IN.id;

          /* MATLAB Function: '<S15>/MATLAB Function' */
          rtb_ZeroOrderHold3_idx_0 = rtb_GAIN - EXP8_DW.prev_id;
          EXP8_DW.prev_id = rtb_GAIN;

          /* Gain: '<S15>/Gain' */
          rtb_ZeroOrderHold3_idx_1 = EXP8_P.NMA * rtb_ZeroOrderHold3_idx_0;
        }

        rt_ZCFcn(ANY_ZERO_CROSSING,&EXP8_PrevZCX.TriggeredSubsystem_Trig_ZCE_j,
                 (EXP8_B.sf_MATLABFunction_a.TRIG));
      }

      /* End of Outputs for SubSystem: '<S205>/Triggered Subsystem' */
      /* End of Outputs for SubSystem: '<S13>/Triggered Subsystem' */
      /* End of Outputs for SubSystem: '<S18>/Triggered Subsystem' */
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
    }

    /* RateTransition: '<S87>/Rate Transition' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[2] == 0) {
        /* RateTransition: '<S87>/Rate Transition' */
        EXP8_B.RateTransition = EXP8_DW.RateTransition_Buffer0;
      }

      /* Saturate: '<S97>/Saturation' */
      if (EXP8_B.RateTransition > EXP8_P.Saturation_UpperSat) {
        rtb_GAIN = EXP8_P.Saturation_UpperSat;
      } else if (EXP8_B.RateTransition < EXP8_P.Saturation_LowerSat) {
        rtb_GAIN = EXP8_P.Saturation_LowerSat;
      } else {
        rtb_GAIN = EXP8_B.RateTransition;
      }

      /* End of Saturate: '<S97>/Saturation' */

      /* Rounding: '<S97>/Ceil' */
      rtb_GAIN = trunc(rtb_GAIN);

      /* Abs: '<S97>/Abs' */
      rtb_Abs = fabs(rtb_GAIN);

      /* MATLAB Function: '<S97>/Deadzone' incorporates:
       *  Constant: '<S97>/Constant'
       */
      EXP8_Deadzone(EXP8_P.DRV_Deadzone_U, rtb_Abs, &EXP8_B.sf_Deadzone);

      /* Gain: '<S97>/Gain' */
      EXP8_B.Gain_b = EXP8_P.Gain_Gain_i * EXP8_B.sf_Deadzone.y;

      /* Gain: '<S97>/Gain1' */
      rtb_GAIN *= EXP8_P.Gain1_Gain_e;

      /* Signum: '<S97>/Sign' */
      if (rtb_GAIN < 0.0) {
        /* Signum: '<S97>/Sign' */
        EXP8_B.Sign = -1.0;
      } else if (rtb_GAIN > 0.0) {
        /* Signum: '<S97>/Sign' */
        EXP8_B.Sign = 1.0;
      } else if (rtb_GAIN == 0.0) {
        /* Signum: '<S97>/Sign' */
        EXP8_B.Sign = 0.0;
      } else {
        /* Signum: '<S97>/Sign' */
        EXP8_B.Sign = (rtNaN);
      }

      /* End of Signum: '<S97>/Sign' */
    }

    /* End of RateTransition: '<S87>/Rate Transition' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* Sum: '<S94>/Sum' */
      rtb_GAIN = 0.0 - EXP8_B.Internal;

      /* SampleTimeMath: '<S116>/TSamp' incorporates:
       *  Gain: '<S94>/Gain3'
       *
       * About '<S116>/TSamp':
       *  y = u * K where K = 1 / ( w * Ts )
       */
      rtb_TSamp = EXP8_P.DC_Motor_D * rtb_GAIN * EXP8_P.TSamp_WtEt;

      /* Gain: '<S94>/Gain' incorporates:
       *  DiscreteIntegrator: '<S94>/Discrete-Time Integrator1'
       *  Gain: '<S94>/Gain1'
       *  Sum: '<S116>/Diff'
       *  Sum: '<S94>/Sum1'
       *  UnitDelay: '<S116>/UD'
       */
      rtb_Gain = ((EXP8_P.DC_Motor_P * rtb_GAIN +
                   EXP8_DW.DiscreteTimeIntegrator1_DSTATE) + (rtb_TSamp -
        EXP8_DW.UD_DSTATE_a)) * EXP8_P.Gain_Gain_p;

      /* Gain: '<S94>/Gain2' */
      rtb_Gain2_c = EXP8_P.DC_Motor_I * rtb_GAIN;
    }

    /* RateTransition: '<S88>/Rate Transition' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[2] == 0) {
        /* RateTransition: '<S88>/Rate Transition' */
        EXP8_B.RateTransition_a = EXP8_DW.RateTransition_Buffer0_i;
      }

      /* Saturate: '<S123>/Saturation' */
      if (EXP8_B.RateTransition_a > EXP8_P.Saturation_UpperSat_e) {
        rtb_GAIN = EXP8_P.Saturation_UpperSat_e;
      } else if (EXP8_B.RateTransition_a < EXP8_P.Saturation_LowerSat_g) {
        rtb_GAIN = EXP8_P.Saturation_LowerSat_g;
      } else {
        rtb_GAIN = EXP8_B.RateTransition_a;
      }

      /* End of Saturate: '<S123>/Saturation' */

      /* Rounding: '<S123>/Ceil' */
      rtb_GAIN = trunc(rtb_GAIN);

      /* Abs: '<S123>/Abs' */
      rtb_Abs_k = fabs(rtb_GAIN);

      /* MATLAB Function: '<S123>/Deadzone' incorporates:
       *  Constant: '<S123>/Constant'
       */
      EXP8_Deadzone(EXP8_P.DRV_Deadzone_U, rtb_Abs_k, &EXP8_B.sf_Deadzone_l);

      /* Gain: '<S123>/Gain' */
      EXP8_B.Gain_a = EXP8_P.Gain_Gain_pr * EXP8_B.sf_Deadzone_l.y;

      /* Gain: '<S123>/Gain1' */
      rtb_GAIN *= EXP8_P.Gain1_Gain_n;

      /* Signum: '<S123>/Sign' */
      if (rtb_GAIN < 0.0) {
        /* Signum: '<S123>/Sign' */
        EXP8_B.Sign_a = -1.0;
      } else if (rtb_GAIN > 0.0) {
        /* Signum: '<S123>/Sign' */
        EXP8_B.Sign_a = 1.0;
      } else if (rtb_GAIN == 0.0) {
        /* Signum: '<S123>/Sign' */
        EXP8_B.Sign_a = 0.0;
      } else {
        /* Signum: '<S123>/Sign' */
        EXP8_B.Sign_a = (rtNaN);
      }

      /* End of Signum: '<S123>/Sign' */
    }

    /* End of RateTransition: '<S88>/Rate Transition' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* Sum: '<S120>/Sum' incorporates:
       *  Gain: '<S88>/Gain2'
       */
      rtb_GAIN = EXP8_P.Gain2_Gain * 0.0 - rtb_DiscreteTimeIntegrator1_e;

      /* DiscreteIntegrator: '<S120>/Discrete-Time Integrator1' incorporates:
       *  Gain: '<S120>/Gain3'
       */
      rtb_DiscreteTimeIntegrator1_e = EXP8_P.DC_Motor_D * rtb_GAIN;

      /* SampleTimeMath: '<S142>/TSamp'
       *
       * About '<S142>/TSamp':
       *  y = u * K where K = 1 / ( w * Ts )
       */
      rtb_TSamp_d = rtb_DiscreteTimeIntegrator1_e * EXP8_P.TSamp_WtEt_a;

      /* DiscreteIntegrator: '<S120>/Discrete-Time Integrator1' */
      rtb_DiscreteTimeIntegrator1_e = EXP8_DW.DiscreteTimeIntegrator1_DSTAT_a;

      /* Gain: '<S120>/Gain' incorporates:
       *  Gain: '<S120>/Gain1'
       *  Sum: '<S120>/Sum1'
       *  Sum: '<S142>/Diff'
       *  UnitDelay: '<S142>/UD'
       */
      rtb_Gain_p = ((EXP8_P.DC_Motor_P * rtb_GAIN +
                     rtb_DiscreteTimeIntegrator1_e) + (rtb_TSamp_d -
        EXP8_DW.UD_DSTATE_bz)) * EXP8_P.Gain_Gain_e;

      /* Gain: '<S120>/Gain2' */
      rtb_Gain2_ho = EXP8_P.DC_Motor_I * rtb_GAIN;
    }

    /* RateTransition: '<S89>/Rate Transition' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[2] == 0) {
        /* RateTransition: '<S89>/Rate Transition' */
        EXP8_B.RateTransition_p = EXP8_DW.RateTransition_Buffer0_d;
      }

      /* Saturate: '<S149>/Saturation' */
      if (EXP8_B.RateTransition_p > EXP8_P.Saturation_UpperSat_g) {
        rtb_GAIN = EXP8_P.Saturation_UpperSat_g;
      } else if (EXP8_B.RateTransition_p < EXP8_P.Saturation_LowerSat_c) {
        rtb_GAIN = EXP8_P.Saturation_LowerSat_c;
      } else {
        rtb_GAIN = EXP8_B.RateTransition_p;
      }

      /* End of Saturate: '<S149>/Saturation' */

      /* Rounding: '<S149>/Ceil' */
      rtb_GAIN = trunc(rtb_GAIN);

      /* Abs: '<S149>/Abs' */
      rtb_Abs_e = fabs(rtb_GAIN);

      /* MATLAB Function: '<S149>/Deadzone' incorporates:
       *  Constant: '<S149>/Constant'
       */
      EXP8_Deadzone(EXP8_P.DRV_Deadzone_U, rtb_Abs_e, &EXP8_B.sf_Deadzone_p);

      /* Gain: '<S149>/Gain' */
      EXP8_B.Gain_c = EXP8_P.Gain_Gain_a * EXP8_B.sf_Deadzone_p.y;

      /* Gain: '<S149>/Gain1' */
      rtb_GAIN *= EXP8_P.Gain1_Gain_h;

      /* Signum: '<S149>/Sign' */
      if (rtb_GAIN < 0.0) {
        /* Signum: '<S149>/Sign' */
        EXP8_B.Sign_c = -1.0;
      } else if (rtb_GAIN > 0.0) {
        /* Signum: '<S149>/Sign' */
        EXP8_B.Sign_c = 1.0;
      } else if (rtb_GAIN == 0.0) {
        /* Signum: '<S149>/Sign' */
        EXP8_B.Sign_c = 0.0;
      } else {
        /* Signum: '<S149>/Sign' */
        EXP8_B.Sign_c = (rtNaN);
      }

      /* End of Signum: '<S149>/Sign' */
    }

    /* End of RateTransition: '<S89>/Rate Transition' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* Sum: '<S146>/Sum' */
      rtb_GAIN = 0.0 - EXP8_B.Internal_p;

      /* SampleTimeMath: '<S168>/TSamp' incorporates:
       *  Gain: '<S146>/Gain3'
       *
       * About '<S168>/TSamp':
       *  y = u * K where K = 1 / ( w * Ts )
       */
      rtb_TSamp_c = EXP8_P.DC_Motor_D * rtb_GAIN * EXP8_P.TSamp_WtEt_c;

      /* Gain: '<S146>/Gain' incorporates:
       *  DiscreteIntegrator: '<S146>/Discrete-Time Integrator1'
       *  Gain: '<S146>/Gain1'
       *  Sum: '<S146>/Sum1'
       *  Sum: '<S168>/Diff'
       *  UnitDelay: '<S168>/UD'
       */
      rtb_Gain_j = ((EXP8_P.DC_Motor_P * rtb_GAIN +
                     EXP8_DW.DiscreteTimeIntegrator1_DSTAT_j) + (rtb_TSamp_c -
        EXP8_DW.UD_DSTATE_o3)) * EXP8_P.Gain_Gain_k;

      /* Gain: '<S146>/Gain2' */
      rtb_Gain2_i = EXP8_P.DC_Motor_I * rtb_GAIN;
    }

    /* RateTransition: '<S90>/Rate Transition' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      if (rtmIsMajorTimeStep(EXP8_M) &&
          EXP8_M->Timing.TaskCounters.TID[2] == 0) {
        /* RateTransition: '<S90>/Rate Transition' */
        EXP8_B.RateTransition_i = EXP8_DW.RateTransition_Buffer0_dj;
      }

      /* Saturate: '<S175>/Saturation' */
      if (EXP8_B.RateTransition_i > EXP8_P.Saturation_UpperSat_eo) {
        rtb_GAIN = EXP8_P.Saturation_UpperSat_eo;
      } else if (EXP8_B.RateTransition_i < EXP8_P.Saturation_LowerSat_h) {
        rtb_GAIN = EXP8_P.Saturation_LowerSat_h;
      } else {
        rtb_GAIN = EXP8_B.RateTransition_i;
      }

      /* End of Saturate: '<S175>/Saturation' */

      /* Rounding: '<S175>/Ceil' */
      rtb_GAIN = trunc(rtb_GAIN);

      /* Abs: '<S175>/Abs' */
      rtb_Abs_c = fabs(rtb_GAIN);

      /* MATLAB Function: '<S175>/Deadzone' incorporates:
       *  Constant: '<S175>/Constant'
       */
      EXP8_Deadzone(EXP8_P.DRV_Deadzone_U, rtb_Abs_c, &EXP8_B.sf_Deadzone_m);

      /* Gain: '<S175>/Gain' */
      EXP8_B.Gain_f = EXP8_P.Gain_Gain_pb * EXP8_B.sf_Deadzone_m.y;

      /* Gain: '<S175>/Gain1' */
      rtb_GAIN *= EXP8_P.Gain1_Gain_p;

      /* Signum: '<S175>/Sign' */
      if (rtb_GAIN < 0.0) {
        /* Signum: '<S175>/Sign' */
        EXP8_B.Sign_ar = -1.0;
      } else if (rtb_GAIN > 0.0) {
        /* Signum: '<S175>/Sign' */
        EXP8_B.Sign_ar = 1.0;
      } else if (rtb_GAIN == 0.0) {
        /* Signum: '<S175>/Sign' */
        EXP8_B.Sign_ar = 0.0;
      } else {
        /* Signum: '<S175>/Sign' */
        EXP8_B.Sign_ar = (rtNaN);
      }

      /* End of Signum: '<S175>/Sign' */
    }

    /* End of RateTransition: '<S90>/Rate Transition' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* Sum: '<S172>/Sum' incorporates:
       *  Gain: '<S90>/Gain2'
       */
      rtb_GAIN = EXP8_P.Gain2_Gain_g * 0.0 - rtb_DiscreteTimeIntegrator1_j;

      /* DiscreteIntegrator: '<S172>/Discrete-Time Integrator1' incorporates:
       *  Gain: '<S172>/Gain3'
       */
      rtb_DiscreteTimeIntegrator1_j = EXP8_P.DC_Motor_D * rtb_GAIN;

      /* SampleTimeMath: '<S194>/TSamp'
       *
       * About '<S194>/TSamp':
       *  y = u * K where K = 1 / ( w * Ts )
       */
      rtb_TSamp_f = rtb_DiscreteTimeIntegrator1_j * EXP8_P.TSamp_WtEt_l;

      /* DiscreteIntegrator: '<S172>/Discrete-Time Integrator1' */
      rtb_DiscreteTimeIntegrator1_j = EXP8_DW.DiscreteTimeIntegrator1_DSTA_jd;

      /* Gain: '<S172>/Gain' incorporates:
       *  Gain: '<S172>/Gain1'
       *  Sum: '<S172>/Sum1'
       *  Sum: '<S194>/Diff'
       *  UnitDelay: '<S194>/UD'
       */
      rtb_Gain_n = ((EXP8_P.DC_Motor_P * rtb_GAIN +
                     rtb_DiscreteTimeIntegrator1_j) + (rtb_TSamp_f -
        EXP8_DW.UD_DSTATE_l)) * EXP8_P.Gain_Gain_ap;

      /* Gain: '<S172>/Gain2' */
      rtb_Gain2_k = EXP8_P.DC_Motor_I * rtb_GAIN;
    }

    /* SimscapeInputBlock: '<S204>/INPUT_1_1_1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      EXP8_B.INPUT_1_1_1[0] = EXP8_B.Gain_b;
      EXP8_B.INPUT_1_1_1[1] = 0.0;
      EXP8_B.INPUT_1_1_1[2] = 0.0;
      EXP8_DW.INPUT_1_1_1_Discrete[0] = !(EXP8_B.INPUT_1_1_1[0] ==
        EXP8_DW.INPUT_1_1_1_Discrete[1]);
      EXP8_DW.INPUT_1_1_1_Discrete[1] = EXP8_B.INPUT_1_1_1[0];
      EXP8_B.INPUT_1_1_1[0] = EXP8_DW.INPUT_1_1_1_Discrete[1];
      EXP8_B.INPUT_1_1_1[3] = EXP8_DW.INPUT_1_1_1_Discrete[0];

      /* SimscapeInputBlock: '<S204>/INPUT_2_1_1' incorporates:
       *  SimscapeInputBlock: '<S204>/INPUT_1_1_1'
       */
      EXP8_B.INPUT_2_1_1[0] = EXP8_B.Sign;
      EXP8_B.INPUT_2_1_1[1] = 0.0;
      EXP8_B.INPUT_2_1_1[2] = 0.0;
      EXP8_DW.INPUT_2_1_1_Discrete[0] = !(EXP8_B.INPUT_2_1_1[0] ==
        EXP8_DW.INPUT_2_1_1_Discrete[1]);
      EXP8_DW.INPUT_2_1_1_Discrete[1] = EXP8_B.INPUT_2_1_1[0];
      EXP8_B.INPUT_2_1_1[0] = EXP8_DW.INPUT_2_1_1_Discrete[1];
      EXP8_B.INPUT_2_1_1[3] = EXP8_DW.INPUT_2_1_1_Discrete[0];

      /* SimscapeSwlState: '<S204>/SWL_STATE_4' */
      simulator = (const Simulator *)EXP8_DW.SWL_STATE_4_SimulatorPtr;
      diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.SWL_STATE_4_DiagMgr;
      inputs.mN = 2;
      inputs.mX = &EXP8_DW.SWL_STATE_4_Inputs[0];
      EXP8_DW.SWL_STATE_4_Inputs[0] = EXP8_B.INPUT_1_1_1[0];
      EXP8_DW.SWL_STATE_4_Inputs[1] = EXP8_B.INPUT_2_1_1[0];
      states.mN = 19;
      states.mX = &EXP8_DW.SWL_STATE_4_Discrete[0];
      outputs.mN = 3;
      outputs.mX = &EXP8_B.SWL_STATE_4[0];
      rtb_LogicalOperator1_e = false;
      if (EXP8_DW.SWL_STATE_4_FirstOutput == 0.0) {
        EXP8_DW.SWL_STATE_4_FirstOutput = 1.0;
        rtb_LogicalOperator1_e = true;
        rtb_LogicalOperator1 = swl_start(simulator, diagnosticManager);
        if (rtb_LogicalOperator1) {
          rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
          if (rtb_LogicalOperator1) {
            char *msg_1;
            msg_1 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
              EXP8_DW.SWL_STATE_4_DiagTree);
            rtmSetErrorStatus(EXP8_M, msg_1);
          }
        }
      }

      rtb_LogicalOperator1 = swl_solve(simulator, &inputs, &states, &outputs,
        EXP8_M->Timing.t[0], diagnosticManager, rtb_LogicalOperator1_e);
      if (rtb_LogicalOperator1) {
        rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
        if (rtb_LogicalOperator1) {
          char *msg_2;
          msg_2 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
            EXP8_DW.SWL_STATE_4_DiagTree);
          rtmSetErrorStatus(EXP8_M, msg_2);
        }
      }

      /* End of SimscapeSwlState: '<S204>/SWL_STATE_4' */
    }

    /* End of SimscapeInputBlock: '<S204>/INPUT_1_1_1' */

    /* SimscapeInputBlock: '<S204>/INTERNAL_1_1_1' */
    EXP8_B.INTERNAL_1_1_1[0] = EXP8_B.SWL_STATE_4[2];
    EXP8_B.INTERNAL_1_1_1[1] = 0.0;
    EXP8_B.INTERNAL_1_1_1[2] = 0.0;
    if (rtmIsMajorTimeStep(EXP8_M)) {
      EXP8_DW.INTERNAL_1_1_1_Discrete[0] = !(EXP8_B.INTERNAL_1_1_1[0] ==
        EXP8_DW.INTERNAL_1_1_1_Discrete[1]);
      EXP8_DW.INTERNAL_1_1_1_Discrete[1] = EXP8_B.INTERNAL_1_1_1[0];
    }

    EXP8_B.INTERNAL_1_1_1[0] = EXP8_DW.INTERNAL_1_1_1_Discrete[1];
    EXP8_B.INTERNAL_1_1_1[3] = EXP8_DW.INTERNAL_1_1_1_Discrete[0];

    /* End of SimscapeInputBlock: '<S204>/INTERNAL_1_1_1' */

    /* SimscapeInputBlock: '<S204>/INPUT_3_1_1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      EXP8_B.INPUT_3_1_1[0] = EXP8_B.Gain_a;
      EXP8_B.INPUT_3_1_1[1] = 0.0;
      EXP8_B.INPUT_3_1_1[2] = 0.0;
      EXP8_DW.INPUT_3_1_1_Discrete[0] = !(EXP8_B.INPUT_3_1_1[0] ==
        EXP8_DW.INPUT_3_1_1_Discrete[1]);
      EXP8_DW.INPUT_3_1_1_Discrete[1] = EXP8_B.INPUT_3_1_1[0];
      EXP8_B.INPUT_3_1_1[0] = EXP8_DW.INPUT_3_1_1_Discrete[1];
      EXP8_B.INPUT_3_1_1[3] = EXP8_DW.INPUT_3_1_1_Discrete[0];

      /* SimscapeInputBlock: '<S204>/INPUT_4_1_1' incorporates:
       *  SimscapeInputBlock: '<S204>/INPUT_3_1_1'
       */
      EXP8_B.INPUT_4_1_1[0] = EXP8_B.Sign_a;
      EXP8_B.INPUT_4_1_1[1] = 0.0;
      EXP8_B.INPUT_4_1_1[2] = 0.0;
      EXP8_DW.INPUT_4_1_1_Discrete[0] = !(EXP8_B.INPUT_4_1_1[0] ==
        EXP8_DW.INPUT_4_1_1_Discrete[1]);
      EXP8_DW.INPUT_4_1_1_Discrete[1] = EXP8_B.INPUT_4_1_1[0];
      EXP8_B.INPUT_4_1_1[0] = EXP8_DW.INPUT_4_1_1_Discrete[1];
      EXP8_B.INPUT_4_1_1[3] = EXP8_DW.INPUT_4_1_1_Discrete[0];

      /* SimscapeSwlState: '<S204>/SWL_STATE_3' */
      simulator = (const Simulator *)EXP8_DW.SWL_STATE_3_SimulatorPtr;
      diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.SWL_STATE_3_DiagMgr;
      inputs_0.mN = 2;
      inputs_0.mX = &EXP8_DW.SWL_STATE_3_Inputs[0];
      EXP8_DW.SWL_STATE_3_Inputs[0] = EXP8_B.INPUT_3_1_1[0];
      EXP8_DW.SWL_STATE_3_Inputs[1] = EXP8_B.INPUT_4_1_1[0];
      states_0.mN = 19;
      states_0.mX = &EXP8_DW.SWL_STATE_3_Discrete[0];
      outputs_0.mN = 3;
      outputs_0.mX = &EXP8_B.SWL_STATE_3[0];
      rtb_LogicalOperator1_e = false;
      if (EXP8_DW.SWL_STATE_3_FirstOutput == 0.0) {
        EXP8_DW.SWL_STATE_3_FirstOutput = 1.0;
        rtb_LogicalOperator1_e = true;
        rtb_LogicalOperator1 = swl_start(simulator, diagnosticManager);
        if (rtb_LogicalOperator1) {
          rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
          if (rtb_LogicalOperator1) {
            char *msg_3;
            msg_3 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
              EXP8_DW.SWL_STATE_3_DiagTree);
            rtmSetErrorStatus(EXP8_M, msg_3);
          }
        }
      }

      rtb_LogicalOperator1 = swl_solve(simulator, &inputs_0, &states_0,
        &outputs_0, EXP8_M->Timing.t[0], diagnosticManager,
        rtb_LogicalOperator1_e);
      if (rtb_LogicalOperator1) {
        rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
        if (rtb_LogicalOperator1) {
          char *msg_4;
          msg_4 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
            EXP8_DW.SWL_STATE_3_DiagTree);
          rtmSetErrorStatus(EXP8_M, msg_4);
        }
      }

      /* End of SimscapeSwlState: '<S204>/SWL_STATE_3' */
    }

    /* End of SimscapeInputBlock: '<S204>/INPUT_3_1_1' */

    /* SimscapeInputBlock: '<S204>/INTERNAL_2_1_1' */
    EXP8_B.INTERNAL_2_1_1[0] = EXP8_B.SWL_STATE_3[2];
    EXP8_B.INTERNAL_2_1_1[1] = 0.0;
    EXP8_B.INTERNAL_2_1_1[2] = 0.0;
    if (rtmIsMajorTimeStep(EXP8_M)) {
      EXP8_DW.INTERNAL_2_1_1_Discrete[0] = !(EXP8_B.INTERNAL_2_1_1[0] ==
        EXP8_DW.INTERNAL_2_1_1_Discrete[1]);
      EXP8_DW.INTERNAL_2_1_1_Discrete[1] = EXP8_B.INTERNAL_2_1_1[0];
    }

    EXP8_B.INTERNAL_2_1_1[0] = EXP8_DW.INTERNAL_2_1_1_Discrete[1];
    EXP8_B.INTERNAL_2_1_1[3] = EXP8_DW.INTERNAL_2_1_1_Discrete[0];

    /* End of SimscapeInputBlock: '<S204>/INTERNAL_2_1_1' */

    /* SimscapeInputBlock: '<S204>/INPUT_5_1_1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      EXP8_B.INPUT_5_1_1[0] = EXP8_B.Gain_c;
      EXP8_B.INPUT_5_1_1[1] = 0.0;
      EXP8_B.INPUT_5_1_1[2] = 0.0;
      EXP8_DW.INPUT_5_1_1_Discrete[0] = !(EXP8_B.INPUT_5_1_1[0] ==
        EXP8_DW.INPUT_5_1_1_Discrete[1]);
      EXP8_DW.INPUT_5_1_1_Discrete[1] = EXP8_B.INPUT_5_1_1[0];
      EXP8_B.INPUT_5_1_1[0] = EXP8_DW.INPUT_5_1_1_Discrete[1];
      EXP8_B.INPUT_5_1_1[3] = EXP8_DW.INPUT_5_1_1_Discrete[0];

      /* SimscapeInputBlock: '<S204>/INPUT_6_1_1' incorporates:
       *  SimscapeInputBlock: '<S204>/INPUT_5_1_1'
       */
      EXP8_B.INPUT_6_1_1[0] = EXP8_B.Sign_c;
      EXP8_B.INPUT_6_1_1[1] = 0.0;
      EXP8_B.INPUT_6_1_1[2] = 0.0;
      EXP8_DW.INPUT_6_1_1_Discrete[0] = !(EXP8_B.INPUT_6_1_1[0] ==
        EXP8_DW.INPUT_6_1_1_Discrete[1]);
      EXP8_DW.INPUT_6_1_1_Discrete[1] = EXP8_B.INPUT_6_1_1[0];
      EXP8_B.INPUT_6_1_1[0] = EXP8_DW.INPUT_6_1_1_Discrete[1];
      EXP8_B.INPUT_6_1_1[3] = EXP8_DW.INPUT_6_1_1_Discrete[0];

      /* SimscapeSwlState: '<S204>/SWL_STATE_2' */
      simulator = (const Simulator *)EXP8_DW.SWL_STATE_2_SimulatorPtr;
      diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.SWL_STATE_2_DiagMgr;
      inputs_1.mN = 2;
      inputs_1.mX = &EXP8_DW.SWL_STATE_2_Inputs[0];
      EXP8_DW.SWL_STATE_2_Inputs[0] = EXP8_B.INPUT_5_1_1[0];
      EXP8_DW.SWL_STATE_2_Inputs[1] = EXP8_B.INPUT_6_1_1[0];
      states_1.mN = 19;
      states_1.mX = &EXP8_DW.SWL_STATE_2_Discrete[0];
      outputs_1.mN = 3;
      outputs_1.mX = &EXP8_B.SWL_STATE_2[0];
      rtb_LogicalOperator1_e = false;
      if (EXP8_DW.SWL_STATE_2_FirstOutput == 0.0) {
        EXP8_DW.SWL_STATE_2_FirstOutput = 1.0;
        rtb_LogicalOperator1_e = true;
        rtb_LogicalOperator1 = swl_start(simulator, diagnosticManager);
        if (rtb_LogicalOperator1) {
          rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
          if (rtb_LogicalOperator1) {
            char *msg_5;
            msg_5 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
              EXP8_DW.SWL_STATE_2_DiagTree);
            rtmSetErrorStatus(EXP8_M, msg_5);
          }
        }
      }

      rtb_LogicalOperator1 = swl_solve(simulator, &inputs_1, &states_1,
        &outputs_1, EXP8_M->Timing.t[0], diagnosticManager,
        rtb_LogicalOperator1_e);
      if (rtb_LogicalOperator1) {
        rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
        if (rtb_LogicalOperator1) {
          char *msg_6;
          msg_6 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
            EXP8_DW.SWL_STATE_2_DiagTree);
          rtmSetErrorStatus(EXP8_M, msg_6);
        }
      }

      /* End of SimscapeSwlState: '<S204>/SWL_STATE_2' */
    }

    /* End of SimscapeInputBlock: '<S204>/INPUT_5_1_1' */

    /* SimscapeInputBlock: '<S204>/INTERNAL_3_1_1' */
    EXP8_B.INTERNAL_3_1_1[0] = EXP8_B.SWL_STATE_2[2];
    EXP8_B.INTERNAL_3_1_1[1] = 0.0;
    EXP8_B.INTERNAL_3_1_1[2] = 0.0;
    if (rtmIsMajorTimeStep(EXP8_M)) {
      EXP8_DW.INTERNAL_3_1_1_Discrete[0] = !(EXP8_B.INTERNAL_3_1_1[0] ==
        EXP8_DW.INTERNAL_3_1_1_Discrete[1]);
      EXP8_DW.INTERNAL_3_1_1_Discrete[1] = EXP8_B.INTERNAL_3_1_1[0];
    }

    EXP8_B.INTERNAL_3_1_1[0] = EXP8_DW.INTERNAL_3_1_1_Discrete[1];
    EXP8_B.INTERNAL_3_1_1[3] = EXP8_DW.INTERNAL_3_1_1_Discrete[0];

    /* End of SimscapeInputBlock: '<S204>/INTERNAL_3_1_1' */

    /* SimscapeInputBlock: '<S204>/INPUT_7_1_1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      EXP8_B.INPUT_7_1_1[0] = EXP8_B.Gain_f;
      EXP8_B.INPUT_7_1_1[1] = 0.0;
      EXP8_B.INPUT_7_1_1[2] = 0.0;
      EXP8_DW.INPUT_7_1_1_Discrete[0] = !(EXP8_B.INPUT_7_1_1[0] ==
        EXP8_DW.INPUT_7_1_1_Discrete[1]);
      EXP8_DW.INPUT_7_1_1_Discrete[1] = EXP8_B.INPUT_7_1_1[0];
      EXP8_B.INPUT_7_1_1[0] = EXP8_DW.INPUT_7_1_1_Discrete[1];
      EXP8_B.INPUT_7_1_1[3] = EXP8_DW.INPUT_7_1_1_Discrete[0];

      /* SimscapeInputBlock: '<S204>/INPUT_8_1_1' incorporates:
       *  SimscapeInputBlock: '<S204>/INPUT_7_1_1'
       */
      EXP8_B.INPUT_8_1_1[0] = EXP8_B.Sign_ar;
      EXP8_B.INPUT_8_1_1[1] = 0.0;
      EXP8_B.INPUT_8_1_1[2] = 0.0;
      EXP8_DW.INPUT_8_1_1_Discrete[0] = !(EXP8_B.INPUT_8_1_1[0] ==
        EXP8_DW.INPUT_8_1_1_Discrete[1]);
      EXP8_DW.INPUT_8_1_1_Discrete[1] = EXP8_B.INPUT_8_1_1[0];
      EXP8_B.INPUT_8_1_1[0] = EXP8_DW.INPUT_8_1_1_Discrete[1];
      EXP8_B.INPUT_8_1_1[3] = EXP8_DW.INPUT_8_1_1_Discrete[0];

      /* SimscapeSwlState: '<S204>/SWL_STATE_1' */
      simulator = (const Simulator *)EXP8_DW.SWL_STATE_1_SimulatorPtr;
      diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.SWL_STATE_1_DiagMgr;
      inputs_2.mN = 2;
      inputs_2.mX = &EXP8_DW.SWL_STATE_1_Inputs[0];
      EXP8_DW.SWL_STATE_1_Inputs[0] = EXP8_B.INPUT_7_1_1[0];
      EXP8_DW.SWL_STATE_1_Inputs[1] = EXP8_B.INPUT_8_1_1[0];
      states_2.mN = 19;
      states_2.mX = &EXP8_DW.SWL_STATE_1_Discrete[0];
      outputs_2.mN = 3;
      outputs_2.mX = &EXP8_B.SWL_STATE_1[0];
      rtb_LogicalOperator1_e = false;
      if (EXP8_DW.SWL_STATE_1_FirstOutput == 0.0) {
        EXP8_DW.SWL_STATE_1_FirstOutput = 1.0;
        rtb_LogicalOperator1_e = true;
        rtb_LogicalOperator1 = swl_start(simulator, diagnosticManager);
        if (rtb_LogicalOperator1) {
          rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
          if (rtb_LogicalOperator1) {
            char *msg_7;
            msg_7 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
              EXP8_DW.SWL_STATE_1_DiagTree);
            rtmSetErrorStatus(EXP8_M, msg_7);
          }
        }
      }

      rtb_LogicalOperator1 = swl_solve(simulator, &inputs_2, &states_2,
        &outputs_2, EXP8_M->Timing.t[0], diagnosticManager,
        rtb_LogicalOperator1_e);
      if (rtb_LogicalOperator1) {
        rtb_LogicalOperator1 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
        if (rtb_LogicalOperator1) {
          char *msg_8;
          msg_8 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
            EXP8_DW.SWL_STATE_1_DiagTree);
          rtmSetErrorStatus(EXP8_M, msg_8);
        }
      }

      /* End of SimscapeSwlState: '<S204>/SWL_STATE_1' */
    }

    /* End of SimscapeInputBlock: '<S204>/INPUT_7_1_1' */

    /* SimscapeInputBlock: '<S204>/INTERNAL_4_1_1' */
    EXP8_B.INTERNAL_4_1_1[0] = EXP8_B.SWL_STATE_1[2];
    EXP8_B.INTERNAL_4_1_1[1] = 0.0;
    EXP8_B.INTERNAL_4_1_1[2] = 0.0;
    if (rtmIsMajorTimeStep(EXP8_M)) {
      EXP8_DW.INTERNAL_4_1_1_Discrete[0] = !(EXP8_B.INTERNAL_4_1_1[0] ==
        EXP8_DW.INTERNAL_4_1_1_Discrete[1]);
      EXP8_DW.INTERNAL_4_1_1_Discrete[1] = EXP8_B.INTERNAL_4_1_1[0];
    }

    EXP8_B.INTERNAL_4_1_1[0] = EXP8_DW.INTERNAL_4_1_1_Discrete[1];
    EXP8_B.INTERNAL_4_1_1[3] = EXP8_DW.INTERNAL_4_1_1_Discrete[0];

    /* End of SimscapeInputBlock: '<S204>/INTERNAL_4_1_1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[3] == 0) {
    }
  }

  if (rtmIsMajorTimeStep(EXP8_M)) {
    /* Matfile logging */
    rt_UpdateTXYLogVars(EXP8_M->rtwLogInfo, (EXP8_M->Timing.t));
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(EXP8_M)) {
    NeslSimulationData *simulationData;
    NeuDiagnosticManager *diagnosticManager;
    NeuDiagnosticTree *diagnosticTree;
    PmRealVector inputs;
    PmRealVector inputs_0;
    PmRealVector inputs_1;
    PmRealVector inputs_2;
    PmRealVector states;
    PmRealVector states_0;
    PmRealVector states_1;
    PmRealVector states_2;
    real_T tmp_1[24];
    real_T time;
    int32_T tmp_3;
    int_T tmp_2[7];
    boolean_T tmp;
    boolean_T tmp_0;
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      /* Update for UnitDelay: '<S38>/Unit Delay' */
      EXP8_DW.UnitDelay_DSTATE = rtb_DataTypeConversion2;

      /* Update for UnitDelay: '<S41>/Unit Delay' */
      EXP8_DW.UnitDelay_DSTATE_a = rtb_DataTypeConversion2_c;

      /* Update for UnitDelay: '<S44>/Unit Delay' */
      EXP8_DW.UnitDelay_DSTATE_h = rtb_DataTypeConversion2_h;

      /* Update for UnitDelay: '<S35>/Unit Delay' */
      EXP8_DW.UnitDelay_DSTATE_i = false;

      /* Update for UnitDelay: '<S26>/Unit Delay' */
      EXP8_DW.UnitDelay_DSTATE_o = rtb_DataTypeConversion2_ce;

      /* Update for UnitDelay: '<S29>/Unit Delay' */
      EXP8_DW.UnitDelay_DSTATE_p = rtb_DataTypeConversion2_o;

      /* Update for UnitDelay: '<S32>/Unit Delay' */
      EXP8_DW.UnitDelay_DSTATE_c = rtb_DataTypeConversion2_a;

      /* Update for UnitDelay: '<S23>/Unit Delay' */
      EXP8_DW.UnitDelay_DSTATE_d = false;
    }

    /* Update for SimscapeExecutionBlock: '<S204>/STATE_1' */
    simulationData = (NeslSimulationData *)EXP8_DW.STATE_1_SimData;
    time = EXP8_M->Timing.t[0];
    simulationData->mData->mTime.mN = 1;
    simulationData->mData->mTime.mX = &time;
    simulationData->mData->mContStates.mN = 93;
    simulationData->mData->mContStates.mX =
      &EXP8_X.EXP8PLANTANexusx6_DOF_JointPxp[0];
    simulationData->mData->mDiscStates.mN = 0;
    simulationData->mData->mDiscStates.mX = &EXP8_DW.STATE_1_Discrete;
    simulationData->mData->mModeVector.mN = 0;
    simulationData->mData->mModeVector.mX = &EXP8_DW.STATE_1_Modes;
    tmp = false;
    simulationData->mData->mFoundZcEvents = tmp;
    tmp = rtmIsMajorTimeStep(EXP8_M);
    simulationData->mData->mIsMajorTimeStep = tmp;
    tmp_0 = false;
    simulationData->mData->mIsSolverAssertCheck = tmp_0;
    simulationData->mData->mIsSolverCheckingCIC = false;
    tmp_0 = rtsiIsSolverComputingJacobian(&EXP8_M->solverInfo);
    simulationData->mData->mIsComputingJacobian = tmp_0;
    simulationData->mData->mIsEvaluatingF0 = false;
    simulationData->mData->mIsSolverRequestingReset = false;
    simulationData->mData->mIsOkayToUpdateMode = tmp;
    tmp_2[0] = 0;
    tmp_1[0] = EXP8_B.INTERNAL_1_1_1[0];
    tmp_1[1] = EXP8_B.INTERNAL_1_1_1[1];
    tmp_1[2] = EXP8_B.INTERNAL_1_1_1[2];
    tmp_1[3] = EXP8_B.INTERNAL_1_1_1[3];
    tmp_2[1] = 4;
    tmp_1[4] = EXP8_B.INTERNAL_2_1_1[0];
    tmp_1[5] = EXP8_B.INTERNAL_2_1_1[1];
    tmp_1[6] = EXP8_B.INTERNAL_2_1_1[2];
    tmp_1[7] = EXP8_B.INTERNAL_2_1_1[3];
    tmp_2[2] = 8;
    tmp_1[8] = EXP8_B.INTERNAL_3_1_1[0];
    tmp_1[9] = EXP8_B.INTERNAL_3_1_1[1];
    tmp_1[10] = EXP8_B.INTERNAL_3_1_1[2];
    tmp_1[11] = EXP8_B.INTERNAL_3_1_1[3];
    tmp_2[3] = 12;
    tmp_1[12] = EXP8_B.INTERNAL_4_1_1[0];
    tmp_1[13] = EXP8_B.INTERNAL_4_1_1[1];
    tmp_1[14] = EXP8_B.INTERNAL_4_1_1[2];
    tmp_1[15] = EXP8_B.INTERNAL_4_1_1[3];
    tmp_2[4] = 16;
    tmp_1[16] = EXP8_B.INPUT_9_1_1[0];
    tmp_1[17] = EXP8_B.INPUT_9_1_1[1];
    tmp_1[18] = EXP8_B.INPUT_9_1_1[2];
    tmp_1[19] = EXP8_B.INPUT_9_1_1[3];
    tmp_2[5] = 20;
    tmp_1[20] = EXP8_B.INPUT_10_1_1[0];
    tmp_1[21] = EXP8_B.INPUT_10_1_1[1];
    tmp_1[22] = EXP8_B.INPUT_10_1_1[2];
    tmp_1[23] = EXP8_B.INPUT_10_1_1[3];
    tmp_2[6] = 24;
    simulationData->mData->mInputValues.mN = 24;
    simulationData->mData->mInputValues.mX = &tmp_1[0];
    simulationData->mData->mInputOffsets.mN = 7;
    simulationData->mData->mInputOffsets.mX = &tmp_2[0];
    diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.STATE_1_DiagMgr;
    diagnosticTree = neu_diagnostic_manager_get_initial_tree(diagnosticManager);
    tmp_3 = ne_simulator_method((NeslSimulator *)EXP8_DW.STATE_1_Simulator,
      NESL_SIM_UPDATE, simulationData, diagnosticManager);
    if (tmp_3 != 0) {
      tmp = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
      if (tmp) {
        char *msg;
        msg = rtw_diagnostics_msg(diagnosticTree);
        rtmSetErrorStatus(EXP8_M, msg);
      }
    }

    /* End of Update for SimscapeExecutionBlock: '<S204>/STATE_1' */
    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[2] == 0) {
      /* Update for UnitDelay: '<S112>/UD' */
      EXP8_DW.UD_DSTATE = rtb_Gain1;

      /* Update for DiscreteStateSpace: '<S93>/Internal' */
      {
        real_T xnew[1];
        xnew[0] = EXP8_P.Internal_A*EXP8_DW.Internal_DSTATE;
        xnew[0] += EXP8_P.Internal_B*rtb_Gain2;
        (void) memcpy(&EXP8_DW.Internal_DSTATE, xnew,
                      sizeof(real_T)*1);
      }

      /* Update for UnitDelay: '<S138>/UD' */
      EXP8_DW.UD_DSTATE_o = rtb_Gain1_j;

      /* Update for DiscreteStateSpace: '<S119>/Internal' */
      {
        real_T xnew[1];
        xnew[0] = EXP8_P.Internal_A_e*EXP8_DW.Internal_DSTATE_d;
        xnew[0] += EXP8_P.Internal_B_i*rtb_Gain2_h;
        (void) memcpy(&EXP8_DW.Internal_DSTATE_d, xnew,
                      sizeof(real_T)*1);
      }

      /* Update for UnitDelay: '<S164>/UD' */
      EXP8_DW.UD_DSTATE_e = rtb_Gain1_p;

      /* Update for DiscreteStateSpace: '<S145>/Internal' */
      {
        real_T xnew[1];
        xnew[0] = EXP8_P.Internal_A_d*EXP8_DW.Internal_DSTATE_o;
        xnew[0] += EXP8_P.Internal_B_j*rtb_Gain2_o;
        (void) memcpy(&EXP8_DW.Internal_DSTATE_o, xnew,
                      sizeof(real_T)*1);
      }

      /* Update for UnitDelay: '<S190>/UD' */
      EXP8_DW.UD_DSTATE_b = rtb_Gain1_f;

      /* Update for DiscreteStateSpace: '<S171>/Internal' */
      {
        real_T xnew[1];
        xnew[0] = EXP8_P.Internal_A_p*EXP8_DW.Internal_DSTATE_h;
        xnew[0] += EXP8_P.Internal_B_d*rtb_Gain2_j;
        (void) memcpy(&EXP8_DW.Internal_DSTATE_h, xnew,
                      sizeof(real_T)*1);
      }

      /* Update for RateTransition: '<S87>/Rate Transition' */
      EXP8_DW.RateTransition_Buffer0 = rtb_Gain;

      /* Update for UnitDelay: '<S116>/UD' */
      EXP8_DW.UD_DSTATE_a = rtb_TSamp;

      /* Update for DiscreteIntegrator: '<S94>/Discrete-Time Integrator1' */
      EXP8_DW.DiscreteTimeIntegrator1_DSTATE +=
        EXP8_P.DiscreteTimeIntegrator1_gainval * rtb_Gain2_c;

      /* Update for RateTransition: '<S88>/Rate Transition' */
      EXP8_DW.RateTransition_Buffer0_i = rtb_Gain_p;

      /* Update for UnitDelay: '<S142>/UD' */
      EXP8_DW.UD_DSTATE_bz = rtb_TSamp_d;

      /* Update for DiscreteIntegrator: '<S120>/Discrete-Time Integrator1' */
      EXP8_DW.DiscreteTimeIntegrator1_DSTAT_a +=
        EXP8_P.DiscreteTimeIntegrator1_gainv_g * rtb_Gain2_ho;

      /* Update for RateTransition: '<S89>/Rate Transition' */
      EXP8_DW.RateTransition_Buffer0_d = rtb_Gain_j;

      /* Update for UnitDelay: '<S168>/UD' */
      EXP8_DW.UD_DSTATE_o3 = rtb_TSamp_c;

      /* Update for DiscreteIntegrator: '<S146>/Discrete-Time Integrator1' */
      EXP8_DW.DiscreteTimeIntegrator1_DSTAT_j +=
        EXP8_P.DiscreteTimeIntegrator1_gainv_h * rtb_Gain2_i;

      /* Update for RateTransition: '<S90>/Rate Transition' */
      EXP8_DW.RateTransition_Buffer0_dj = rtb_Gain_n;

      /* Update for UnitDelay: '<S194>/UD' */
      EXP8_DW.UD_DSTATE_l = rtb_TSamp_f;

      /* Update for DiscreteIntegrator: '<S172>/Discrete-Time Integrator1' */
      EXP8_DW.DiscreteTimeIntegrator1_DSTA_jd +=
        EXP8_P.DiscreteTimeIntegrator1_gain_hu * rtb_Gain2_k;
    }

    if (rtmIsMajorTimeStep(EXP8_M) &&
        EXP8_M->Timing.TaskCounters.TID[1] == 0) {
      /* Update for SimscapeSwlState: '<S204>/SWL_STATE_4' */
      inputs.mN = 2;
      inputs.mX = &EXP8_DW.SWL_STATE_4_Inputs[0];
      EXP8_DW.SWL_STATE_4_Inputs[0] = EXP8_B.INPUT_1_1_1[0];
      EXP8_DW.SWL_STATE_4_Inputs[1] = EXP8_B.INPUT_2_1_1[0];
      states.mN = 19;
      states.mX = &EXP8_DW.SWL_STATE_4_Discrete[0];
      tmp = swl_check((const Simulator *)EXP8_DW.SWL_STATE_4_SimulatorPtr,
                      &inputs, &states, EXP8_M->Timing.t[0],
                      (NeuDiagnosticManager *)EXP8_DW.SWL_STATE_4_DiagMgr);
      if (tmp) {
        tmp = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
        if (tmp) {
          char *msg_0;
          msg_0 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
            EXP8_DW.SWL_STATE_4_DiagTree);
          rtmSetErrorStatus(EXP8_M, msg_0);
        }
      }

      /* End of Update for SimscapeSwlState: '<S204>/SWL_STATE_4' */

      /* Update for SimscapeSwlState: '<S204>/SWL_STATE_3' */
      inputs_0.mN = 2;
      inputs_0.mX = &EXP8_DW.SWL_STATE_3_Inputs[0];
      EXP8_DW.SWL_STATE_3_Inputs[0] = EXP8_B.INPUT_3_1_1[0];
      EXP8_DW.SWL_STATE_3_Inputs[1] = EXP8_B.INPUT_4_1_1[0];
      states_0.mN = 19;
      states_0.mX = &EXP8_DW.SWL_STATE_3_Discrete[0];
      tmp = swl_check((const Simulator *)EXP8_DW.SWL_STATE_3_SimulatorPtr,
                      &inputs_0, &states_0, EXP8_M->Timing.t[0],
                      (NeuDiagnosticManager *)EXP8_DW.SWL_STATE_3_DiagMgr);
      if (tmp) {
        tmp = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
        if (tmp) {
          char *msg_1;
          msg_1 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
            EXP8_DW.SWL_STATE_3_DiagTree);
          rtmSetErrorStatus(EXP8_M, msg_1);
        }
      }

      /* End of Update for SimscapeSwlState: '<S204>/SWL_STATE_3' */

      /* Update for SimscapeSwlState: '<S204>/SWL_STATE_2' */
      inputs_1.mN = 2;
      inputs_1.mX = &EXP8_DW.SWL_STATE_2_Inputs[0];
      EXP8_DW.SWL_STATE_2_Inputs[0] = EXP8_B.INPUT_5_1_1[0];
      EXP8_DW.SWL_STATE_2_Inputs[1] = EXP8_B.INPUT_6_1_1[0];
      states_1.mN = 19;
      states_1.mX = &EXP8_DW.SWL_STATE_2_Discrete[0];
      tmp = swl_check((const Simulator *)EXP8_DW.SWL_STATE_2_SimulatorPtr,
                      &inputs_1, &states_1, EXP8_M->Timing.t[0],
                      (NeuDiagnosticManager *)EXP8_DW.SWL_STATE_2_DiagMgr);
      if (tmp) {
        tmp = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
        if (tmp) {
          char *msg_2;
          msg_2 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
            EXP8_DW.SWL_STATE_2_DiagTree);
          rtmSetErrorStatus(EXP8_M, msg_2);
        }
      }

      /* End of Update for SimscapeSwlState: '<S204>/SWL_STATE_2' */

      /* Update for SimscapeSwlState: '<S204>/SWL_STATE_1' */
      inputs_2.mN = 2;
      inputs_2.mX = &EXP8_DW.SWL_STATE_1_Inputs[0];
      EXP8_DW.SWL_STATE_1_Inputs[0] = EXP8_B.INPUT_7_1_1[0];
      EXP8_DW.SWL_STATE_1_Inputs[1] = EXP8_B.INPUT_8_1_1[0];
      states_2.mN = 19;
      states_2.mX = &EXP8_DW.SWL_STATE_1_Discrete[0];
      tmp = swl_check((const Simulator *)EXP8_DW.SWL_STATE_1_SimulatorPtr,
                      &inputs_2, &states_2, EXP8_M->Timing.t[0],
                      (NeuDiagnosticManager *)EXP8_DW.SWL_STATE_1_DiagMgr);
      if (tmp) {
        tmp = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
        if (tmp) {
          char *msg_3;
          msg_3 = rtw_diagnostics_msg((const NeuDiagnosticTree *)
            EXP8_DW.SWL_STATE_1_DiagTree);
          rtmSetErrorStatus(EXP8_M, msg_3);
        }
      }

      /* End of Update for SimscapeSwlState: '<S204>/SWL_STATE_1' */
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(EXP8_M)) {
    /* signal main to stop simulation */
    {                                  /* Sample time: [0.0s, 0.0s] */
      if ((rtmGetTFinal(EXP8_M)!=-1) &&
          !((rtmGetTFinal(EXP8_M)-(((EXP8_M->Timing.clockTick1+
               EXP8_M->Timing.clockTickH1* 4294967296.0)) * 0.001)) >
            (((EXP8_M->Timing.clockTick1+EXP8_M->Timing.clockTickH1*
               4294967296.0)) * 0.001) * (DBL_EPSILON))) {
        rtmSetErrorStatus(EXP8_M, "Simulation finished");
      }
    }

    rt_ertODEUpdateContinuousStates(&EXP8_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick0 and the high bits
     * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++EXP8_M->Timing.clockTick0)) {
      ++EXP8_M->Timing.clockTickH0;
    }

    EXP8_M->Timing.t[0] = rtsiGetSolverStopTime(&EXP8_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.001s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.001, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       * Timer of this task consists of two 32 bit unsigned integers.
       * The two integers represent the low bits Timing.clockTick1 and the high bits
       * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
       */
      EXP8_M->Timing.clockTick1++;
      if (!EXP8_M->Timing.clockTick1) {
        EXP8_M->Timing.clockTickH1++;
      }
    }

    rate_scheduler();
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void EXP8_derivatives(void)
{
  NeslSimulationData *simulationData;
  NeuDiagnosticManager *diagnosticManager;
  NeuDiagnosticTree *diagnosticTree;
  XDot_EXP8_T *_rtXdot;
  real_T tmp_1[24];
  real_T time;
  int32_T tmp_3;
  int_T tmp_2[7];
  boolean_T tmp;
  boolean_T tmp_0;
  _rtXdot = ((XDot_EXP8_T *) EXP8_M->derivs);

  /* Derivatives for SimscapeInputBlock: '<S204>/INPUT_9_1_1' */
  _rtXdot->EXP8PLANTANexusTrajectory_Plot_[0] =
    EXP8_X.EXP8PLANTANexusTrajectory_Plot_[1];
  _rtXdot->EXP8PLANTANexusTrajectory_Plot_[1] = ((EXP8_DW.INPUT_9_1_1_Discrete -
    EXP8_X.EXP8PLANTANexusTrajectory_Plot_[0]) * 100.0 - 2.0 *
    EXP8_X.EXP8PLANTANexusTrajectory_Plot_[1]) * 100.0;

  /* Derivatives for SimscapeInputBlock: '<S204>/INPUT_10_1_1' */
  _rtXdot->EXP8PLANTANexusTrajectory_Plo_j[0] =
    EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[1];
  _rtXdot->EXP8PLANTANexusTrajectory_Plo_j[1] = ((EXP8_DW.INPUT_10_1_1_Discrete
    - EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[0]) * 100.0 - 2.0 *
    EXP8_X.EXP8PLANTANexusTrajectory_Plo_j[1]) * 100.0;

  /* Derivatives for SimscapeExecutionBlock: '<S204>/STATE_1' */
  simulationData = (NeslSimulationData *)EXP8_DW.STATE_1_SimData;
  time = EXP8_M->Timing.t[0];
  simulationData->mData->mTime.mN = 1;
  simulationData->mData->mTime.mX = &time;
  simulationData->mData->mContStates.mN = 93;
  simulationData->mData->mContStates.mX =
    &EXP8_X.EXP8PLANTANexusx6_DOF_JointPxp[0];
  simulationData->mData->mDiscStates.mN = 0;
  simulationData->mData->mDiscStates.mX = &EXP8_DW.STATE_1_Discrete;
  simulationData->mData->mModeVector.mN = 0;
  simulationData->mData->mModeVector.mX = &EXP8_DW.STATE_1_Modes;
  tmp = false;
  simulationData->mData->mFoundZcEvents = tmp;
  tmp = rtmIsMajorTimeStep(EXP8_M);
  simulationData->mData->mIsMajorTimeStep = tmp;
  tmp_0 = false;
  simulationData->mData->mIsSolverAssertCheck = tmp_0;
  simulationData->mData->mIsSolverCheckingCIC = false;
  tmp_0 = rtsiIsSolverComputingJacobian(&EXP8_M->solverInfo);
  simulationData->mData->mIsComputingJacobian = tmp_0;
  simulationData->mData->mIsEvaluatingF0 = false;
  simulationData->mData->mIsSolverRequestingReset = false;
  simulationData->mData->mIsOkayToUpdateMode = tmp;
  tmp_2[0] = 0;
  tmp_1[0] = EXP8_B.INTERNAL_1_1_1[0];
  tmp_1[1] = EXP8_B.INTERNAL_1_1_1[1];
  tmp_1[2] = EXP8_B.INTERNAL_1_1_1[2];
  tmp_1[3] = EXP8_B.INTERNAL_1_1_1[3];
  tmp_2[1] = 4;
  tmp_1[4] = EXP8_B.INTERNAL_2_1_1[0];
  tmp_1[5] = EXP8_B.INTERNAL_2_1_1[1];
  tmp_1[6] = EXP8_B.INTERNAL_2_1_1[2];
  tmp_1[7] = EXP8_B.INTERNAL_2_1_1[3];
  tmp_2[2] = 8;
  tmp_1[8] = EXP8_B.INTERNAL_3_1_1[0];
  tmp_1[9] = EXP8_B.INTERNAL_3_1_1[1];
  tmp_1[10] = EXP8_B.INTERNAL_3_1_1[2];
  tmp_1[11] = EXP8_B.INTERNAL_3_1_1[3];
  tmp_2[3] = 12;
  tmp_1[12] = EXP8_B.INTERNAL_4_1_1[0];
  tmp_1[13] = EXP8_B.INTERNAL_4_1_1[1];
  tmp_1[14] = EXP8_B.INTERNAL_4_1_1[2];
  tmp_1[15] = EXP8_B.INTERNAL_4_1_1[3];
  tmp_2[4] = 16;
  tmp_1[16] = EXP8_B.INPUT_9_1_1[0];
  tmp_1[17] = EXP8_B.INPUT_9_1_1[1];
  tmp_1[18] = EXP8_B.INPUT_9_1_1[2];
  tmp_1[19] = EXP8_B.INPUT_9_1_1[3];
  tmp_2[5] = 20;
  tmp_1[20] = EXP8_B.INPUT_10_1_1[0];
  tmp_1[21] = EXP8_B.INPUT_10_1_1[1];
  tmp_1[22] = EXP8_B.INPUT_10_1_1[2];
  tmp_1[23] = EXP8_B.INPUT_10_1_1[3];
  tmp_2[6] = 24;
  simulationData->mData->mInputValues.mN = 24;
  simulationData->mData->mInputValues.mX = &tmp_1[0];
  simulationData->mData->mInputOffsets.mN = 7;
  simulationData->mData->mInputOffsets.mX = &tmp_2[0];
  simulationData->mData->mDx.mN = 93;
  simulationData->mData->mDx.mX = &_rtXdot->EXP8PLANTANexusx6_DOF_JointPxp[0];
  diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.STATE_1_DiagMgr;
  diagnosticTree = neu_diagnostic_manager_get_initial_tree(diagnosticManager);
  tmp_3 = ne_simulator_method((NeslSimulator *)EXP8_DW.STATE_1_Simulator,
    NESL_SIM_DERIVATIVES, simulationData, diagnosticManager);
  if (tmp_3 != 0) {
    tmp = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
    if (tmp) {
      char *msg;
      msg = rtw_diagnostics_msg(diagnosticTree);
      rtmSetErrorStatus(EXP8_M, msg);
    }
  }

  /* End of Derivatives for SimscapeExecutionBlock: '<S204>/STATE_1' */
}

/* Model initialize function */
void EXP8_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)EXP8_M, 0,
                sizeof(RT_MODEL_EXP8_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&EXP8_M->solverInfo, &EXP8_M->Timing.simTimeStep);
    rtsiSetTPtr(&EXP8_M->solverInfo, &rtmGetTPtr(EXP8_M));
    rtsiSetStepSizePtr(&EXP8_M->solverInfo, &EXP8_M->Timing.stepSize0);
    rtsiSetdXPtr(&EXP8_M->solverInfo, &EXP8_M->derivs);
    rtsiSetContStatesPtr(&EXP8_M->solverInfo, (real_T **) &EXP8_M->contStates);
    rtsiSetNumContStatesPtr(&EXP8_M->solverInfo, &EXP8_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&EXP8_M->solverInfo,
      &EXP8_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&EXP8_M->solverInfo,
      &EXP8_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&EXP8_M->solverInfo,
      &EXP8_M->periodicContStateRanges);
    rtsiSetErrorStatusPtr(&EXP8_M->solverInfo, (&rtmGetErrorStatus(EXP8_M)));
    rtsiSetRTModelPtr(&EXP8_M->solverInfo, EXP8_M);
  }

  rtsiSetSimTimeStep(&EXP8_M->solverInfo, MAJOR_TIME_STEP);
  EXP8_M->intgData.y = EXP8_M->odeY;
  EXP8_M->intgData.f[0] = EXP8_M->odeF[0];
  EXP8_M->intgData.f[1] = EXP8_M->odeF[1];
  EXP8_M->intgData.f[2] = EXP8_M->odeF[2];
  EXP8_M->contStates = ((X_EXP8_T *) &EXP8_X);
  rtsiSetSolverData(&EXP8_M->solverInfo, (void *)&EXP8_M->intgData);
  rtsiSetSolverName(&EXP8_M->solverInfo,"ode3");
  rtmSetTPtr(EXP8_M, &EXP8_M->Timing.tArray[0]);
  rtmSetTFinal(EXP8_M, 5.0);
  EXP8_M->Timing.stepSize0 = 0.001;

  /* Setup for data logging */
  {
    static RTWLogInfo rt_DataLoggingInfo;
    rt_DataLoggingInfo.loggingInterval = (NULL);
    EXP8_M->rtwLogInfo = &rt_DataLoggingInfo;
  }

  /* Setup for data logging */
  {
    rtliSetLogXSignalInfo(EXP8_M->rtwLogInfo, (NULL));
    rtliSetLogXSignalPtrs(EXP8_M->rtwLogInfo, (NULL));
    rtliSetLogT(EXP8_M->rtwLogInfo, "tout");
    rtliSetLogX(EXP8_M->rtwLogInfo, "");
    rtliSetLogXFinal(EXP8_M->rtwLogInfo, "");
    rtliSetLogVarNameModifier(EXP8_M->rtwLogInfo, "rt_");
    rtliSetLogFormat(EXP8_M->rtwLogInfo, 4);
    rtliSetLogMaxRows(EXP8_M->rtwLogInfo, 0);
    rtliSetLogDecimation(EXP8_M->rtwLogInfo, 1);
    rtliSetLogY(EXP8_M->rtwLogInfo, "");
    rtliSetLogYSignalInfo(EXP8_M->rtwLogInfo, (NULL));
    rtliSetLogYSignalPtrs(EXP8_M->rtwLogInfo, (NULL));
  }

  /* block I/O */
  (void) memset(((void *) &EXP8_B), 0,
                sizeof(B_EXP8_T));

  /* states (continuous) */
  {
    (void) memset((void *)&EXP8_X, 0,
                  sizeof(X_EXP8_T));
  }

  /* states (dwork) */
  (void) memset((void *)&EXP8_DW, 0,
                sizeof(DW_EXP8_T));

  /* Matfile logging */
  rt_StartDataLoggingWithStartTime(EXP8_M->rtwLogInfo, 0.0, rtmGetTFinal(EXP8_M),
    EXP8_M->Timing.stepSize0, (&rtmGetErrorStatus(EXP8_M)));

  {
    NeModelParameters modelParameters;
    NeModelParameters modelParameters_0;
    NeslSimulationData *tmp_1;
    NeslSimulator *tmp;
    NeuDiagnosticManager *diagnosticManager;
    NeuDiagnosticTree *diagnosticTree;
    NeuDiagnosticTree *diagnosticTree_0;
    NeuDiagnosticTree *tmp_4;
    Simulator *tmp_5;
    real_T tmp_2;
    int32_T tmp_3;
    boolean_T tmp_0;

    /* Start for SimscapeExecutionBlock: '<S204>/STATE_1' */
    tmp = nesl_lease_simulator(
      "EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration_1", 0, 0);
    EXP8_DW.STATE_1_Simulator = (void *)tmp;
    tmp_0 = pointer_is_null(EXP8_DW.STATE_1_Simulator);
    if (tmp_0) {
      EXP8_33b6ee44_1_gateway();
      tmp = nesl_lease_simulator(
        "EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration_1", 0,
        0);
      EXP8_DW.STATE_1_Simulator = (void *)tmp;
    }

    tmp_1 = nesl_create_simulation_data();
    EXP8_DW.STATE_1_SimData = (void *)tmp_1;
    diagnosticManager = rtw_create_diagnostics();
    EXP8_DW.STATE_1_DiagMgr = (void *)diagnosticManager;
    modelParameters.mSolverType = NE_SOLVER_TYPE_DAE;
    modelParameters.mSolverTolerance = 0.001;
    modelParameters.mVariableStepSolver = false;
    modelParameters.mIsUsingODEN = false;
    modelParameters.mFixedStepSize = 0.001;
    modelParameters.mStartTime = 0.0;
    modelParameters.mLoadInitialState = false;
    modelParameters.mUseSimState = false;
    modelParameters.mLinTrimCompile = false;
    modelParameters.mLoggingMode = SSC_LOGGING_NONE;
    modelParameters.mRTWModifiedTimeStamp = 5.77812627E+8;
    modelParameters.mZcDisabled = false;
    tmp_2 = 0.001;
    modelParameters.mSolverTolerance = tmp_2;
    tmp_2 = 0.001;
    modelParameters.mFixedStepSize = tmp_2;
    tmp_0 = false;
    modelParameters.mVariableStepSolver = tmp_0;
    tmp_0 = false;
    modelParameters.mIsUsingODEN = tmp_0;
    modelParameters.mLoadInitialState = false;
    modelParameters.mZcDisabled = true;
    diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.STATE_1_DiagMgr;
    diagnosticTree = neu_diagnostic_manager_get_initial_tree(diagnosticManager);
    tmp_3 = nesl_initialize_simulator((NeslSimulator *)EXP8_DW.STATE_1_Simulator,
      &modelParameters, diagnosticManager);
    if (tmp_3 != 0) {
      tmp_0 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
      if (tmp_0) {
        char *msg;
        msg = rtw_diagnostics_msg(diagnosticTree);
        rtmSetErrorStatus(EXP8_M, msg);
      }
    }

    /* End of Start for SimscapeExecutionBlock: '<S204>/STATE_1' */

    /* Start for SimscapeExecutionBlock: '<S204>/OUTPUT_1_0' */
    tmp = nesl_lease_simulator(
      "EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration_1", 1, 0);
    EXP8_DW.OUTPUT_1_0_Simulator = (void *)tmp;
    tmp_0 = pointer_is_null(EXP8_DW.OUTPUT_1_0_Simulator);
    if (tmp_0) {
      EXP8_33b6ee44_1_gateway();
      tmp = nesl_lease_simulator(
        "EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration_1", 1,
        0);
      EXP8_DW.OUTPUT_1_0_Simulator = (void *)tmp;
    }

    tmp_1 = nesl_create_simulation_data();
    EXP8_DW.OUTPUT_1_0_SimData = (void *)tmp_1;
    diagnosticManager = rtw_create_diagnostics();
    EXP8_DW.OUTPUT_1_0_DiagMgr = (void *)diagnosticManager;
    modelParameters_0.mSolverType = NE_SOLVER_TYPE_DAE;
    modelParameters_0.mSolverTolerance = 0.001;
    modelParameters_0.mVariableStepSolver = false;
    modelParameters_0.mIsUsingODEN = false;
    modelParameters_0.mFixedStepSize = 0.001;
    modelParameters_0.mStartTime = 0.0;
    modelParameters_0.mLoadInitialState = false;
    modelParameters_0.mUseSimState = false;
    modelParameters_0.mLinTrimCompile = false;
    modelParameters_0.mLoggingMode = SSC_LOGGING_NONE;
    modelParameters_0.mRTWModifiedTimeStamp = 5.77812627E+8;
    modelParameters_0.mZcDisabled = false;
    tmp_2 = 0.001;
    modelParameters_0.mSolverTolerance = tmp_2;
    tmp_2 = 0.001;
    modelParameters_0.mFixedStepSize = tmp_2;
    tmp_0 = false;
    modelParameters_0.mVariableStepSolver = tmp_0;
    tmp_0 = false;
    modelParameters_0.mIsUsingODEN = tmp_0;
    modelParameters_0.mLoadInitialState = false;
    modelParameters_0.mZcDisabled = true;
    diagnosticManager = (NeuDiagnosticManager *)EXP8_DW.OUTPUT_1_0_DiagMgr;
    diagnosticTree_0 = neu_diagnostic_manager_get_initial_tree(diagnosticManager);
    tmp_3 = nesl_initialize_simulator((NeslSimulator *)
      EXP8_DW.OUTPUT_1_0_Simulator, &modelParameters_0, diagnosticManager);
    if (tmp_3 != 0) {
      tmp_0 = error_buffer_is_empty(rtmGetErrorStatus(EXP8_M));
      if (tmp_0) {
        char *msg_0;
        msg_0 = rtw_diagnostics_msg(diagnosticTree_0);
        rtmSetErrorStatus(EXP8_M, msg_0);
      }
    }

    /* End of Start for SimscapeExecutionBlock: '<S204>/OUTPUT_1_0' */

    /* Start for If: '<S80>/If' */
    EXP8_DW.If_ActiveSubsystem = -1;

    /* Start for RateTransition: '<S87>/Rate Transition' */
    EXP8_B.RateTransition = EXP8_P.RateTransition_InitialCondition;

    /* Start for RateTransition: '<S88>/Rate Transition' */
    EXP8_B.RateTransition_a = EXP8_P.RateTransition_InitialConditi_n;

    /* Start for RateTransition: '<S89>/Rate Transition' */
    EXP8_B.RateTransition_p = EXP8_P.RateTransition_InitialConditi_l;

    /* Start for RateTransition: '<S90>/Rate Transition' */
    EXP8_B.RateTransition_i = EXP8_P.RateTransition_InitialConditi_f;

    /* Start for SimscapeSwlState: '<S204>/SWL_STATE_4' */
    diagnosticManager = rtw_create_diagnostics();
    EXP8_DW.SWL_STATE_4_DiagMgr = (void *)diagnosticManager;
    tmp_4 = neu_diagnostic_manager_get_initial_tree((NeuDiagnosticManager *)
      EXP8_DW.SWL_STATE_4_DiagMgr);
    EXP8_DW.SWL_STATE_4_DiagTree = (void *)tmp_4;
    tmp_5 = EXP8_33b6ee44_4_simulator_create();
    EXP8_DW.SWL_STATE_4_SimulatorPtr = (void *)tmp_5;

    /* Start for SimscapeSwlState: '<S204>/SWL_STATE_3' */
    diagnosticManager = rtw_create_diagnostics();
    EXP8_DW.SWL_STATE_3_DiagMgr = (void *)diagnosticManager;
    tmp_4 = neu_diagnostic_manager_get_initial_tree((NeuDiagnosticManager *)
      EXP8_DW.SWL_STATE_3_DiagMgr);
    EXP8_DW.SWL_STATE_3_DiagTree = (void *)tmp_4;
    tmp_5 = EXP8_33b6ee44_3_simulator_create();
    EXP8_DW.SWL_STATE_3_SimulatorPtr = (void *)tmp_5;

    /* Start for SimscapeSwlState: '<S204>/SWL_STATE_2' */
    diagnosticManager = rtw_create_diagnostics();
    EXP8_DW.SWL_STATE_2_DiagMgr = (void *)diagnosticManager;
    tmp_4 = neu_diagnostic_manager_get_initial_tree((NeuDiagnosticManager *)
      EXP8_DW.SWL_STATE_2_DiagMgr);
    EXP8_DW.SWL_STATE_2_DiagTree = (void *)tmp_4;
    tmp_5 = EXP8_33b6ee44_2_simulator_create();
    EXP8_DW.SWL_STATE_2_SimulatorPtr = (void *)tmp_5;

    /* Start for SimscapeSwlState: '<S204>/SWL_STATE_1' */
    diagnosticManager = rtw_create_diagnostics();
    EXP8_DW.SWL_STATE_1_DiagMgr = (void *)diagnosticManager;
    tmp_4 = neu_diagnostic_manager_get_initial_tree((NeuDiagnosticManager *)
      EXP8_DW.SWL_STATE_1_DiagMgr);
    EXP8_DW.SWL_STATE_1_DiagTree = (void *)tmp_4;
    tmp_5 = EXP8_33b6ee44_1_simulator_create();
    EXP8_DW.SWL_STATE_1_SimulatorPtr = (void *)tmp_5;
  }

  EXP8_PrevZCX.TriggeredSubsystem_Trig_ZCE_e = UNINITIALIZED_ZCSIG;
  EXP8_PrevZCX.DropChannel_Trig_ZCE_b = UNINITIALIZED_ZCSIG;
  EXP8_PrevZCX.TriggeredSubsystem_Trig_ZCE_j = UNINITIALIZED_ZCSIG;
  EXP8_PrevZCX.DropChannel_Trig_ZCE = UNINITIALIZED_ZCSIG;
  EXP8_PrevZCX.TriggeredSubsystem_Trig_ZCE = UNINITIALIZED_ZCSIG;
  EXP8_PrevZCX.Subsystem_b.Subsystem_Trig_ZCE = UNINITIALIZED_ZCSIG;
  EXP8_PrevZCX.Subsystem.Subsystem_Trig_ZCE = UNINITIALIZED_ZCSIG;

  {
    static const uint32_T tmp[625] = { 5489U, 1301868182U, 2938499221U,
      2950281878U, 1875628136U, 751856242U, 944701696U, 2243192071U, 694061057U,
      219885934U, 2066767472U, 3182869408U, 485472502U, 2336857883U, 1071588843U,
      3418470598U, 951210697U, 3693558366U, 2923482051U, 1793174584U,
      2982310801U, 1586906132U, 1951078751U, 1808158765U, 1733897588U,
      431328322U, 4202539044U, 530658942U, 1714810322U, 3025256284U, 3342585396U,
      1937033938U, 2640572511U, 1654299090U, 3692403553U, 4233871309U,
      3497650794U, 862629010U, 2943236032U, 2426458545U, 1603307207U,
      1133453895U, 3099196360U, 2208657629U, 2747653927U, 931059398U, 761573964U,
      3157853227U, 785880413U, 730313442U, 124945756U, 2937117055U, 3295982469U,
      1724353043U, 3021675344U, 3884886417U, 4010150098U, 4056961966U,
      699635835U, 2681338818U, 1339167484U, 720757518U, 2800161476U, 2376097373U,
      1532957371U, 3902664099U, 1238982754U, 3725394514U, 3449176889U,
      3570962471U, 4287636090U, 4087307012U, 3603343627U, 202242161U,
      2995682783U, 1620962684U, 3704723357U, 371613603U, 2814834333U,
      2111005706U, 624778151U, 2094172212U, 4284947003U, 1211977835U, 991917094U,
      1570449747U, 2962370480U, 1259410321U, 170182696U, 146300961U, 2836829791U,
      619452428U, 2723670296U, 1881399711U, 1161269684U, 1675188680U,
      4132175277U, 780088327U, 3409462821U, 1036518241U, 1834958505U,
      3048448173U, 161811569U, 618488316U, 44795092U, 3918322701U, 1924681712U,
      3239478144U, 383254043U, 4042306580U, 2146983041U, 3992780527U,
      3518029708U, 3545545436U, 3901231469U, 1896136409U, 2028528556U,
      2339662006U, 501326714U, 2060962201U, 2502746480U, 561575027U, 581893337U,
      3393774360U, 1778912547U, 3626131687U, 2175155826U, 319853231U, 986875531U,
      819755096U, 2915734330U, 2688355739U, 3482074849U, 2736559U, 2296975761U,
      1029741190U, 2876812646U, 690154749U, 579200347U, 4027461746U, 1285330465U,
      2701024045U, 4117700889U, 759495121U, 3332270341U, 2313004527U,
      2277067795U, 4131855432U, 2722057515U, 1264804546U, 3848622725U,
      2211267957U, 4100593547U, 959123777U, 2130745407U, 3194437393U, 486673947U,
      1377371204U, 17472727U, 352317554U, 3955548058U, 159652094U, 1232063192U,
      3835177280U, 49423123U, 3083993636U, 733092U, 2120519771U, 2573409834U,
      1112952433U, 3239502554U, 761045320U, 1087580692U, 2540165110U, 641058802U,
      1792435497U, 2261799288U, 1579184083U, 627146892U, 2165744623U,
      2200142389U, 2167590760U, 2381418376U, 1793358889U, 3081659520U,
      1663384067U, 2009658756U, 2689600308U, 739136266U, 2304581039U,
      3529067263U, 591360555U, 525209271U, 3131882996U, 294230224U, 2076220115U,
      3113580446U, 1245621585U, 1386885462U, 3203270426U, 123512128U, 12350217U,
      354956375U, 4282398238U, 3356876605U, 3888857667U, 157639694U, 2616064085U,
      1563068963U, 2762125883U, 4045394511U, 4180452559U, 3294769488U,
      1684529556U, 1002945951U, 3181438866U, 22506664U, 691783457U, 2685221343U,
      171579916U, 3878728600U, 2475806724U, 2030324028U, 3331164912U,
      1708711359U, 1970023127U, 2859691344U, 2588476477U, 2748146879U,
      136111222U, 2967685492U, 909517429U, 2835297809U, 3206906216U, 3186870716U,
      341264097U, 2542035121U, 3353277068U, 548223577U, 3170936588U, 1678403446U,
      297435620U, 2337555430U, 466603495U, 1132321815U, 1208589219U, 696392160U,
      894244439U, 2562678859U, 470224582U, 3306867480U, 201364898U, 2075966438U,
      1767227936U, 2929737987U, 3674877796U, 2654196643U, 3692734598U,
      3528895099U, 2796780123U, 3048728353U, 842329300U, 191554730U, 2922459673U,
      3489020079U, 3979110629U, 1022523848U, 2202932467U, 3583655201U,
      3565113719U, 587085778U, 4176046313U, 3013713762U, 950944241U, 396426791U,
      3784844662U, 3477431613U, 3594592395U, 2782043838U, 3392093507U,
      3106564952U, 2829419931U, 1358665591U, 2206918825U, 3170783123U, 31522386U,
      2988194168U, 1782249537U, 1105080928U, 843500134U, 1225290080U,
      1521001832U, 3605886097U, 2802786495U, 2728923319U, 3996284304U,
      903417639U, 1171249804U, 1020374987U, 2824535874U, 423621996U, 1988534473U,
      2493544470U, 1008604435U, 1756003503U, 1488867287U, 1386808992U,
      732088248U, 1780630732U, 2482101014U, 976561178U, 1543448953U, 2602866064U,
      2021139923U, 1952599828U, 2360242564U, 2117959962U, 2753061860U,
      2388623612U, 4138193781U, 2962920654U, 2284970429U, 766920861U,
      3457264692U, 2879611383U, 815055854U, 2332929068U, 1254853997U,
      3740375268U, 3799380844U, 4091048725U, 2006331129U, 1982546212U,
      686850534U, 1907447564U, 2682801776U, 2780821066U, 998290361U, 1342433871U,
      4195430425U, 607905174U, 3902331779U, 2454067926U, 1708133115U,
      1170874362U, 2008609376U, 3260320415U, 2211196135U, 433538229U,
      2728786374U, 2189520818U, 262554063U, 1182318347U, 3710237267U,
      1221022450U, 715966018U, 2417068910U, 2591870721U, 2870691989U,
      3418190842U, 4238214053U, 1540704231U, 1575580968U, 2095917976U,
      4078310857U, 2313532447U, 2110690783U, 4056346629U, 4061784526U,
      1123218514U, 551538993U, 597148360U, 4120175196U, 3581618160U, 3181170517U,
      422862282U, 3227524138U, 1713114790U, 662317149U, 1230418732U, 928171837U,
      1324564878U, 1928816105U, 1786535431U, 2878099422U, 3290185549U,
      539474248U, 1657512683U, 552370646U, 1671741683U, 3655312128U, 1552739510U,
      2605208763U, 1441755014U, 181878989U, 3124053868U, 1447103986U,
      3183906156U, 1728556020U, 3502241336U, 3055466967U, 1013272474U,
      818402132U, 1715099063U, 2900113506U, 397254517U, 4194863039U, 1009068739U,
      232864647U, 2540223708U, 2608288560U, 2415367765U, 478404847U, 3455100648U,
      3182600021U, 2115988978U, 434269567U, 4117179324U, 3461774077U, 887256537U,
      3545801025U, 286388911U, 3451742129U, 1981164769U, 786667016U, 3310123729U,
      3097811076U, 2224235657U, 2959658883U, 3370969234U, 2514770915U,
      3345656436U, 2677010851U, 2206236470U, 271648054U, 2342188545U,
      4292848611U, 3646533909U, 3754009956U, 3803931226U, 4160647125U,
      1477814055U, 4043852216U, 1876372354U, 3133294443U, 3871104810U,
      3177020907U, 2074304428U, 3479393793U, 759562891U, 164128153U, 1839069216U,
      2114162633U, 3989947309U, 3611054956U, 1333547922U, 835429831U, 494987340U,
      171987910U, 1252001001U, 370809172U, 3508925425U, 2535703112U, 1276855041U,
      1922855120U, 835673414U, 3030664304U, 613287117U, 171219893U, 3423096126U,
      3376881639U, 2287770315U, 1658692645U, 1262815245U, 3957234326U,
      1168096164U, 2968737525U, 2655813712U, 2132313144U, 3976047964U,
      326516571U, 353088456U, 3679188938U, 3205649712U, 2654036126U, 1249024881U,
      880166166U, 691800469U, 2229503665U, 1673458056U, 4032208375U, 1851778863U,
      2563757330U, 376742205U, 1794655231U, 340247333U, 1505873033U, 396524441U,
      879666767U, 3335579166U, 3260764261U, 3335999539U, 506221798U, 4214658741U,
      975887814U, 2080536343U, 3360539560U, 571586418U, 138896374U, 4234352651U,
      2737620262U, 3928362291U, 1516365296U, 38056726U, 3599462320U, 3585007266U,
      3850961033U, 471667319U, 1536883193U, 2310166751U, 1861637689U,
      2530999841U, 4139843801U, 2710569485U, 827578615U, 2012334720U,
      2907369459U, 3029312804U, 2820112398U, 1965028045U, 35518606U, 2478379033U,
      643747771U, 1924139484U, 4123405127U, 3811735531U, 3429660832U,
      3285177704U, 1948416081U, 1311525291U, 1183517742U, 1739192232U,
      3979815115U, 2567840007U, 4116821529U, 213304419U, 4125718577U,
      1473064925U, 2442436592U, 1893310111U, 4195361916U, 3747569474U,
      828465101U, 2991227658U, 750582866U, 1205170309U, 1409813056U, 678418130U,
      1171531016U, 3821236156U, 354504587U, 4202874632U, 3882511497U,
      1893248677U, 1903078632U, 26340130U, 2069166240U, 3657122492U, 3725758099U,
      831344905U, 811453383U, 3447711422U, 2434543565U, 4166886888U, 3358210805U,
      4142984013U, 2988152326U, 3527824853U, 982082992U, 2809155763U, 190157081U,
      3340214818U, 2365432395U, 2548636180U, 2894533366U, 3474657421U,
      2372634704U, 2845748389U, 43024175U, 2774226648U, 1987702864U, 3186502468U,
      453610222U, 4204736567U, 1392892630U, 2471323686U, 2470534280U,
      3541393095U, 4269885866U, 3909911300U, 759132955U, 1482612480U, 667715263U,
      1795580598U, 2337923983U, 3390586366U, 581426223U, 1515718634U, 476374295U,
      705213300U, 363062054U, 2084697697U, 2407503428U, 2292957699U, 2426213835U,
      2199989172U, 1987356470U, 4026755612U, 2147252133U, 270400031U,
      1367820199U, 2369854699U, 2844269403U, 79981964U, 624U };

    /* InitializeConditions for DiscretePulseGenerator: '<S11>/BASE CLOCK T' */
    EXP8_DW.clockTickCounter = 0;

    /* InitializeConditions for UnitDelay: '<S38>/Unit Delay' */
    EXP8_DW.UnitDelay_DSTATE = EXP8_P.EdgeDetector6_ic;

    /* InitializeConditions for UnitDelay: '<S41>/Unit Delay' */
    EXP8_DW.UnitDelay_DSTATE_a = EXP8_P.EdgeDetector7_ic;

    /* InitializeConditions for UnitDelay: '<S44>/Unit Delay' */
    EXP8_DW.UnitDelay_DSTATE_h = EXP8_P.EdgeDetector8_ic;

    /* InitializeConditions for UnitDelay: '<S35>/Unit Delay' */
    EXP8_DW.UnitDelay_DSTATE_i = EXP8_P.EdgeDetector5_ic;

    /* InitializeConditions for UnitDelay: '<S26>/Unit Delay' */
    EXP8_DW.UnitDelay_DSTATE_o = EXP8_P.EdgeDetector2_ic;

    /* InitializeConditions for UnitDelay: '<S29>/Unit Delay' */
    EXP8_DW.UnitDelay_DSTATE_p = EXP8_P.EdgeDetector3_ic;

    /* InitializeConditions for UnitDelay: '<S32>/Unit Delay' */
    EXP8_DW.UnitDelay_DSTATE_c = EXP8_P.EdgeDetector4_ic;

    /* InitializeConditions for UnitDelay: '<S23>/Unit Delay' */
    EXP8_DW.UnitDelay_DSTATE_d = EXP8_P.EdgeDetector1_ic;

    /* InitializeConditions for UnitDelay: '<S112>/UD' */
    EXP8_DW.UD_DSTATE = EXP8_P.Difference_ICPrevInput;

    /* InitializeConditions for DiscreteStateSpace: '<S93>/Internal' */
    EXP8_DW.Internal_DSTATE = EXP8_P.Internal_InitialCondition;

    /* InitializeConditions for UnitDelay: '<S138>/UD' */
    EXP8_DW.UD_DSTATE_o = EXP8_P.Difference_ICPrevInput_n;

    /* InitializeConditions for DiscreteStateSpace: '<S119>/Internal' */
    EXP8_DW.Internal_DSTATE_d = EXP8_P.Internal_InitialCondition_d;

    /* InitializeConditions for UnitDelay: '<S164>/UD' */
    EXP8_DW.UD_DSTATE_e = EXP8_P.Difference_ICPrevInput_g;

    /* InitializeConditions for DiscreteStateSpace: '<S145>/Internal' */
    EXP8_DW.Internal_DSTATE_o = EXP8_P.Internal_InitialCondition_h;

    /* InitializeConditions for UnitDelay: '<S190>/UD' */
    EXP8_DW.UD_DSTATE_b = EXP8_P.Difference_ICPrevInput_j;

    /* InitializeConditions for DiscreteStateSpace: '<S171>/Internal' */
    EXP8_DW.Internal_DSTATE_h = EXP8_P.Internal_InitialCondition_k;

    /* InitializeConditions for S-Function (sdspunwrap2): '<S51>/Unwrap' */
    EXP8_DW.Unwrap_FirstStep = true;
    EXP8_DW.Unwrap_Cumsum = 0.0;

    /* InitializeConditions for RateTransition: '<S87>/Rate Transition' */
    EXP8_DW.RateTransition_Buffer0 = EXP8_P.RateTransition_InitialCondition;

    /* InitializeConditions for UnitDelay: '<S116>/UD' */
    EXP8_DW.UD_DSTATE_a = EXP8_P.DiscreteDerivative_ICPrevScaled;

    /* InitializeConditions for DiscreteIntegrator: '<S94>/Discrete-Time Integrator1' */
    EXP8_DW.DiscreteTimeIntegrator1_DSTATE = EXP8_P.DiscreteTimeIntegrator1_IC;

    /* InitializeConditions for RateTransition: '<S88>/Rate Transition' */
    EXP8_DW.RateTransition_Buffer0_i = EXP8_P.RateTransition_InitialConditi_n;

    /* InitializeConditions for UnitDelay: '<S142>/UD' */
    EXP8_DW.UD_DSTATE_bz = EXP8_P.DiscreteDerivative_ICPrevScal_i;

    /* InitializeConditions for DiscreteIntegrator: '<S120>/Discrete-Time Integrator1' */
    EXP8_DW.DiscreteTimeIntegrator1_DSTAT_a =
      EXP8_P.DiscreteTimeIntegrator1_IC_m;

    /* InitializeConditions for RateTransition: '<S89>/Rate Transition' */
    EXP8_DW.RateTransition_Buffer0_d = EXP8_P.RateTransition_InitialConditi_l;

    /* InitializeConditions for UnitDelay: '<S168>/UD' */
    EXP8_DW.UD_DSTATE_o3 = EXP8_P.DiscreteDerivative_ICPrevScal_f;

    /* InitializeConditions for DiscreteIntegrator: '<S146>/Discrete-Time Integrator1' */
    EXP8_DW.DiscreteTimeIntegrator1_DSTAT_j =
      EXP8_P.DiscreteTimeIntegrator1_IC_l;

    /* InitializeConditions for RateTransition: '<S90>/Rate Transition' */
    EXP8_DW.RateTransition_Buffer0_dj = EXP8_P.RateTransition_InitialConditi_f;

    /* InitializeConditions for UnitDelay: '<S194>/UD' */
    EXP8_DW.UD_DSTATE_l = EXP8_P.DiscreteDerivative_ICPrevScal_e;

    /* InitializeConditions for DiscreteIntegrator: '<S172>/Discrete-Time Integrator1' */
    EXP8_DW.DiscreteTimeIntegrator1_DSTA_jd =
      EXP8_P.DiscreteTimeIntegrator1_IC_f;

    /* SystemInitialize for Triggered SubSystem: '<S205>/Drop Channel' */
    /* SystemInitialize for MATLAB Function: '<S206>/MATLAB Function' */
    EXP8_MATLABFunction_Init(&EXP8_DW.sf_MATLABFunction_ap);

    /* Start for MATLABSystem: '<S206>/Bernoulli Binary Generator' */
    EXP8_DW.state_not_empty = true;
    EXP8_DW.method = 7U;
    EXP8_DW.method_not_empty = true;
    memcpy(&EXP8_DW.state[0], &tmp[0], 625U * sizeof(uint32_T));
    EXP8_DW.seed_not_empty = true;
    EXP8_DW.state_not_empty_a = true;
    EXP8_DW.seed = 1144108930U;
    EXP8_DW.method_not_empty_d = true;
    EXP8_DW.state_not_empty_m2 = true;
    EXP8_DW.state_l[0] = 362436069U;
    EXP8_DW.state_b[0] = 362436069U;
    EXP8_DW.state_l[1] = 521288629U;
    EXP8_DW.state_b[1] = 521288629U;
    EXP8_DW.state_not_empty_m = true;
    EXP8_DW.objisempty = true;
    EXP8_DW.obj.isInitialized = 1;
    EXP8_rng_b(4050.0);

    /* InitializeConditions for MATLABSystem: '<S206>/Bernoulli Binary Generator' */
    EXP8_rng_b(4050.0);

    /* SystemInitialize for MATLABSystem: '<S206>/Bernoulli Binary Generator' incorporates:
     *  Outport: '<S206>/DROP'
     */
    EXP8_B.BernoulliBinaryGenerator = EXP8_P.DROP_Y0_h;

    /* SystemInitialize for Outport: '<S206>/EV_DROP' */
    EXP8_B.sf_MATLABFunction_ap.TRIG = EXP8_P.EV_DROP_Y0_k;

    /* End of SystemInitialize for SubSystem: '<S205>/Drop Channel' */

    /* SystemInitialize for Enabled SubSystem: '<S38>/POSITIVE Edge' */
    EXP8_POSITIVEEdge_Init(&EXP8_B.POSITIVEEdge_d, &EXP8_P.POSITIVEEdge_d);

    /* End of SystemInitialize for SubSystem: '<S38>/POSITIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S38>/NEGATIVE Edge' */
    EXP8_NEGATIVEEdge_Init(&EXP8_B.NEGATIVEEdge_dn, &EXP8_P.NEGATIVEEdge_dn);

    /* End of SystemInitialize for SubSystem: '<S38>/NEGATIVE Edge' */

    /* SystemInitialize for Triggered SubSystem: '<S18>/Drop Channel' */
    /* SystemInitialize for MATLAB Function: '<S19>/MATLAB Function' */
    EXP8_MATLABFunction_Init(&EXP8_DW.sf_MATLABFunction_a);

    /* Start for MATLABSystem: '<S19>/Bernoulli Binary Generator' */
    EXP8_DW.state_not_empty_e = true;
    EXP8_DW.method_f = 7U;
    EXP8_DW.method_not_empty_e = true;
    memcpy(&EXP8_DW.state_bh[0], &tmp[0], 625U * sizeof(uint32_T));
    EXP8_DW.seed_not_empty_d = true;
    EXP8_DW.state_not_empty_p = true;
    EXP8_DW.seed_l = 1144108930U;
    EXP8_DW.method_not_empty_a = true;
    EXP8_DW.state_not_empty_n = true;
    EXP8_DW.state_c[0] = 362436069U;
    EXP8_DW.state_n[0] = 362436069U;
    EXP8_DW.state_c[1] = 521288629U;
    EXP8_DW.state_n[1] = 521288629U;
    EXP8_DW.state_not_empty_d = true;
    EXP8_DW.objisempty_h = true;
    EXP8_DW.obj_e.isInitialized = 1;
    EXP8_rng(6000.0);

    /* InitializeConditions for MATLABSystem: '<S19>/Bernoulli Binary Generator' */
    EXP8_rng(6000.0);

    /* SystemInitialize for MATLABSystem: '<S19>/Bernoulli Binary Generator' incorporates:
     *  Outport: '<S19>/DROP'
     */
    EXP8_B.BernoulliBinaryGenerator_b = EXP8_P.DROP_Y0;

    /* SystemInitialize for Outport: '<S19>/EV_DROP' */
    EXP8_B.sf_MATLABFunction_a.TRIG = EXP8_P.EV_DROP_Y0;

    /* End of SystemInitialize for SubSystem: '<S18>/Drop Channel' */

    /* SystemInitialize for Enabled SubSystem: '<S41>/POSITIVE Edge' */
    EXP8_POSITIVEEdge_Init(&EXP8_B.POSITIVEEdge_hs, &EXP8_P.POSITIVEEdge_hs);

    /* End of SystemInitialize for SubSystem: '<S41>/POSITIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S41>/NEGATIVE Edge' */
    EXP8_NEGATIVEEdge_Init(&EXP8_B.NEGATIVEEdge_o5, &EXP8_P.NEGATIVEEdge_o5);

    /* End of SystemInitialize for SubSystem: '<S41>/NEGATIVE Edge' */

    /* SystemInitialize for MATLAB Function: '<S18>/MATLAB Function' */
    EXP8_MATLABFunction_e_Init(&EXP8_DW.sf_MATLABFunction);

    /* SystemInitialize for Enabled SubSystem: '<S44>/POSITIVE Edge' */
    EXP8_POSITIVEEdge_Init(&EXP8_B.POSITIVEEdge_k, &EXP8_P.POSITIVEEdge_k);

    /* End of SystemInitialize for SubSystem: '<S44>/POSITIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S44>/NEGATIVE Edge' */
    EXP8_NEGATIVEEdge_Init(&EXP8_B.NEGATIVEEdge_dv, &EXP8_P.NEGATIVEEdge_dv);

    /* End of SystemInitialize for SubSystem: '<S44>/NEGATIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S35>/POSITIVE Edge' */
    EXP8_POSITIVEEdge_Init(&EXP8_B.POSITIVEEdge_h, &EXP8_P.POSITIVEEdge_h);

    /* End of SystemInitialize for SubSystem: '<S35>/POSITIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S35>/NEGATIVE Edge' */
    EXP8_NEGATIVEEdge_Init(&EXP8_B.NEGATIVEEdge_h, &EXP8_P.NEGATIVEEdge_h);

    /* End of SystemInitialize for SubSystem: '<S35>/NEGATIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S26>/POSITIVE Edge' */
    EXP8_POSITIVEEdge_Init(&EXP8_B.POSITIVEEdge_p, &EXP8_P.POSITIVEEdge_p);

    /* End of SystemInitialize for SubSystem: '<S26>/POSITIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S26>/NEGATIVE Edge' */
    EXP8_NEGATIVEEdge_Init(&EXP8_B.NEGATIVEEdge_o, &EXP8_P.NEGATIVEEdge_o);

    /* End of SystemInitialize for SubSystem: '<S26>/NEGATIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S29>/POSITIVE Edge' */
    EXP8_POSITIVEEdge_Init(&EXP8_B.POSITIVEEdge_o, &EXP8_P.POSITIVEEdge_o);

    /* End of SystemInitialize for SubSystem: '<S29>/POSITIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S29>/NEGATIVE Edge' */
    EXP8_NEGATIVEEdge_Init(&EXP8_B.NEGATIVEEdge_d, &EXP8_P.NEGATIVEEdge_d);

    /* End of SystemInitialize for SubSystem: '<S29>/NEGATIVE Edge' */

    /* SystemInitialize for MATLAB Function: '<S205>/MATLAB Function' */
    EXP8_MATLABFunction_e_Init(&EXP8_DW.sf_MATLABFunction_f);

    /* SystemInitialize for Enabled SubSystem: '<S32>/POSITIVE Edge' */
    EXP8_POSITIVEEdge_Init(&EXP8_B.POSITIVEEdge_ou, &EXP8_P.POSITIVEEdge_ou);

    /* End of SystemInitialize for SubSystem: '<S32>/POSITIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S32>/NEGATIVE Edge' */
    EXP8_NEGATIVEEdge_Init(&EXP8_B.NEGATIVEEdge_c, &EXP8_P.NEGATIVEEdge_c);

    /* End of SystemInitialize for SubSystem: '<S32>/NEGATIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S23>/POSITIVE Edge' */
    EXP8_POSITIVEEdge_Init(&EXP8_B.POSITIVEEdge, &EXP8_P.POSITIVEEdge);

    /* End of SystemInitialize for SubSystem: '<S23>/POSITIVE Edge' */

    /* SystemInitialize for Enabled SubSystem: '<S23>/NEGATIVE Edge' */
    EXP8_NEGATIVEEdge_Init(&EXP8_B.NEGATIVEEdge, &EXP8_P.NEGATIVEEdge);

    /* End of SystemInitialize for SubSystem: '<S23>/NEGATIVE Edge' */

    /* SystemInitialize for Triggered SubSystem: '<S13>/Subsystem' */
    EXP8_Subsystem_Init(&EXP8_B.Subsystem, &EXP8_P.Subsystem);

    /* End of SystemInitialize for SubSystem: '<S13>/Subsystem' */

    /* SystemInitialize for Triggered SubSystem: '<S11>/Subsystem' */
    EXP8_Subsystem_Init(&EXP8_B.Subsystem_b, &EXP8_P.Subsystem_b);

    /* End of SystemInitialize for SubSystem: '<S11>/Subsystem' */

    /* SystemInitialize for Triggered SubSystem: '<S205>/Triggered Subsystem' */
    /* SystemInitialize for Outport: '<S208>/P_CH_OUT' incorporates:
     *  Inport: '<S208>/P_CH_IN'
     */
    EXP8_B.P_CH_IN = EXP8_P.P_CH_OUT_Y0_f;

    /* End of SystemInitialize for SubSystem: '<S205>/Triggered Subsystem' */
    /* SystemInitialize for MATLAB Function: '<S15>/MATLAB Function' */
    EXP8_DW.prev_id = 0.0;

    /* End of SystemInitialize for SubSystem: '<S13>/Triggered Subsystem' */
  }
}

/* Model terminate function */
void EXP8_terminate(void)
{
  /* Terminate for SimscapeExecutionBlock: '<S204>/STATE_1' */
  neu_destroy_diagnostic_manager((NeuDiagnosticManager *)EXP8_DW.STATE_1_DiagMgr);
  nesl_destroy_simulation_data((NeslSimulationData *)EXP8_DW.STATE_1_SimData);
  nesl_erase_simulator("EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration_1");
  nesl_destroy_registry();

  /* Terminate for SimscapeExecutionBlock: '<S204>/OUTPUT_1_0' */
  neu_destroy_diagnostic_manager((NeuDiagnosticManager *)
    EXP8_DW.OUTPUT_1_0_DiagMgr);
  nesl_destroy_simulation_data((NeslSimulationData *)EXP8_DW.OUTPUT_1_0_SimData);
  nesl_erase_simulator("EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration_1");
  nesl_destroy_registry();

  /* Terminate for SimscapeSwlState: '<S204>/SWL_STATE_4' */
  neu_destroy_diagnostic_manager((NeuDiagnosticManager *)
    EXP8_DW.SWL_STATE_4_DiagMgr);
  EXP8_33b6ee44_4_simulator_destroy();

  /* Terminate for SimscapeSwlState: '<S204>/SWL_STATE_3' */
  neu_destroy_diagnostic_manager((NeuDiagnosticManager *)
    EXP8_DW.SWL_STATE_3_DiagMgr);
  EXP8_33b6ee44_3_simulator_destroy();

  /* Terminate for SimscapeSwlState: '<S204>/SWL_STATE_2' */
  neu_destroy_diagnostic_manager((NeuDiagnosticManager *)
    EXP8_DW.SWL_STATE_2_DiagMgr);
  EXP8_33b6ee44_2_simulator_destroy();

  /* Terminate for SimscapeSwlState: '<S204>/SWL_STATE_1' */
  neu_destroy_diagnostic_manager((NeuDiagnosticManager *)
    EXP8_DW.SWL_STATE_1_DiagMgr);
  EXP8_33b6ee44_1_simulator_destroy();
}
