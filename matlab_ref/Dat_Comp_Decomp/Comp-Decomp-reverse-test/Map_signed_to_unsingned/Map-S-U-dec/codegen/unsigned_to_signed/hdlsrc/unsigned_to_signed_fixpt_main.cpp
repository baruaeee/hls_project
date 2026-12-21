#include "unsigned_to_signed_fixptClass.hpp"
#include "unsigned_to_signed_fixptClass_tb.hpp"

int main()
{
  unsigned_to_signed_fixptClass dut;
  unsigned_to_signed_fixptClass_tb tb;
  input_struct inputs;
  output_struct outputs;
  while (!tb.is_stimuli_done()) {
    tb.generate_stimulus(inputs);
    unsigned_to_signed_fixpt_wrapper(inputs.u_in, outputs.e_out);
    tb.check_output(outputs);
  }

  tb.print_pass_fail();
  if (tb.is_sim_passing()) {
    return 0;
  } else {
    return 1;
  }
}
