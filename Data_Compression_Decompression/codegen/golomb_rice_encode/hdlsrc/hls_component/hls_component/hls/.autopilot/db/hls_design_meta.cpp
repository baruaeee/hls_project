#include "hls_design_meta.h"
const Port_Property HLS_Design_Meta::port_props[]={
	Port_Property("ap_clk", 1, hls_in, -1, "", "", 1),
	Port_Property("ap_rst", 1, hls_in, -1, "", "", 1),
	Port_Property("ap_start", 1, hls_in, -1, "", "", 1),
	Port_Property("ap_done", 1, hls_out, -1, "", "", 1),
	Port_Property("ap_idle", 1, hls_out, -1, "", "", 1),
	Port_Property("ap_ready", 1, hls_out, -1, "", "", 1),
	Port_Property("q_in", 7, hls_in, 0, "ap_none", "in_data", 1),
	Port_Property("r_in", 8, hls_in, 1, "ap_none", "in_data", 1),
	Port_Property("k_in", 4, hls_in, 2, "ap_none", "in_data", 1),
	Port_Property("u_in", 11, hls_in, 3, "ap_none", "in_data", 1),
	Port_Property("tlast_in", 1, hls_in, 4, "ap_none", "in_data", 1),
	Port_Property("reset_rsvd", 1, hls_in, 5, "ap_none", "in_data", 1),
	Port_Property("tdata_out", 32, hls_out, 6, "ap_vld", "out_data", 1),
	Port_Property("tdata_out_ap_vld", 1, hls_out, 6, "ap_vld", "out_vld", 1),
	Port_Property("tvalid_out", 1, hls_out, 7, "ap_vld", "out_data", 1),
	Port_Property("tvalid_out_ap_vld", 1, hls_out, 7, "ap_vld", "out_vld", 1),
	Port_Property("tlast_out", 1, hls_out, 8, "ap_vld", "out_data", 1),
	Port_Property("tlast_out_ap_vld", 1, hls_out, 8, "ap_vld", "out_vld", 1),
};
const char* HLS_Design_Meta::dut_name = "golomb_rice_encode_fixpt_wrapper";
