#include "axi_golomb_rice_unpack_bitserial_fixptClass.hpp"
#include "axi_golomb_rice_unpack_bitserial_fixptClass_tb.hpp"

int main()
{
  axi_golomb_rice_unpack_bitserial_fixptClass dut;
  axi_golomb_rice_unpack_bitserial_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    axi_golomb_rice_unpack_bitserial_fixpt_wrapper(inputs.tdata_in,
      inputs.tvalid_in, inputs.tlast_in, inputs.k_in, inputs.reset_rsvd,
      outputs.u_rec, outputs.u_valid, outputs.tready_out, outputs.saw_tlast);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
