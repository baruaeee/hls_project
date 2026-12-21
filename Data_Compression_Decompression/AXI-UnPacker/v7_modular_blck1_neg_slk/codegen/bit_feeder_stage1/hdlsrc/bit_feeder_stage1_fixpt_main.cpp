#include "bit_feeder_stage1_fixptClass.hpp"
#include "bit_feeder_stage1_fixptClass_tb.hpp"

int main()
{
  bit_feeder_stage1_fixptClass dut;
  bit_feeder_stage1_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    bit_feeder_stage1_fixpt_wrapper(inputs.tdata_in, inputs.tvalid_in,
      inputs.tlast_in, inputs.consume_bits, inputs.consume_valid,
      inputs.reset_rsvd, outputs.msb_window_32, outputs.avail_out,
      outputs.tready_out, outputs.end_of_stream);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
