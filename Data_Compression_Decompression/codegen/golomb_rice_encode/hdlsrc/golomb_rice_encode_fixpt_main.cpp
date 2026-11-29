#include "golomb_rice_encode_fixptClass.hpp"
#include "golomb_rice_encode_fixptClass_tb.hpp"

int main()
{
  golomb_rice_encode_fixptClass dut;
  golomb_rice_encode_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    golomb_rice_encode_fixpt_wrapper(inputs.q_in, inputs.r_in, inputs.k_in,
      inputs.u_in, inputs.tlast_in, inputs.reset_rsvd, outputs.tdata_out,
      outputs.tvalid_out, outputs.tlast_out);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
