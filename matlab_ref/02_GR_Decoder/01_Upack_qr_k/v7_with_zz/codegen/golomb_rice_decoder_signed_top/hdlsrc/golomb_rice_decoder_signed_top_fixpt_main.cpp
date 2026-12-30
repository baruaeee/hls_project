#include "golomb_rice_decoder_signed_top_fixptClass.hpp"
#include "golomb_rice_decoder_signed_top_fixptClass_tb.hpp"

int main()
{
  golomb_rice_decoder_signed_top_fixptClass dut;
  golomb_rice_decoder_signed_top_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    golomb_rice_decoder_signed_top_fixpt_wrapper(inputs.tdata_in,
      inputs.tvalid_in, inputs.tlast_in, inputs.reset_rsvd, outputs.e_rec,
      outputs.e_valid, outputs.tready_out, outputs.saw_tlast);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
