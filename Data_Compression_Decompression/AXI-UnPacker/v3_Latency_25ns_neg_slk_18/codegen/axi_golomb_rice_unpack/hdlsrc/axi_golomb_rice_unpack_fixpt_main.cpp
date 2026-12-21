#include "axi_golomb_rice_unpack_fixptClass.hpp"
#include "axi_golomb_rice_unpack_fixptClass_tb.hpp"

int main()
{
  axi_golomb_rice_unpack_fixptClass dut;
  axi_golomb_rice_unpack_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    axi_golomb_rice_unpack_fixpt_wrapper(inputs.tdata_in, inputs.tvalid_in,
      inputs.tlast_in, inputs.k_in, inputs.reset_rsvd, outputs.q_out,
      outputs.r_out, outputs.u_esc_out, outputs.is_escape_out, outputs.valid_out,
      outputs.last_out, outputs.tready_out);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
