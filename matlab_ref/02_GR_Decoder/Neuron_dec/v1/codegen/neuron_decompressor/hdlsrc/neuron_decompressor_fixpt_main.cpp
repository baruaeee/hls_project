#include "neuron_decompressor_fixptClass.hpp"
#include "neuron_decompressor_fixptClass_tb.hpp"

int main()
{
  neuron_decompressor_fixptClass dut;
  neuron_decompressor_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    neuron_decompressor_fixpt_wrapper(inputs.residual_in, inputs.predicted_in,
      inputs.reset_rsvd, outputs.x_rec, outputs.predicted);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
