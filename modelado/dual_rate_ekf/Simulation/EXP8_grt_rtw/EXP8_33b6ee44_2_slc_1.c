/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "nesl_rtw_swl.h"
#include "EXP8_33b6ee44_2_slc_1f.h"
#include "ssc_ml_fun.h"
#include "EXP8_33b6ee44_2_slc_1_external_struct.h"
#include "EXP8_33b6ee44_2_slc_1_externals.h"

static int32_T slc_m_p(const SwitchedLinearClump *ds, const NeDynamicSystemInput
  *in, SlcMethodOutput *out);
static int32_T slc_m(const SwitchedLinearClump *ds, const NeDynamicSystemInput
                     *in, SlcMethodOutput *out);
static int32_T slc_j_p(const SwitchedLinearClump *ds, const NeDynamicSystemInput
  *in, SlcMethodOutput *out);
static int32_T slc_j(const SwitchedLinearClump *ds, const NeDynamicSystemInput
                     *in, SlcMethodOutput *out);
static int32_T slc_fx(const SwitchedLinearClump *ds, const NeDynamicSystemInput *
                      in, SlcMethodOutput *out);
static int32_T slc_xnplus1(const SwitchedLinearClump *ds, const
  NeDynamicSystemInput *in, SlcMethodOutput *out);
static int32_T slc_mode(const SwitchedLinearClump *ds, const
  NeDynamicSystemInput *in, SlcMethodOutput *out);
SwitchedLinearClump *EXP8_33b6ee44_2_slc_1(PmAllocator *allocator)
{
  static NeDynamicSystemInputSizes sizes = { { 0U, 7U, 1U, 1U, 0U, 3U, 0U, 0U,
      0U, 0U, 0U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, } };

  static PmSizeVector selector_Q = { 0U, NULL };

  static size_t selector_M_[7] = { 3U, 4U, 5U, 6U, 7U, 8U, 9U };

  static PmSizeVector selector_M = { 7U, selector_M_ };

  static size_t selector_T_[1] = { 0U };

  static PmSizeVector selector_T = { 1U, selector_T_ };

  static size_t selector_U_[1] = { 1U };

  static PmSizeVector selector_U = { 1U, selector_U_ };

  static PmSizeVector selector_V = { 0U, NULL };

  static size_t selector_X_[3] = { 0U, 1U, 2U };

  static PmSizeVector selector_X = { 3U, selector_X_ };

  static PmSizeVector selector_D = { 0U, NULL };

  static PmSizeVector selector_E = { 0U, NULL };

  static PmSizeVector selector_CR = { 0U, NULL };

  static PmSizeVector selector_CI = { 0U, NULL };

  static PmSizeVector selector_W = { 0U, NULL };

  static size_t selector_S_[1] = { 0U };

  static PmSizeVector selector_S = { 1U, selector_S_ };

  static PmSizeVector selector_P_L = { 0U, NULL };

  static PmSizeVector selector_P_I = { 0U, NULL };

  static PmSizeVector selector_P_J = { 0U, NULL };

  static PmSizeVector selector_P_R = { 0U, NULL };

  static PmSizeVector selector_DP_L = { 0U, NULL };

  static PmSizeVector selector_DP_I = { 0U, NULL };

  static PmSizeVector selector_DP_J = { 0U, NULL };

  static PmSizeVector selector_DP_R = { 0U, NULL };

  static int32_T state_indices_[2] = { 1, 2 };

  static PmIntVector state_indices = { 2U, state_indices_ };

  static int32_T mode_indices_[4] = { 3, 4, 5, 6 };

  static PmIntVector mode_indices = { 4U, mode_indices_ };

  static int32_T m_ref_indices_[2] = { 0, 1 };

  static PmIntVector m_ref_indices = { 2U, m_ref_indices_ };

  static PmIntVector q_ref_indices = { 0U, NULL };

  static SwitchedLinearClump slc;
  (void) allocator;
  slc.mMethods[SLC_METHOD_M_P] = slc_m_p;
  slc.mMethods[SLC_METHOD_M] = slc_m;
  slc.mMethods[SLC_METHOD_J_P] = slc_j_p;
  slc.mMethods[SLC_METHOD_J] = slc_j;
  slc.mMethods[SLC_METHOD_FX] = slc_fx;
  slc.mMethods[SLC_METHOD_F] = EXP8_33b6ee44_2_slc_1f;
  slc.mMethods[SLC_METHOD_XNPLUS1] = slc_xnplus1;
  slc.mMethods[SLC_METHOD_MODE] = slc_mode;
  slc.mMNnz = 1U;
  slc.mJNnz = 4U;
  slc.mSizes = sizes;
  slc.mSelectors[0] = &selector_Q;
  slc.mSelectors[1] = &selector_M;
  slc.mSelectors[2] = &selector_T;
  slc.mSelectors[3] = &selector_U;
  slc.mSelectors[4] = &selector_V;
  slc.mSelectors[5] = &selector_X;
  slc.mSelectors[6] = &selector_D;
  slc.mSelectors[7] = &selector_E;
  slc.mSelectors[8] = &selector_CR;
  slc.mSelectors[9] = &selector_CI;
  slc.mSelectors[10] = &selector_W;
  slc.mSelectors[11] = &selector_S;
  slc.mSelectors[12] = &selector_P_L;
  slc.mSelectors[13] = &selector_P_I;
  slc.mSelectors[14] = &selector_P_J;
  slc.mSelectors[15] = &selector_P_R;
  slc.mSelectors[16] = &selector_DP_L;
  slc.mSelectors[17] = &selector_DP_I;
  slc.mSelectors[18] = &selector_DP_J;
  slc.mSelectors[19] = &selector_DP_R;
  slc.mStateIndices = &state_indices;
  slc.mModeIndices = &mode_indices;
  slc.mMRefIndices = &m_ref_indices;
  slc.mQRefIndices = &q_ref_indices;
  slc.mIsModeBoolean = TRUE;
  slc.mIsLti = FALSE;
  slc.mModeCardinality = SWL_FINITE;
  return &slc;
}

