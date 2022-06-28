/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "nesl_rtw_swl.h"
#include "EXP8_33b6ee44_3_gmtlog.h"
#include "EXP8_33b6ee44_3_gmtobs.h"
#include "ssc_ml_fun.h"
#include "EXP8_33b6ee44_3_gmt_external_struct.h"
#include "EXP8_33b6ee44_3_gmt_externals.h"

static int32_T gmt_mode(const GlobalMethodTable *ds, const NeDynamicSystemInput *
  in, GmtMethodOutput *out);
static int32_T gmt_y(const GlobalMethodTable *ds, const NeDynamicSystemInput *in,
                     GmtMethodOutput *out);
static int32_T gmt_assert(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_iassert(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_init_r(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_init_i(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_cache_r(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_cache_i(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_update_r(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_update_i(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_lock_r(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_lock_i(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_update2_r(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_update2_i(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_lock2_r(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_lock2_i(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
static int32_T gmt_dp_l(const GlobalMethodTable *ds, const NeDynamicSystemInput *
  in, GmtMethodOutput *out);
static int32_T gmt_dp_i(const GlobalMethodTable *ds, const NeDynamicSystemInput *
  in, GmtMethodOutput *out);
static int32_T gmt_dp_j(const GlobalMethodTable *ds, const NeDynamicSystemInput *
  in, GmtMethodOutput *out);
static int32_T gmt_dp_r(const GlobalMethodTable *ds, const NeDynamicSystemInput *
  in, GmtMethodOutput *out);
static int32_T gmt_init_diff(const GlobalMethodTable *ds, const
  NeDynamicSystemInput *in, GmtMethodOutput *out);
GlobalMethodTable *EXP8_33b6ee44_3_gmt(PmAllocator *allocator)
{
  static NeAssertData assert_data[6] = { {
      "EXP8/PLANTA/Nexus/Nexus Robot/Wheel \\u03C92/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/DC Motor",
      1U, 0U,
      "PLANTA.Nexus.Nexus_Robot.Wheel_2.DC_Motor_Pololu_37DX70L_701_64_CPR.Electrical.DC_Motor",
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+electromech/+brushed/dc_motor.sscp",
      FALSE,
      "In power, the exponent must be positive when the base is equal to zero.",
      "physmod:common:mf:expr:analyze:RequireExponentPositive", }, {
      "EXP8/PLANTA/Nexus/Nexus Robot/Wheel \\u03C92/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/DC Motor",
      1U, 1U,
      "PLANTA.Nexus.Nexus_Robot.Wheel_2.DC_Motor_Pololu_37DX70L_701_64_CPR.Electrical.DC_Motor",
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+electromech/+brushed/dc_motor.sscp",
      FALSE,
      "In power, the base must be nonnegative when the exponent is not an integer.",
      "physmod:common:mf:expr:analyze:RequireBaseNonnegative", }, {
      "EXP8/PLANTA/Nexus/Nexus Robot/Wheel \\u03C92/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/H-Bridge",
      1U, 2U,
      "PLANTA.Nexus.Nexus_Robot.Wheel_2.DC_Motor_Pololu_37DX70L_701_64_CPR.Electrical.H_Bridge",
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+semiconductors/+converters/h_bridge.sscp",
      FALSE,
      "In power, the exponent must be positive when the base is equal to zero.",
      "physmod:common:mf:expr:analyze:RequireExponentPositive", }, {
      "EXP8/PLANTA/Nexus/Nexus Robot/Wheel \\u03C92/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/H-Bridge",
      1U, 3U,
      "PLANTA.Nexus.Nexus_Robot.Wheel_2.DC_Motor_Pololu_37DX70L_701_64_CPR.Electrical.H_Bridge",
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+semiconductors/+converters/h_bridge.sscp",
      FALSE,
      "In power, the base must be nonnegative when the exponent is not an integer.",
      "physmod:common:mf:expr:analyze:RequireBaseNonnegative", }, {
      "EXP8/PLANTA/Nexus/Nexus Robot/Wheel \\u03C92/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/Controlled PWM Voltage",
      1U, 4U,
      "PLANTA.Nexus.Nexus_Robot.Wheel_2.DC_Motor_Pololu_37DX70L_701_64_CPR.Electrical.Controlled_PWM_Voltage",
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+ic/controlled_pwm.sscp",
      FALSE, "In divide, the denominator must be nonzero.",
      "physmod:common:mf:expr:analyze:RequireDenominatorNonzero", }, {
      "EXP8/PLANTA/Nexus/Nexus Robot/Wheel \\u03C92/DC_Motor Pololu 37DX70L 70:1 - 64 CPR/Electrical/H-Bridge",
      1U, 5U,
      "PLANTA.Nexus.Nexus_Robot.Wheel_2.DC_Motor_Pololu_37DX70L_701_64_CPR.Electrical.H_Bridge",
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+semiconductors/+converters/h_bridge.sscp",
      FALSE, "In divide, the denominator must be nonzero.",
      "physmod:common:mf:expr:analyze:RequireDenominatorNonzero", } };

  static NeRange assert_ranges[6] = { {
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+electromech/+brushed/dc_motor.sscp",
      1U, 1U, 1U, 1U, NE_RANGE_TYPE_PROTECTED, }, {
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+electromech/+brushed/dc_motor.sscp",
      1U, 1U, 1U, 1U, NE_RANGE_TYPE_PROTECTED, }, {
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+semiconductors/+converters/h_bridge.sscp",
      1U, 1U, 1U, 1U, NE_RANGE_TYPE_PROTECTED, }, {
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+semiconductors/+converters/h_bridge.sscp",
      1U, 1U, 1U, 1U, NE_RANGE_TYPE_PROTECTED, }, {
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+ic/controlled_pwm.sscp",
      1U, 1U, 1U, 1U, NE_RANGE_TYPE_PROTECTED, }, {
      "C:/Program Files/MATLAB/R2021b/toolbox/physmod/elec/library/m/+ee/+semiconductors/+converters/h_bridge.sscp",
      1U, 1U, 1U, 1U, NE_RANGE_TYPE_PROTECTED, } };

  static NeAssertData *initial_assert_data = NULL;
  static NeRange *initial_assert_ranges = NULL;
  static NeParameterVector paramInfo_logicals = { 0U, NULL };

  static NeParameterVector paramInfo_integers = { 0U, NULL };

  static NeParameterVector paramInfo_indices = { 0U, NULL };

  static NeParameterVector paramInfo_reals = { 0U, NULL };

  static int32_T mode_indices_[4] = { 1, 5, 0, 10 };

  static PmIntVector mode_indices = { 4U, mode_indices_ };

  static int32_T obs_is_linear_[75] = { 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    0, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1,
    0, 0, 1, 1, 1, 1, 1, 1, 1 };

  static PmIntVector obs_is_linear = { 75U, obs_is_linear_ };

  static GlobalMethodTable gmt;
  (void) allocator;
  gmt.mMethods[GMT_METHOD_MODE] = gmt_mode;
  gmt.mMethods[GMT_METHOD_Y] = gmt_y;
  gmt.mMethods[GMT_METHOD_OBS] = EXP8_33b6ee44_3_gmtobs;
  gmt.mMethods[GMT_METHOD_ASSERT] = gmt_assert;
  gmt.mMethods[GMT_METHOD_IASSERT] = gmt_iassert;
  gmt.mMethods[GMT_METHOD_INIT_R] = gmt_init_r;
  gmt.mMethods[GMT_METHOD_INIT_I] = gmt_init_i;
  gmt.mMethods[GMT_METHOD_CACHE_R] = gmt_cache_r;
  gmt.mMethods[GMT_METHOD_CACHE_I] = gmt_cache_i;
  gmt.mMethods[GMT_METHOD_UPDATE_R] = gmt_update_r;
  gmt.mMethods[GMT_METHOD_UPDATE_I] = gmt_update_i;
  gmt.mMethods[GMT_METHOD_LOCK_R] = gmt_lock_r;
  gmt.mMethods[GMT_METHOD_LOCK_I] = gmt_lock_i;
  gmt.mMethods[GMT_METHOD_UPDATE2_R] = gmt_update2_r;
  gmt.mMethods[GMT_METHOD_UPDATE2_I] = gmt_update2_i;
  gmt.mMethods[GMT_METHOD_LOCK2_R] = gmt_lock2_r;
  gmt.mMethods[GMT_METHOD_LOCK2_I] = gmt_lock2_i;
  gmt.mMethods[GMT_METHOD_DP_L] = gmt_dp_l;
  gmt.mMethods[GMT_METHOD_DP_I] = gmt_dp_i;
  gmt.mMethods[GMT_METHOD_DP_J] = gmt_dp_j;
  gmt.mMethods[GMT_METHOD_DP_R] = gmt_dp_r;
  gmt.mMethods[GMT_METHOD_INIT_DIFF] = gmt_init_diff;
  gmt.mMethods[GMT_METHOD_LOG] = EXP8_33b6ee44_3_gmtlog;
  gmt.mNumY = 3U;
  gmt.mNumAsserts = 6U;
  gmt.mAssertData = assert_data;
  gmt.mNumAssertRanges = 6U;
  gmt.mAssertRanges = assert_ranges;
  gmt.mNumInitialAsserts = 0U;
  gmt.mInitialAssertData = initial_assert_data;
  gmt.mNumInitialAssertRanges = 0U;
  gmt.mInitialAssertRanges = initial_assert_ranges;
  gmt.mParameterInfo.mLogicals = paramInfo_logicals;
  gmt.mParameterInfo.mIntegers = paramInfo_integers;
  gmt.mParameterInfo.mIndices = paramInfo_indices;
  gmt.mParameterInfo.mReals = paramInfo_reals;
  gmt.mModeIndices = &mode_indices;
  gmt.mObsIsLinear = &obs_is_linear;
  return &gmt;
}

static int32_T gmt_mode (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  PmIntVector out;
  real_T U_idx_0;
  real_T U_idx_1;
  U_idx_0 = t1->mU.mX[0];
  U_idx_1 = t1->mU.mX[1];
  out = t2->mMODE;
  out.mX[0] = (int32_T)(U_idx_0 >= 1.0);
  out.mX[1] = (int32_T)(U_idx_1 > 0.001);
  out.mX[2] = (int32_T)(U_idx_0 <= 0.0);
  out.mX[3] = 1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_y (const GlobalMethodTable *sys, const NeDynamicSystemInput
                      *t1, GmtMethodOutput *t2)
{
  PmRealVector out;
  real_T X_idx_1;
  real_T X_idx_2;
  real_T X_idx_3;
  X_idx_1 = t1->mX.mX[1];
  X_idx_2 = t1->mX.mX[2];
  X_idx_3 = t1->mX.mX[3];
  out = t2->mY;
  out.mX[0] = X_idx_1 * 0.99999999728731392 + X_idx_2 * 9.99999997287314E-10;
  out.mX[1] = X_idx_3 * -70.0;
  out.mX[2] = X_idx_3 * -66.5;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_assert (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  PmIntVector out;
  int32_T M_idx_10;
  int32_T M_idx_2;
  int32_T M_idx_6;
  int32_T M_idx_7;
  int32_T M_idx_8;
  int32_T M_idx_9;
  M_idx_2 = t1->mM.mX[2];
  M_idx_6 = t1->mM.mX[6];
  M_idx_7 = t1->mM.mX[7];
  M_idx_8 = t1->mM.mX[8];
  M_idx_9 = t1->mM.mX[9];
  M_idx_10 = t1->mM.mX[10];
  out = t2->mASSERT;
  out.mX[0] = (int32_T)(M_idx_6 != 0);
  out.mX[1] = (int32_T)(M_idx_7 != 0);
  out.mX[2] = (int32_T)(M_idx_8 != 0);
  out.mX[3] = (int32_T)(M_idx_9 != 0);
  out.mX[4] = (int32_T)(M_idx_10 != 0);
  out.mX[5] = (int32_T)(M_idx_2 != 0);
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_iassert (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_dp_l (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_dp_i (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_dp_j (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_dp_r (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_init_r (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_init_i (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_cache_r (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_cache_i (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_update_r (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_update_i (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_lock_r (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_lock_i (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_update2_r (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_update2_i (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_lock2_r (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_lock2_i (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  (void)t1;
  (void)sys;
  (void)t2;
  return 0;
}

static int32_T gmt_init_diff (const GlobalMethodTable *sys, const
  NeDynamicSystemInput *t1, GmtMethodOutput *t2)
{
  PmRealVector out;
  (void)t1;
  out = t2->mINIT_DIFF;
  out.mX[0] = 1.0;
  out.mX[1] = 0.0;
  (void)sys;
  (void)t2;
  return 0;
}
