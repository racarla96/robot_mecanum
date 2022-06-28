/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "nesl_rtw_swl.h"
#include "EXP8_33b6ee44_4_slc_1_sys_struct.h"
#include "EXP8_33b6ee44_4_slc_1f.h"
#include "EXP8_33b6ee44_4_slc_1.h"
#include "EXP8_33b6ee44_4_slc_1_externals.h"
#include "EXP8_33b6ee44_4_slc_1_external_struct.h"
#include "ssc_ml_fun.h"

int32_T EXP8_33b6ee44_4_slc_1f(const SwitchedLinearClump *sys, const
  NeDynamicSystemInput *t6, SlcMethodOutput *t7)
{
  PmRealVector out;
  real_T X_idx_0;
  real_T piece2;
  real_T t0;
  real_T t5;
  int32_T M_idx_0;
  int32_T M_idx_1;
  int32_T M_idx_2;
  M_idx_0 = t6->mM.mX[0];
  M_idx_1 = t6->mM.mX[1];
  M_idx_2 = t6->mM.mX[2];
  X_idx_0 = t6->mX.mX[0];
  out = t7->mF;
  t5 = M_idx_2 != 0 ? -1.0 : 1.0;
  piece2 = -0.0;
  if (M_idx_0 != 0) {
    t0 = -(piece2 * -0.10371374273958);
  } else if (M_idx_1 != 0) {
    t0 = -(piece2 * -0.10371374273958 + 0.0 * t5 * 12.0 / 5.0);
  } else {
    t0 = -(t5 * 12.0 + piece2 * -0.10371374273958);
  }

  if (M_idx_0 != 0) {
    X_idx_0 = 0.0;
  } else if (M_idx_1 != 0) {
    X_idx_0 = -(X_idx_0 * t5 * 12.0 / 5.0);
  } else {
    X_idx_0 = 0.0;
  }

  out.mX[0] = t0 / 2.4 + X_idx_0 / 2.4;
  out.mX[1] = -(piece2 * 2.7126860066524889) / 2.7126860066524889;
  (void)sys;
  (void)t7;
  return 0;
}