static int32_T slc_fx (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t3, SlcMethodOutput *t4)
{
  PmRealVector out;
  real_T X_idx_1;
  real_T X_idx_2;
  real_T t0;
  X_idx_1 = t3->mX.mX[1];
  X_idx_2 = t3->mX.mX[2];
  out = t4->mFX;
  X_idx_1 = X_idx_1 * 0.99999999728731392 + X_idx_2 * 9.99999997287314E-10;
  t0 = X_idx_2 - X_idx_1 * -0.10371374273958;
  out.mX[0] = t0 / 2.4;
  out.mX[1] = (X_idx_2 - X_idx_1 * 2.7126860066524889) / 2.7126860066524889;
  (void)sys;
  (void)t4;
  return 0;
}

static int32_T slc_m (const SwitchedLinearClump *sys, const NeDynamicSystemInput
                      *t1, SlcMethodOutput *t2)
{
  PmRealVector out;
  (void)t1;
  out = t2->mM;
  out.mX[0] = -0.071116124840491957;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_m_p (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t1, SlcMethodOutput *t2)
{
  PmSparsityPattern out;
  (void)t1;
  out = t2->mM_P;
  out.mNumCol = 2ULL;
  out.mNumRow = 2ULL;
  out.mJc[0] = 0;
  out.mJc[1] = 1;
  out.mJc[2] = 1;
  out.mIr[0] = 1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_j (const SwitchedLinearClump *sys, const NeDynamicSystemInput
                      *t13, SlcMethodOutput *t14)
{
  PmRealVector out;
  real_T t1;
  real_T t12;
  (void)t13;
  out = t14->mJ;
  t12 = 0.10371374245823718;
  t1 = 1.0000000001037137;
  out.mX[0] = t12 / 2.4;
  out.mX[1] = -0.99999999728731392;
  out.mX[2] = t1 / 2.4;
  out.mX[3] = 0.36863831451002871;
  (void)sys;
  (void)t14;
  return 0;
}

static int32_T slc_j_p (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t1, SlcMethodOutput *t2)
{
  PmSparsityPattern out;
  (void)t1;
  out = t2->mJ_P;
  out.mNumCol = 2ULL;
  out.mNumRow = 2ULL;
  out.mJc[0] = 0;
  out.mJc[1] = 2;
  out.mJc[2] = 4;
  out.mIr[0] = 0;
  out.mIr[1] = 1;
  out.mIr[2] = 0;
  out.mIr[3] = 1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_xnplus1 (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t1, SlcMethodOutput *t2)
{
  PmRealVector out;
  (void)t1;
  out = t2->mXNPLUS1;
  out.mX[0] = 0.0;
  out.mX[1] = 0.0;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_mode (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t1, SlcMethodOutput *t2)
{
  PmIntVector out;
  (void)t1;
  out = t2->mMODE;
  out.mX[0] = 1;
  out.mX[1] = 1;
  out.mX[2] = 1;
  out.mX[3] = 1;
  (void)sys;
  (void)t2;
  return 0;
}
