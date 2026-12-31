#include "stage_b_predictor_qr_fixptClass.hpp"
#include "stage_b_predictor_qr_fixptClass_tb.hpp"

int main()
{
  stage_b_predictor_qr_fixptClass dut;
  stage_b_predictor_qr_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    stage_b_predictor_qr_fixpt_wrapper(inputs.x_in, inputs.reset_rsvd,
      outputs.residual, outputs.u_out, outputs.k_out, outputs.q_out,
      outputs.r_out, outputs.escape_out, outputs.predicted);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
