#include "full_decoder_with_neuron_top_fixptClass.hpp"
#include "full_decoder_with_neuron_top_fixptClass_tb.hpp"

int main()
{
  full_decoder_with_neuron_top_fixptClass dut;
  full_decoder_with_neuron_top_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    full_decoder_with_neuron_top_fixpt_wrapper(inputs.tdata_in, inputs.tvalid_in,
      inputs.tlast_in, inputs.pred_in, inputs.reset_rsvd, outputs.x_rec_out,
      outputs.pred_out, outputs.x_valid, outputs.tready_out,
      outputs.saw_tlast_out);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
