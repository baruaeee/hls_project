#include "tb.h"

void tb::source()
{
  unsigned long long in_count = 0;
  input_struct ml_in_struct;
  ifin_t ifin_struct;

  p_ifin.reset();
  rst.write( 0 );
  wait(5);
  rst.write( 1 );
  wait();

  bool first_stimulus = true;
  inst.generate_stimulus( ml_in_struct );
  ifin_struct.tdata_in = ml_in_struct.tdata_in;
  ifin_struct.tvalid_in = ml_in_struct.tvalid_in;
  ifin_struct.tlast_in = ml_in_struct.tlast_in;
  ifin_struct.k_in = ml_in_struct.k_in;
  ifin_struct.reset_1 = ml_in_struct.reset_1;

  while( !inst.is_stimuli_done() ) {
    // Start time of the first input is recorded to measure the latency.
    if( in_count == 0) {
      start_time = sc_time_stamp();
    }

    // Generate ML tb data
	if( first_stimulus ) {
	  first_stimulus = false;
	} else {
	  inst.generate_stimulus( ml_in_struct );
	  ifin_struct.tdata_in = ml_in_struct.tdata_in;
	  ifin_struct.tvalid_in = ml_in_struct.tvalid_in;
	  ifin_struct.tlast_in = ml_in_struct.tlast_in;
	  ifin_struct.k_in = ml_in_struct.k_in;
	  ifin_struct.reset_1 = ml_in_struct.reset_1;

	}

    // Send data to axi_golomb_rice_unpack_bitserial_fixpt
    p_ifin.put( ifin_struct );
    in_count++;
  }

  // Wait for sink thread to terminate
  while( true ) {
    p_ifin.put( ifin_struct );
  }
}

void tb::sink()
{
  sc_time current_time, last_time, clock_period;
  double latency, throughput, avg_throughput;
  unsigned long long out_count = 0;

  // First, we need to determine the clock period so we can measure
  // latency in terms of clock cycles. This is accomplished through
  // some SystemC magic code using the "clk" port.

  sc_clock *clk_p = dynamic_cast<sc_clock *>(clk.get_interface());
  clock_period = clk_p->period(); /* get period from the sc_clock object. */

  // reset
  p_ifout.reset();
  wait();
  
  ifout_t ifout_struct;
  output_struct ml_out_struct;
  
  while( !inst.is_checker_done() ) {
        
    // Wait for axi_golomb_rice_unpack_bitserial_fixpt to produce a value
    ifout_struct = p_ifout.get();
    ml_out_struct.u_rec = ifout_struct.u_rec;
    ml_out_struct.u_valid = ifout_struct.u_valid;
    ml_out_struct.tready_out = ifout_struct.tready_out;
    ml_out_struct.saw_tlast = ifout_struct.saw_tlast;

    inst.check_output( ml_out_struct );

    //
    // Check latency
    //
    if (out_count == 0) {
      /* Measure the latency to receive the first output. */
      current_time = sc_time_stamp();
      latency      = (current_time - start_time)/clock_period;
      /* Record the latency in the simulation report. */
      esc_log_latency("axi_golomb_rice_unpack_bitserial_fixpt", (unsigned) latency, "axi_golomb_rice_unpack_bitserial_fixpt_latency");
    } else {
      // measure the throughput (cycles/output) by measuring the time since the last output was received.
      current_time = sc_time_stamp();
      throughput   += (current_time - last_time)/clock_period;
    }
    last_time = current_time;
    out_count++;
  }

  avg_throughput = (throughput / (out_count-1));
  cout << "\nTB: Latency for the first output is " << latency << " cycles.\n";
  cout << "TB: Throughput is " << avg_throughput << " cycles per output.\n\n";

  inst.print_pass_fail();
  if( inst.is_sim_passing() ) {
    esc_log_pass();
  } else {
    esc_log_fail();
  }

  // Sim is now done
  esc_stop();
}

