/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#ifdef MATLAB_MEX_FILE
#include "tmwtypes.h"
#else
#include "rtwtypes.h"
#endif

#include "nesl_rtw_swl.h"
#include "EXP8_33b6ee44_3.h"
#include "EXP8_33b6ee44_3_simulator.h"

static Simulator * out = NULL;
Simulator *EXP8_33b6ee44_3_simulator_create(void)
{
  if (out == NULL) {
    NeSolverParameters solverparams = { 0, 0, 1, 0, 0, 0.001, 1e-06, 1e-09, 0, 0,
      100, 0, 1, 1, 1e-09, 1, (NeLocalSolverChoice) 4, 0.001, 0, 3, 2, 0, 2,
      (NeLinearAlgebraChoice) 0, (NeEquationFormulationChoice) 0, 1024, 0, 0.001,
      (NePartitionStorageMethod) 0, 1024, (NePartitionMethod) 1, };

    NeModelParameters modelparams = { (NeSolverType) 0, 0.001, 0, 0, 0.001, 0, 0,
      0, 0, (SscLoggingSetting) 0, 577812627, 0, };

    NeSolverParameters * spMp[2];
    spMp[0] = &solverparams;
    spMp[1] = (NeSolverParameters *) &modelparams;

    {
      SwitchedLinearSystem * sls = EXP8_33b6ee44_3((PmAllocator *) spMp);
      out = simulator_create(sls, solverparams, (solverparams.mLinearAlgebra ==
        NE_AUTO_LA) ? get_auto_linear_algebra() : ((solverparams.mLinearAlgebra ==
        NE_FULL_LA) ? get_rtw_linear_algebra() : mc_get_csparse_linear_algebra()),
        NULL, NULL, 0, DAEMON_CHOICE_NONE);
    }
  }

  return out;
}

void EXP8_33b6ee44_3_simulator_destroy(void)
{
  if (out != NULL) {
    out->mDestroy(out);
    out = NULL;
  }
}
