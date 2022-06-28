/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "nesl_rtw_swl.h"
#include "ssc_ml_fun.h"
#include "EXP8_33b6ee44_4_slc_2_external_struct.h"
#include "EXP8_33b6ee44_4_slc_2_externals.h"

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
static int32_T slc_f(const SwitchedLinearClump *ds, const NeDynamicSystemInput
                     *in, SlcMethodOutput *out);
static int32_T slc_xnplus1(const SwitchedLinearClump *ds, const
  NeDynamicSystemInput *in, SlcMethodOutput *out);
static int32_T slc_mode(const SwitchedLinearClump *ds, const
  NeDynamicSystemInput *in, SlcMethodOutput *out);
SwitchedLinearClump *EXP8_33b6ee44_4_slc_2(PmAllocator *allocator)
{
  static NeDynamicSystemInputSizes sizes = { { 0U, 0U, 1U, 0U, 0U, 3U, 0U, 0U,
      0U, 0U, 0U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, } };

  static PmSizeVector selector_Q = { 0U, NULL };

  static PmSizeVector selector_M = { 0U, NULL };

  static size_t selector_T_[1] = { 0U };

  static PmSizeVector selector_T = { 1U, selector_T_ };

  static PmSizeVector selector_U = { 0U, NULL };

  static PmSizeVector selector_V = { 0U, NULL };

  static size_t selector_X_[3] = { 1U, 3U, 2U };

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

  static int32_T state_indices_[1] = { 1 };

  static PmIntVector state_indices = { 1U, state_indices_ };

  static PmIntVector mode_indices = { 0U, NULL };

  static PmIntVector m_ref_indices = { 0U, NULL };

  static PmIntVector q_ref_indices = { 0U, NULL };

  static SwitchedLinearClump slc;
  (void) allocator;
  slc.mMethods[SLC_METHOD_M_P] = slc_m_p;
  slc.mMethods[SLC_METHOD_M] = slc_m;
  slc.mMethods[SLC_METHOD_J_P] = slc_j_p;
  slc.mMethods[SLC_METHOD_J] = slc_j;
  slc.mMethods[SLC_METHOD_FX] = slc_fx;
  slc.mMethods[SLC_METHOD_F] = slc_f;
  slc.mMethods[SLC_METHOD_XNPLUS1] = slc_xnplus1;
  slc.mMethods[SLC_METHOD_MODE] = slc_mode;
  slc.mMNnz = 0U;
  slc.mJNnz = 1U;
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
  slc.mIsLti = TRUE;
  slc.mModeCardinality = SWL_FINITE;
  return &slc;
}

static int32_T slc_fx (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t1, SlcMethodOutput *t2)
{
  PmRealVector out;
  real_T X_idx_1;
  X_idx_1 = t1->mX.mX[1];
  out = t2->mFX;
  out.mX[0] = X_idx_1 * 4.6912406156809832;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_f (const SwitchedLinearClump *sys, const NeDynamicSystemInput
                      *t1, SlcMethodOutput *t2)
{
  PmRealVector out;
  real_T X_idx_0;
  real_T X_idx_2;
  X_idx_0 = t1->mX.mX[0];
  X_idx_2 = t1->mX.mX[2];
  out = t2->mF;
  out.mX[0] = X_idx_0 * 0.052420904032493491 + X_idx_2 * 5.24209040324935E-11;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_m (const SwitchedLinearClump *sys, const NeDynamicSystemInput
                      *t1, SlcMethodOutput *t2)
{
  (void)t1;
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
  out.mNumCol = 1ULL;
  out.mNumRow = 1ULL;
  out.mJc[0] = 0;
  out.mJc[1] = 0;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_j (const SwitchedLinearClump *sys, const NeDynamicSystemInput
                      *t1, SlcMethodOutput *t2)
{
  PmRealVector out;
  (void)t1;
  out = t2->mJ;
  out.mX[0] = 4.6912406156809832;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_j_p (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t1, SlcMethodOutput *t2)
{
  PmSparsityPattern out;
  (void)t1;
  out = t2->mJ_P;
  out.mNumCol = 1ULL;
  out.mNumRow = 1ULL;
  out.mJc[0] = 0;
  out.mJc[1] = 1;
  out.mIr[0] = 0;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_xnplus1 (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t2, SlcMethodOutput *t3)
{
  PmRealVector out;
  real_T X_idx_0;
  real_T X_idx_2;
  X_idx_0 = t2->mX.mX[0];
  X_idx_2 = t2->mX.mX[2];
  out = t3->mXNPLUS1;
  out.mX[0] = -(X_idx_0 * 0.052420904032493491 + X_idx_2 * 5.24209040324935E-11)
    / 4.6912406156809832;
  (void)sys;
  (void)t3;
  return 0;
}

static int32_T slc_mode (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t1, SlcMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}
