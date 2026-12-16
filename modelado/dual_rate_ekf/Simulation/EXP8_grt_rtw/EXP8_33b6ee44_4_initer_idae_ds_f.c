/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "ne_ds.h"
#include "EXP8_33b6ee44_4_initer_idae_ds_sys_struct.h"
#include "EXP8_33b6ee44_4_initer_idae_ds_f.h"
#include "EXP8_33b6ee44_4_initer_idae_ds.h"
#include "EXP8_33b6ee44_4_initer_idae_ds_externals.h"
#include "EXP8_33b6ee44_4_initer_idae_ds_external_struct.h"
#include "ssc_ml_fun.h"

int32_T EXP8_33b6ee44_4_initer_idae_ds_f(const NeDynamicSystem *sys, const
  NeDynamicSystemInput *t3, NeDsMethodOutput *t4)
{
  PmRealVector out;
  real_T U_idx_0;
  real_T X_idx_0;
  real_T X_idx_1;
  real_T X_idx_3;
  real_T X_idx_4;
  int32_T M_idx_0;
  int32_T M_idx_1;
  int32_T M_idx_2;
  M_idx_0 = t3->mM.mX[0];
  M_idx_1 = t3->mM.mX[1];
  M_idx_2 = t3->mM.mX[2];
  U_idx_0 = t3->mU.mX[0];
  X_idx_0 = t3->mX.mX[0];
  X_idx_1 = t3->mX.mX[1];
  X_idx_3 = t3->mX.mX[3];
  X_idx_4 = t3->mX.mX[4];
  out = t4->mF;
  X_idx_1 = (X_idx_0 * 0.99999999728731392 + X_idx_1 * -1.1174209196874469E-11)
    + X_idx_4 * 9.99999997287314E-10;
  if (U_idx_0 <= 0.0) {
    U_idx_0 = 0.0;
  } else {
    U_idx_0 = U_idx_0 >= 1.0 ? 1.0 : U_idx_0;
  }

  X_idx_0 = M_idx_2 != 0 ? -1.0 : 1.0;
  if (M_idx_0 != 0) {
    X_idx_0 = X_idx_4 - X_idx_1 * -0.10371374273958;
  } else if (M_idx_1 != 0) {
    X_idx_0 = X_idx_4 - (X_idx_1 * -0.10371374273958 + X_idx_3 * X_idx_0 * 12.0 /
                         5.0);
  } else {
    X_idx_0 = X_idx_4 - (X_idx_0 * 12.0 + X_idx_1 * -0.10371374273958);
  }

  out.mX[0] = -0.0;
  out.mX[1] = -0.0;
  out.mX[2] = -0.0;
  out.mX[3] = -U_idx_0;
  out.mX[4] = 0.0;
  out.mX[5] = X_idx_0 / 2.4;
  (void)sys;
  (void)t4;
  return 0;
}
