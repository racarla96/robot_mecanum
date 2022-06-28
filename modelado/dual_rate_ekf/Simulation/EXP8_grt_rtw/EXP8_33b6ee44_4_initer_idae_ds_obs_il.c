/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "ne_ds.h"
#include "EXP8_33b6ee44_4_initer_idae_ds_sys_struct.h"
#include "EXP8_33b6ee44_4_initer_idae_ds_obs_il.h"
#include "EXP8_33b6ee44_4_initer_idae_ds.h"
#include "EXP8_33b6ee44_4_initer_idae_ds_externals.h"
#include "EXP8_33b6ee44_4_initer_idae_ds_external_struct.h"
#include "ssc_ml_fun.h"

int32_T EXP8_33b6ee44_4_initer_idae_ds_obs_il(const NeDynamicSystem *sys, const
  NeDynamicSystemInput *t1, NeDsMethodOutput *t2)
{
  PmBoolVector out;
  (void)t1;
  out = t2->mOBS_IL;
  out.mX[0] = true;
  out.mX[1] = true;
  out.mX[2] = true;
  out.mX[3] = false;
  out.mX[4] = true;
  out.mX[5] = true;
  out.mX[6] = true;
  out.mX[7] = true;
  out.mX[8] = true;
  out.mX[9] = true;
  out.mX[10] = true;
  out.mX[11] = true;
  out.mX[12] = false;
  out.mX[13] = false;
  out.mX[14] = false;
  out.mX[15] = true;
  out.mX[16] = true;
  out.mX[17] = false;
  out.mX[18] = false;
  out.mX[19] = false;
  out.mX[20] = true;
  out.mX[21] = true;
  out.mX[22] = true;
  out.mX[23] = true;
  out.mX[24] = true;
  out.mX[25] = true;
  out.mX[26] = true;
  out.mX[27] = true;
  out.mX[28] = true;
  out.mX[29] = true;
  out.mX[30] = true;
  out.mX[31] = true;
  out.mX[32] = true;
  out.mX[33] = true;
  out.mX[34] = true;
  out.mX[35] = true;
  out.mX[36] = false;
  out.mX[37] = true;
  out.mX[38] = true;
  out.mX[39] = true;
  out.mX[40] = true;
  out.mX[41] = true;
  out.mX[42] = true;
  out.mX[43] = true;
  out.mX[44] = true;
  out.mX[45] = true;
  out.mX[46] = true;
  out.mX[47] = true;
  out.mX[48] = true;
  out.mX[49] = false;
  out.mX[50] = true;
  out.mX[51] = true;
  out.mX[52] = true;
  out.mX[53] = true;
  out.mX[54] = true;
  out.mX[55] = true;
  out.mX[56] = true;
  out.mX[57] = true;
  out.mX[58] = false;
  out.mX[59] = true;
  out.mX[60] = true;
  out.mX[61] = true;
  out.mX[62] = true;
  out.mX[63] = true;
  out.mX[64] = true;
  out.mX[65] = true;
  out.mX[66] = false;
  out.mX[67] = false;
  out.mX[68] = true;
  out.mX[69] = true;
  out.mX[70] = true;
  out.mX[71] = true;
  out.mX[72] = true;
  out.mX[73] = true;
  out.mX[74] = true;
  (void)sys;
  (void)t2;
  return 0;
}
