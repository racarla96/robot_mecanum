/* Simscape target specific file.
 * This file is generated for the Simscape network associated with the solver block 'EXP8/PLANTA/Nexus/World Frame with gravity/Solver Configuration'.
 */

#include "ne_std.h"
#include "ne_dae_fwd.h"
#include "ne_profiler_fwd.h"
#include "ne_dae_construct.h"
#include "ne_initer_dae.h"
#include "EXP8_33b6ee44_1_initer_idae.h"

SscIniter *EXP8_33b6ee44_1_initer(const NeModelParameters *modelParams, const
  NeSolverParameters *solverParams)
{
  NeSolverParameters ftParams = *solverParams;
  NeDae* idae = NULL;
  ftParams.mUseLocalSolver = false;
  ftParams.mEquationFormulation = NE_TIME_EF;
  EXP8_33b6ee44_1_initer_idae(&idae, modelParams, &ftParams);
  return sec_create_initer(idae, FALSE);
}
