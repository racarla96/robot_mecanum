/*
 * EXP8_data.c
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

/* Block parameters (default storage) */
P_EXP8_T EXP8_P = {
  /* Variable: DC_Motor_D
   * Referenced by:
   *   '<S94>/Gain3'
   *   '<S120>/Gain3'
   *   '<S146>/Gain3'
   *   '<S172>/Gain3'
   */
  0.4,

  /* Variable: DC_Motor_I
   * Referenced by:
   *   '<S94>/Gain2'
   *   '<S120>/Gain2'
   *   '<S146>/Gain2'
   *   '<S172>/Gain2'
   */
  1.0,

  /* Variable: DC_Motor_P
   * Referenced by:
   *   '<S94>/Gain1'
   *   '<S120>/Gain1'
   *   '<S146>/Gain1'
   *   '<S172>/Gain1'
   */
  0.20625,

  /* Variable: DRV_Deadzone_U
   * Referenced by:
   *   '<S97>/Constant'
   *   '<S123>/Constant'
   *   '<S149>/Constant'
   *   '<S175>/Constant'
   */
  128.0,

  /* Variable: MOTOR_Period_T
   * Referenced by:
   *   '<S92>/Gain2'
   *   '<S118>/Gain2'
   *   '<S144>/Gain2'
   *   '<S170>/Gain2'
   */
  0.01,

  /* Variable: NMA
   * Referenced by: '<S15>/Gain'
   */
  5.0,

  /* Mask Parameter: Encoder_CPR
   * Referenced by:
   *   '<S92>/Gain'
   *   '<S92>/Gain1'
   */
  44800.0,

  /* Mask Parameter: Encoder_CPR_b
   * Referenced by:
   *   '<S118>/Gain'
   *   '<S118>/Gain1'
   */
  44800.0,

  /* Mask Parameter: Encoder_CPR_m
   * Referenced by:
   *   '<S144>/Gain'
   *   '<S144>/Gain1'
   */
  44800.0,

  /* Mask Parameter: Encoder_CPR_f
   * Referenced by:
   *   '<S170>/Gain'
   *   '<S170>/Gain1'
   */
  44800.0,

  /* Mask Parameter: Difference_ICPrevInput
   * Referenced by: '<S112>/UD'
   */
  0.0,

  /* Mask Parameter: Difference_ICPrevInput_n
   * Referenced by: '<S138>/UD'
   */
  0.0,

  /* Mask Parameter: Difference_ICPrevInput_g
   * Referenced by: '<S164>/UD'
   */
  0.0,

  /* Mask Parameter: Difference_ICPrevInput_j
   * Referenced by: '<S190>/UD'
   */
  0.0,

  /* Mask Parameter: DiscreteDerivative_ICPrevScaled
   * Referenced by: '<S116>/UD'
   */
  0.0,

  /* Mask Parameter: DiscreteDerivative_ICPrevScal_i
   * Referenced by: '<S142>/UD'
   */
  0.0,

  /* Mask Parameter: DiscreteDerivative_ICPrevScal_f
   * Referenced by: '<S168>/UD'
   */
  0.0,

  /* Mask Parameter: DiscreteDerivative_ICPrevScal_e
   * Referenced by: '<S194>/UD'
   */
  0.0,

  /* Mask Parameter: EdgeDetector6_model
   * Referenced by: '<S38>/Constant1'
   */
  3.0,

  /* Mask Parameter: EdgeDetector7_model
   * Referenced by: '<S41>/Constant1'
   */
  3.0,

  /* Mask Parameter: EdgeDetector8_model
   * Referenced by: '<S44>/Constant1'
   */
  3.0,

  /* Mask Parameter: EdgeDetector5_model
   * Referenced by: '<S35>/Constant1'
   */
  3.0,

  /* Mask Parameter: EdgeDetector2_model
   * Referenced by: '<S26>/Constant1'
   */
  3.0,

  /* Mask Parameter: EdgeDetector3_model
   * Referenced by: '<S29>/Constant1'
   */
  3.0,

  /* Mask Parameter: EdgeDetector4_model
   * Referenced by: '<S32>/Constant1'
   */
  3.0,

  /* Mask Parameter: EdgeDetector1_model
   * Referenced by: '<S23>/Constant1'
   */
  3.0,

  /* Mask Parameter: EdgeDetector6_ic
   * Referenced by: '<S38>/Unit Delay'
   */
  false,

  /* Mask Parameter: EdgeDetector7_ic
   * Referenced by: '<S41>/Unit Delay'
   */
  false,

  /* Mask Parameter: EdgeDetector8_ic
   * Referenced by: '<S44>/Unit Delay'
   */
  false,

  /* Mask Parameter: EdgeDetector5_ic
   * Referenced by: '<S35>/Unit Delay'
   */
  false,

  /* Mask Parameter: EdgeDetector2_ic
   * Referenced by: '<S26>/Unit Delay'
   */
  false,

  /* Mask Parameter: EdgeDetector3_ic
   * Referenced by: '<S29>/Unit Delay'
   */
  false,

  /* Mask Parameter: EdgeDetector4_ic
   * Referenced by: '<S32>/Unit Delay'
   */
  false,

  /* Mask Parameter: EdgeDetector1_ic
   * Referenced by: '<S23>/Unit Delay'
   */
  false,

  /* Computed Parameter: P_CH_OUT_Y0
   * Referenced by: '<S21>/P_CH_OUT'
   */
  {
    0.0,                               /* id */

    {
      0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
      0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
    }
    /* data */
  },

  /* Computed Parameter: P_CH_OUT_Y0_f
   * Referenced by: '<S208>/P_CH_OUT'
   */
  {
    0.0,                               /* id */

    {
      0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 }
    ,                                  /* data */
    0.0,                               /* id_ca */
    0.0                                /* k */
  },

  /* Expression: zeros(Nx, Nx, NMA*hA)
   * Referenced by: '<S15>/Pk'
   */
  { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 0.0 },

  /* Computed Parameter: DROP_Y0
   * Referenced by: '<S19>/DROP'
   */
  0.0,

  /* Computed Parameter: EV_DROP_Y0
   * Referenced by: '<S19>/EV_DROP'
   */
  0.0,

  /* Expression: [1 0]
   * Referenced by: '<S23>/pos. edge'
   */
  { 1.0, 0.0 },

  /* Expression: [0 1]
   * Referenced by: '<S23>/neg. edge'
   */
  { 0.0, 1.0 },

  /* Expression: [1 1]
   * Referenced by: '<S23>/either edge'
   */
  { 1.0, 1.0 },

  /* Expression: [1 0]
   * Referenced by: '<S26>/pos. edge'
   */
  { 1.0, 0.0 },

  /* Expression: [0 1]
   * Referenced by: '<S26>/neg. edge'
   */
  { 0.0, 1.0 },

  /* Expression: [1 1]
   * Referenced by: '<S26>/either edge'
   */
  { 1.0, 1.0 },

  /* Expression: [1 0]
   * Referenced by: '<S29>/pos. edge'
   */
  { 1.0, 0.0 },

  /* Expression: [0 1]
   * Referenced by: '<S29>/neg. edge'
   */
  { 0.0, 1.0 },

  /* Expression: [1 1]
   * Referenced by: '<S29>/either edge'
   */
  { 1.0, 1.0 },

  /* Expression: [1 0]
   * Referenced by: '<S32>/pos. edge'
   */
  { 1.0, 0.0 },

  /* Expression: [0 1]
   * Referenced by: '<S32>/neg. edge'
   */
  { 0.0, 1.0 },

  /* Expression: [1 1]
   * Referenced by: '<S32>/either edge'
   */
  { 1.0, 1.0 },

  /* Expression: [1 0]
   * Referenced by: '<S35>/pos. edge'
   */
  { 1.0, 0.0 },

  /* Expression: [0 1]
   * Referenced by: '<S35>/neg. edge'
   */
  { 0.0, 1.0 },

  /* Expression: [1 1]
   * Referenced by: '<S35>/either edge'
   */
  { 1.0, 1.0 },

  /* Expression: [1 0]
   * Referenced by: '<S38>/pos. edge'
   */
  { 1.0, 0.0 },

  /* Expression: [0 1]
   * Referenced by: '<S38>/neg. edge'
   */
  { 0.0, 1.0 },

  /* Expression: [1 1]
   * Referenced by: '<S38>/either edge'
   */
  { 1.0, 1.0 },

  /* Expression: [1 0]
   * Referenced by: '<S41>/pos. edge'
   */
  { 1.0, 0.0 },

  /* Expression: [0 1]
   * Referenced by: '<S41>/neg. edge'
   */
  { 0.0, 1.0 },

  /* Expression: [1 1]
   * Referenced by: '<S41>/either edge'
   */
  { 1.0, 1.0 },

  /* Expression: [1 0]
   * Referenced by: '<S44>/pos. edge'
   */
  { 1.0, 0.0 },

  /* Expression: [0 1]
   * Referenced by: '<S44>/neg. edge'
   */
  { 0.0, 1.0 },

  /* Expression: [1 1]
   * Referenced by: '<S44>/either edge'
   */
  { 1.0, 1.0 },

  /* Expression: 1
   * Referenced by: '<S81>/Constant'
   */
  1.0,

  /* Expression: 1
   * Referenced by: '<S82>/Constant'
   */
  1.0,

  /* Computed Parameter: DROP_Y0_h
   * Referenced by: '<S206>/DROP'
   */
  0.0,

  /* Computed Parameter: EV_DROP_Y0_k
   * Referenced by: '<S206>/EV_DROP'
   */
  0.0,

  /* Expression: 1
   * Referenced by: '<S11>/BASE CLOCK T'
   */
  1.0,

  /* Expression: 2
   * Referenced by: '<S11>/BASE CLOCK T'
   */
  2.0,

  /* Expression: 1
   * Referenced by: '<S11>/BASE CLOCK T'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<S11>/BASE CLOCK T'
   */
  0.0,

  /* Expression: -1
   * Referenced by: '<S54>/Gain'
   */
  -1.0,

  /* Expression: -1
   * Referenced by: '<S54>/Gain1'
   */
  -1.0,

  /* Expression: pm_unit('rad', 'deg', 'linear')
   * Referenced by: '<S108>/GAIN'
   */
  57.295779513082316,

  /* Computed Parameter: Internal_A
   * Referenced by: '<S93>/Internal'
   */
  0.9048,

  /* Computed Parameter: Internal_B
   * Referenced by: '<S93>/Internal'
   */
  0.25,

  /* Computed Parameter: Internal_C
   * Referenced by: '<S93>/Internal'
   */
  0.36282630400000004,

  /* Computed Parameter: Internal_D
   * Referenced by: '<S93>/Internal'
   */
  0.04762,

  /* Expression: 0
   * Referenced by: '<S93>/Internal'
   */
  0.0,

  /* Expression: pm_unit('rad', 'deg', 'linear')
   * Referenced by: '<S134>/GAIN'
   */
  57.295779513082316,

  /* Computed Parameter: Internal_A_e
   * Referenced by: '<S119>/Internal'
   */
  0.9048,

  /* Computed Parameter: Internal_B_i
   * Referenced by: '<S119>/Internal'
   */
  0.25,

  /* Computed Parameter: Internal_C_o
   * Referenced by: '<S119>/Internal'
   */
  0.36282630400000004,

  /* Computed Parameter: Internal_D_m
   * Referenced by: '<S119>/Internal'
   */
  0.04762,

  /* Expression: 0
   * Referenced by: '<S119>/Internal'
   */
  0.0,

  /* Expression: -1
   * Referenced by: '<S88>/Gain1'
   */
  -1.0,

  /* Expression: pm_unit('rad', 'deg', 'linear')
   * Referenced by: '<S160>/GAIN'
   */
  57.295779513082316,

  /* Computed Parameter: Internal_A_d
   * Referenced by: '<S145>/Internal'
   */
  0.9048,

  /* Computed Parameter: Internal_B_j
   * Referenced by: '<S145>/Internal'
   */
  0.25,

  /* Computed Parameter: Internal_C_d
   * Referenced by: '<S145>/Internal'
   */
  0.36282630400000004,

  /* Computed Parameter: Internal_D_a
   * Referenced by: '<S145>/Internal'
   */
  0.04762,

  /* Expression: 0
   * Referenced by: '<S145>/Internal'
   */
  0.0,

  /* Expression: pm_unit('rad', 'deg', 'linear')
   * Referenced by: '<S186>/GAIN'
   */
  57.295779513082316,

  /* Computed Parameter: Internal_A_p
   * Referenced by: '<S171>/Internal'
   */
  0.9048,

  /* Computed Parameter: Internal_B_d
   * Referenced by: '<S171>/Internal'
   */
  0.25,

  /* Computed Parameter: Internal_C_og
   * Referenced by: '<S171>/Internal'
   */
  0.36282630400000004,

  /* Computed Parameter: Internal_D_i
   * Referenced by: '<S171>/Internal'
   */
  0.04762,

  /* Expression: 0
   * Referenced by: '<S171>/Internal'
   */
  0.0,

  /* Expression: -1
   * Referenced by: '<S90>/Gain1'
   */
  -1.0,

  /* Expression: 0
   * Referenced by: '<S87>/Rate Transition'
   */
  0.0,

  /* Expression: 4096
   * Referenced by: '<S97>/Saturation'
   */
  4096.0,

  /* Expression: -4096
   * Referenced by: '<S97>/Saturation'
   */
  -4096.0,

  /* Expression: 1/2^12
   * Referenced by: '<S97>/Gain'
   */
  0.000244140625,

  /* Expression: -1
   * Referenced by: '<S97>/Gain1'
   */
  -1.0,

  /* Computed Parameter: TSamp_WtEt
   * Referenced by: '<S116>/TSamp'
   */
  100.0,

  /* Computed Parameter: DiscreteTimeIntegrator1_gainval
   * Referenced by: '<S94>/Discrete-Time Integrator1'
   */
  0.01,

  /* Expression: 0
   * Referenced by: '<S94>/Discrete-Time Integrator1'
   */
  0.0,

  /* Expression: 4096/12
   * Referenced by: '<S94>/Gain'
   */
  341.33333333333331,

  /* Expression: 0
   * Referenced by: '<S88>/Rate Transition'
   */
  0.0,

  /* Expression: 4096
   * Referenced by: '<S123>/Saturation'
   */
  4096.0,

  /* Expression: -4096
   * Referenced by: '<S123>/Saturation'
   */
  -4096.0,

  /* Expression: 1/2^12
   * Referenced by: '<S123>/Gain'
   */
  0.000244140625,

  /* Expression: -1
   * Referenced by: '<S123>/Gain1'
   */
  -1.0,

  /* Expression: -1
   * Referenced by: '<S88>/Gain2'
   */
  -1.0,

  /* Computed Parameter: TSamp_WtEt_a
   * Referenced by: '<S142>/TSamp'
   */
  100.0,

  /* Computed Parameter: DiscreteTimeIntegrator1_gainv_g
   * Referenced by: '<S120>/Discrete-Time Integrator1'
   */
  0.01,

  /* Expression: 0
   * Referenced by: '<S120>/Discrete-Time Integrator1'
   */
  0.0,

  /* Expression: 4096/12
   * Referenced by: '<S120>/Gain'
   */
  341.33333333333331,

  /* Expression: 0
   * Referenced by: '<S89>/Rate Transition'
   */
  0.0,

  /* Expression: 4096
   * Referenced by: '<S149>/Saturation'
   */
  4096.0,

  /* Expression: -4096
   * Referenced by: '<S149>/Saturation'
   */
  -4096.0,

  /* Expression: 1/2^12
   * Referenced by: '<S149>/Gain'
   */
  0.000244140625,

  /* Expression: -1
   * Referenced by: '<S149>/Gain1'
   */
  -1.0,

  /* Computed Parameter: TSamp_WtEt_c
   * Referenced by: '<S168>/TSamp'
   */
  100.0,

  /* Computed Parameter: DiscreteTimeIntegrator1_gainv_h
   * Referenced by: '<S146>/Discrete-Time Integrator1'
   */
  0.01,

  /* Expression: 0
   * Referenced by: '<S146>/Discrete-Time Integrator1'
   */
  0.0,

  /* Expression: 4096/12
   * Referenced by: '<S146>/Gain'
   */
  341.33333333333331,

  /* Expression: 0
   * Referenced by: '<S90>/Rate Transition'
   */
  0.0,

  /* Expression: 4096
   * Referenced by: '<S175>/Saturation'
   */
  4096.0,

  /* Expression: -4096
   * Referenced by: '<S175>/Saturation'
   */
  -4096.0,

  /* Expression: 1/2^12
   * Referenced by: '<S175>/Gain'
   */
  0.000244140625,

  /* Expression: -1
   * Referenced by: '<S175>/Gain1'
   */
  -1.0,

  /* Expression: -1
   * Referenced by: '<S90>/Gain2'
   */
  -1.0,

  /* Computed Parameter: TSamp_WtEt_l
   * Referenced by: '<S194>/TSamp'
   */
  100.0,

  /* Computed Parameter: DiscreteTimeIntegrator1_gain_hu
   * Referenced by: '<S172>/Discrete-Time Integrator1'
   */
  0.01,

  /* Expression: 0
   * Referenced by: '<S172>/Discrete-Time Integrator1'
   */
  0.0,

  /* Expression: 4096/12
   * Referenced by: '<S172>/Gain'
   */
  341.33333333333331,

  /* Start of '<S11>/Subsystem' */
  {
    /* Computed Parameter: id_Y0
     * Referenced by: '<S48>/id'
     */
    0.0,

    /* Expression: 1
     * Referenced by: '<S48>/Constant'
     */
    1.0,

    /* Expression: 0
     * Referenced by: '<S48>/Memory'
     */
    0.0
  }
  ,

  /* End of '<S11>/Subsystem' */

  /* Start of '<S44>/POSITIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S46>/OUT'
     */
    false
  }
  ,

  /* End of '<S44>/POSITIVE Edge' */

  /* Start of '<S44>/NEGATIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S45>/OUT'
     */
    false
  }
  ,

  /* End of '<S44>/NEGATIVE Edge' */

  /* Start of '<S41>/POSITIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S43>/OUT'
     */
    false
  }
  ,

  /* End of '<S41>/POSITIVE Edge' */

  /* Start of '<S41>/NEGATIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S42>/OUT'
     */
    false
  }
  ,

  /* End of '<S41>/NEGATIVE Edge' */

  /* Start of '<S38>/POSITIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S40>/OUT'
     */
    false
  }
  ,

  /* End of '<S38>/POSITIVE Edge' */

  /* Start of '<S38>/NEGATIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S39>/OUT'
     */
    false
  }
  ,

  /* End of '<S38>/NEGATIVE Edge' */

  /* Start of '<S35>/POSITIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S37>/OUT'
     */
    false
  }
  ,

  /* End of '<S35>/POSITIVE Edge' */

  /* Start of '<S35>/NEGATIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S36>/OUT'
     */
    false
  }
  ,

  /* End of '<S35>/NEGATIVE Edge' */

  /* Start of '<S32>/POSITIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S34>/OUT'
     */
    false
  }
  ,

  /* End of '<S32>/POSITIVE Edge' */

  /* Start of '<S32>/NEGATIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S33>/OUT'
     */
    false
  }
  ,

  /* End of '<S32>/NEGATIVE Edge' */

  /* Start of '<S29>/POSITIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S31>/OUT'
     */
    false
  }
  ,

  /* End of '<S29>/POSITIVE Edge' */

  /* Start of '<S29>/NEGATIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S30>/OUT'
     */
    false
  }
  ,

  /* End of '<S29>/NEGATIVE Edge' */

  /* Start of '<S26>/POSITIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S28>/OUT'
     */
    false
  }
  ,

  /* End of '<S26>/POSITIVE Edge' */

  /* Start of '<S26>/NEGATIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S27>/OUT'
     */
    false
  }
  ,

  /* End of '<S26>/NEGATIVE Edge' */

  /* Start of '<S23>/POSITIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S25>/OUT'
     */
    false
  }
  ,

  /* End of '<S23>/POSITIVE Edge' */

  /* Start of '<S23>/NEGATIVE Edge' */
  {
    /* Computed Parameter: OUT_Y0
     * Referenced by: '<S24>/OUT'
     */
    false
  }
  ,

  /* End of '<S23>/NEGATIVE Edge' */

  /* Start of '<S13>/Subsystem' */
  {
    /* Computed Parameter: id_Y0
     * Referenced by: '<S14>/id'
     */
    0.0,

    /* Expression: 1
     * Referenced by: '<S14>/Constant'
     */
    1.0,

    /* Expression: 0
     * Referenced by: '<S14>/Memory'
     */
    0.0
  }
  /* End of '<S13>/Subsystem' */
};
