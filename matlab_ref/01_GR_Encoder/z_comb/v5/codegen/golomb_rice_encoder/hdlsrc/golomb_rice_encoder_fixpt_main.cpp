#include "golomb_rice_encoder_fixptClass.hpp"
#include "golomb_rice_encoder_fixptClass_tb.hpp"

int main()
{
  golomb_rice_encoder_fixptClass dut;
  golomb_rice_encoder_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    golomb_rice_encoder_fixpt_wrapper(inputs.x_in, inputs.tlast_in,
      inputs.reset_rsvd, outputs.tdata_out, outputs.tvalid_out,
      outputs.tlast_out, outputs.residual, outputs.u_out, outputs.k_out,
      outputs.q_out, outputs.r_out, outputs.predicted, outputs.esc_out);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
