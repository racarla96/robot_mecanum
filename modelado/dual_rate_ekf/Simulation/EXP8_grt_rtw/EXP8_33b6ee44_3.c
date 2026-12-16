/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "nesl_rtw_swl.h"
#include "ssc_ml_fun.h"
#include "EXP8_33b6ee44_3_external_struct.h"
#include "EXP8_33b6ee44_3_externals.h"
#include "EXP8_33b6ee44_3_gmt.h"
#include "EXP8_33b6ee44_3_slc_0.h"
#include "EXP8_33b6ee44_3_slc_1.h"
#include "EXP8_33b6ee44_3_slc_2.h"
#include "EXP8_33b6ee44_3_dc.h"
#include "EXP8_33b6ee44_3_initer.h"

static void sls_destroy(SwitchedLinearSystem *sls)
{
  (void) sls;
}

SwitchedLinearSystem *EXP8_33b6ee44_3(PmAllocator *allocator)
{
  static int32_T diff_indices_[2] = { 4, 1 };

  static PmIntVector diff_indices = { 2U, diff_indices_ };

  static NeDynamicSystemInputSizes sizes = { { 0U, 11U, 1U, 2U, 0U, 5U, 0U, 0U,
      0U, 0U, 0U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, } };

  static SwitchedLinearClump *clumps[3U];
  static SwitchedLinearSystem sls;
  static NeModelParameters modelparams;
  static NeSolverParameters solverparams;
  solverparams = *( ((NeSolverParameters **) allocator)[0]);
  modelparams = *((NeModelParameters *) ( ((NeSolverParameters **) allocator)[1]));
  sls.mSizes = sizes;
  sls.mDiffStateIndices = &diff_indices;
  sls.mGlobalMethodTable = EXP8_33b6ee44_3_gmt(NULL);
  sls.mNumClumps = 3U;
  sls.mClumps = clumps;
  sls.mClumps[0U] = EXP8_33b6ee44_3_slc_0(NULL);
  sls.mClumps[1U] = EXP8_33b6ee44_3_slc_1(NULL);
  sls.mClumps[2U] = EXP8_33b6ee44_3_slc_2(NULL);
  sls.mDiffClump = EXP8_33b6ee44_3_dc(NULL);
  sls.mIniter = EXP8_33b6ee44_3_initer(&modelparams, &solverparams);
  sls.mDaeIniter = NULL;
  sls.mDestroy = sls_destroy;
  return &sls;
}
