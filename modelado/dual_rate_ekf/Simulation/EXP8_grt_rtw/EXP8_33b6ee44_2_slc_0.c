/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "nesl_rtw_swl.h"
#include "ssc_ml_fun.h"
#include "EXP8_33b6ee44_2_slc_0_external_struct.h"
#include "EXP8_33b6ee44_2_slc_0_externals.h"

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
SwitchedLinearClump *EXP8_33b6ee44_2_slc_0(PmAllocator *allocator)
{
  static NeDynamicSystemInputSizes sizes = { { 0U, 5U, 1U, 1U, 0U, 2U, 0U, 0U,
      0U, 0U, 0U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, } };

  static PmSizeVector selector_Q = { 0U, NULL };

  static size_t selector_M_[5] = { 0U, 1U, 2U, 3U, 4U };

  static PmSizeVector selector_M = { 5U, selector_M_ };

  static size_t selector_T_[1] = { 0U };

  static PmSizeVector selector_T = { 1U, selector_T_ };

  static size_t selector_U_[1] = { 0U };

  static PmSizeVector selector_U = { 1U, selector_U_ };

  static PmSizeVector selector_V = { 0U, NULL };

  static size_t selector_X_[2] = { 0U, 4U };

  static PmSizeVector selector_X = { 2U, selector_X_ };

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

  static int32_T state_indices_[2] = { 0, 1 };

  static PmIntVector state_indices = { 2U, state_indices_ };

  static int32_T mode_indices_[3] = { 2, 3, 4 };

  static PmIntVector mode_indices = { 3U, mode_indices_ };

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
  slc.mMNnz = 1U;
  slc.mJNnz = 2U;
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
  NeDynamicSystemInput *t2, SlcMethodOutput *t3)
{
  PmRealVector out;
  real_T X_idx_0;
  X_idx_0 = t2->mX.mX[0];
  out = t3->mFX;
  out.mX[0] = X_idx_0 * 0.2;
  out.mX[1] = 0.0;
  (void)sys;
  (void)t3;
  return 0;
}

static int32_T slc_f (const SwitchedLinearClump *sys, const NeDynamicSystemInput
                      *t1, SlcMethodOutput *t2)
{
  PmRealVector out;
  real_T U_idx_0;
  real_T piece2;
  int32_T M_idx_0;
  int32_T M_idx_1;
  M_idx_0 = t1->mM.mX[0];
  M_idx_1 = t1->mM.mX[1];
  U_idx_0 = t1->mU.mX[0];
  out = t2->mF;
  if (M_idx_0 != 0) {
    piece2 = 0.0;
  } else {
    piece2 = (real_T)(M_idx_1 != 0);
  }

  if (M_idx_0 != 0) {
    U_idx_0 = 0.0;
  } else {
    U_idx_0 = M_idx_1 != 0 ? 0.0 : U_idx_0;
  }

  out.mX[0] = -piece2 + -U_idx_0;
  out.mX[1] = 0.0;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_m (const SwitchedLinearClump *sys, const NeDynamicSystemInput
                      *t1, SlcMethodOutput *t2)
{
  PmRealVector out;
  (void)t1;
  out = t2->mM;
  out.mX[0] = 1.0;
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
  out.mJc[1] = 0;
  out.mJc[2] = 1;
  out.mIr[0] = 1;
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
  out.mX[0] = 0.2;
  out.mX[1] = 0.0;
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
  out.mNumCol = 2ULL;
  out.mNumRow = 2ULL;
  out.mJc[0] = 0;
  out.mJc[1] = 1;
  out.mJc[2] = 2;
  out.mIr[0] = 0;
  out.mIr[1] = 1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T slc_xnplus1 (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t2, SlcMethodOutput *t3)
{
  PmRealVector out;
  real_T U_idx_0;
  real_T X_idx_1;
  real_T t1;
  int32_T M_idx_0;
  int32_T M_idx_1;
  M_idx_0 = t2->mM.mX[0];
  M_idx_1 = t2->mM.mX[1];
  U_idx_0 = t2->mU.mX[0];
  X_idx_1 = t2->mX.mX[1];
  out = t3->mXNPLUS1;
  if (M_idx_0 != 0) {
    t1 = 0.0;
  } else {
    t1 = (real_T)(M_idx_1 != 0);
  }

  if (M_idx_0 != 0) {
    U_idx_0 = 0.0;
  } else {
    U_idx_0 = M_idx_1 != 0 ? 0.0 : U_idx_0;
  }

  out.mX[0] = -(-t1 + -U_idx_0) / 0.2;
  out.mX[1] = X_idx_1 * 1000.0 / 1000.0;
  (void)sys;
  (void)t3;
  return 0;
}

static int32_T slc_mode (const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t1, SlcMethodOutput *t2)
{
  PmIntVector out;
  real_T X_idx_0;
  X_idx_0 = t1->mX.mX[0];
  out = t2->mMODE;
  out.mX[0] = 1;
  out.mX[1] = (int32_T)(X_idx_0 < 0.0);
  out.mX[2] = (int32_T)(X_idx_0 <= 5.0);
  (void)sys;
  (void)t2;
  return 0;
}
