/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "ne_ds.h"
#include "EXP8_33b6ee44_2_initer_idae_ds_sys_struct.h"
#include "EXP8_33b6ee44_2_initer_idae_ds_log.h"
#include "EXP8_33b6ee44_2_initer_idae_ds.h"
#include "EXP8_33b6ee44_2_initer_idae_ds_externals.h"
#include "EXP8_33b6ee44_2_initer_idae_ds_external_struct.h"
#include "ssc_ml_fun.h"

int32_T EXP8_33b6ee44_2_initer_idae_ds_log(const NeDynamicSystem *sys, const
  NeDynamicSystemInput *t3, NeDsMethodOutput *t4)
{
  PmRealVector out;
  real_T PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_65;
  real_T PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67;
  real_T U_idx_0;
  real_T U_idx_1;
  real_T X_idx_0;
  real_T X_idx_1;
  real_T X_idx_2;
  real_T X_idx_3;
  real_T X_idx_4;
  real_T X_idx_5;
  U_idx_0 = t3->mU.mX[0];
  U_idx_1 = t3->mU.mX[1];
  X_idx_0 = t3->mX.mX[0];
  X_idx_1 = t3->mX.mX[1];
  X_idx_2 = t3->mX.mX[2];
  X_idx_3 = t3->mX.mX[3];
  X_idx_4 = t3->mX.mX[4];
  X_idx_5 = t3->mX.mX[5];
  out = t4->mLOG;
  PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_65 = X_idx_3 *
    0.2;
  PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67 = (X_idx_0 *
    0.99999999728731392 + X_idx_1 * -1.1174209196874469E-11) + X_idx_4 *
    9.99999997287314E-10;
  out.mX[0] = U_idx_0;
  out.mX[1] = X_idx_3;
  out.mX[2] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_65;
  out.mX[3] = X_idx_3;
  out.mX[4] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_65 *
    5.0;
  out.mX[5] = U_idx_0;
  out.mX[6] = U_idx_0;
  out.mX[7] = U_idx_0;
  out.mX[8] = U_idx_1;
  out.mX[9] = U_idx_1;
  out.mX[10] = U_idx_1;
  out.mX[11] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67;
  out.mX[12] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67;
  out.mX[13] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67;
  out.mX[14] = X_idx_4;
  out.mX[15] = X_idx_4;
  out.mX[16] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67;
  out.mX[17] = X_idx_0;
  out.mX[18] = X_idx_4;
  out.mX[19] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67 *
    PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67 *
    0.0027126860066524891 * 1000.0;
  out.mX[20] = X_idx_5;
  out.mX[21] = X_idx_4;
  out.mX[22] = X_idx_1 * 9.5492965855137211;
  out.mX[23] = -X_idx_5;
  out.mX[24] = X_idx_5 * 70.0;
  out.mX[25] = X_idx_3;
  out.mX[26] = U_idx_1;
  out.mX[27] = -PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67;
  out.mX[28] = X_idx_4;
  out.mX[29] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67 *
    PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67 *
    0.00010371374273958 * 1000.0;
  out.mX[30] = X_idx_4;
  out.mX[31] = X_idx_2;
  out.mX[32] = X_idx_5 * -70.0;
  out.mX[33] = X_idx_5 * -70.0;
  out.mX[34] = U_idx_1;
  out.mX[35] = U_idx_0;
  out.mX[36] = X_idx_5 * -70.0;
  out.mX[37] = PLANTA_Nexus_Nexus_Robot_Wheel_3_DC_Motor_Pololu_37DX70L_701_67;
  out.mX[38] = X_idx_5 * -70.0;
  out.mX[39] = X_idx_5 * -70.0;
  out.mX[40] = X_idx_5 * -66.5;
  out.mX[41] = X_idx_5 * -66.5;
  out.mX[42] = X_idx_5 * -70.0;
  (void)sys;
  (void)t4;
  return 0;
}
