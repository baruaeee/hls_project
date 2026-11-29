set moduleName golomb_rice_encode_fixpt_wrapper
set isTopModule 1
set isCombinational 0
set isDatapathOnly 0
set isPipelined 1
set isPipelined_legacy 1
set pipeline_type function
set FunctionProtocol ap_ctrl_hs
set restart_counter_num 0
set isOneStateSeq 0
set ProfileFlag 0
set StallSigGenFlag 0
set isEnableWaveformDebug 1
set hasInterrupt 0
set DLRegFirstOffset 0
set DLRegItemOffset 0
set svuvm_can_support 1
set cdfgNum 2
set C_modelName {golomb_rice_encode_fixpt_wrapper}
set C_modelType { void 0 }
set ap_memory_interface_dict [dict create]
set C_modelArgList {
	{ q_in int 7 regular  }
	{ r_in int 8 regular  }
	{ k_in int 4 regular  }
	{ u_in int 11 regular  }
	{ tlast_in uint 1 regular  }
	{ reset_rsvd uint 1 regular  }
	{ tdata_out int 32 regular {pointer 1}  }
	{ tvalid_out int 1 regular {pointer 1}  }
	{ tlast_out int 1 regular {pointer 1}  }
}
set hasAXIMCache 0
set l_AXIML2Cache [list]
set AXIMCacheInstDict [dict create]
set C_modelArgMapList {[ 
	{ "Name" : "q_in", "interface" : "wire", "bitwidth" : 7, "direction" : "READONLY"} , 
 	{ "Name" : "r_in", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "k_in", "interface" : "wire", "bitwidth" : 4, "direction" : "READONLY"} , 
 	{ "Name" : "u_in", "interface" : "wire", "bitwidth" : 11, "direction" : "READONLY"} , 
 	{ "Name" : "tlast_in", "interface" : "wire", "bitwidth" : 1, "direction" : "READONLY"} , 
 	{ "Name" : "reset_rsvd", "interface" : "wire", "bitwidth" : 1, "direction" : "READONLY"} , 
 	{ "Name" : "tdata_out", "interface" : "wire", "bitwidth" : 32, "direction" : "WRITEONLY"} , 
 	{ "Name" : "tvalid_out", "interface" : "wire", "bitwidth" : 1, "direction" : "WRITEONLY"} , 
 	{ "Name" : "tlast_out", "interface" : "wire", "bitwidth" : 1, "direction" : "WRITEONLY"} ]}
# RTL Port declarations: 
set portNum 18
set portList { 
	{ ap_clk sc_in sc_logic 1 clock -1 } 
	{ ap_rst sc_in sc_logic 1 reset -1 active_high_sync } 
	{ ap_start sc_in sc_logic 1 start -1 } 
	{ ap_done sc_out sc_logic 1 predone -1 } 
	{ ap_idle sc_out sc_logic 1 done -1 } 
	{ ap_ready sc_out sc_logic 1 ready -1 } 
	{ q_in sc_in sc_lv 7 signal 0 } 
	{ r_in sc_in sc_lv 8 signal 1 } 
	{ k_in sc_in sc_lv 4 signal 2 } 
	{ u_in sc_in sc_lv 11 signal 3 } 
	{ tlast_in sc_in sc_lv 1 signal 4 } 
	{ reset_rsvd sc_in sc_lv 1 signal 5 } 
	{ tdata_out sc_out sc_lv 32 signal 6 } 
	{ tdata_out_ap_vld sc_out sc_logic 1 outvld 6 } 
	{ tvalid_out sc_out sc_lv 1 signal 7 } 
	{ tvalid_out_ap_vld sc_out sc_logic 1 outvld 7 } 
	{ tlast_out sc_out sc_lv 1 signal 8 } 
	{ tlast_out_ap_vld sc_out sc_logic 1 outvld 8 } 
}
set NewPortList {[ 
	{ "name": "ap_clk", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "clock", "bundle":{"name": "ap_clk", "role": "default" }} , 
 	{ "name": "ap_rst", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "reset", "bundle":{"name": "ap_rst", "role": "default" }} , 
 	{ "name": "ap_start", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "start", "bundle":{"name": "ap_start", "role": "default" }} , 
 	{ "name": "ap_done", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "predone", "bundle":{"name": "ap_done", "role": "default" }} , 
 	{ "name": "ap_idle", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "done", "bundle":{"name": "ap_idle", "role": "default" }} , 
 	{ "name": "ap_ready", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "ready", "bundle":{"name": "ap_ready", "role": "default" }} , 
 	{ "name": "q_in", "direction": "in", "datatype": "sc_lv", "bitwidth":7, "type": "signal", "bundle":{"name": "q_in", "role": "default" }} , 
 	{ "name": "r_in", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "r_in", "role": "default" }} , 
 	{ "name": "k_in", "direction": "in", "datatype": "sc_lv", "bitwidth":4, "type": "signal", "bundle":{"name": "k_in", "role": "default" }} , 
 	{ "name": "u_in", "direction": "in", "datatype": "sc_lv", "bitwidth":11, "type": "signal", "bundle":{"name": "u_in", "role": "default" }} , 
 	{ "name": "tlast_in", "direction": "in", "datatype": "sc_lv", "bitwidth":1, "type": "signal", "bundle":{"name": "tlast_in", "role": "default" }} , 
 	{ "name": "reset_rsvd", "direction": "in", "datatype": "sc_lv", "bitwidth":1, "type": "signal", "bundle":{"name": "reset_rsvd", "role": "default" }} , 
 	{ "name": "tdata_out", "direction": "out", "datatype": "sc_lv", "bitwidth":32, "type": "signal", "bundle":{"name": "tdata_out", "role": "default" }} , 
 	{ "name": "tdata_out_ap_vld", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "outvld", "bundle":{"name": "tdata_out", "role": "ap_vld" }} , 
 	{ "name": "tvalid_out", "direction": "out", "datatype": "sc_lv", "bitwidth":1, "type": "signal", "bundle":{"name": "tvalid_out", "role": "default" }} , 
 	{ "name": "tvalid_out_ap_vld", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "outvld", "bundle":{"name": "tvalid_out", "role": "ap_vld" }} , 
 	{ "name": "tlast_out", "direction": "out", "datatype": "sc_lv", "bitwidth":1, "type": "signal", "bundle":{"name": "tlast_out", "role": "default" }} , 
 	{ "name": "tlast_out_ap_vld", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "outvld", "bundle":{"name": "tlast_out", "role": "ap_vld" }}  ]}

set ArgLastReadFirstWriteLatency {
	golomb_rice_encode_fixpt_wrapper {
		q_in {Type I LastRead 0 FirstWrite -1}
		r_in {Type I LastRead 0 FirstWrite -1}
		k_in {Type I LastRead 0 FirstWrite -1}
		u_in {Type I LastRead 0 FirstWrite -1}
		tlast_in {Type I LastRead 0 FirstWrite -1}
		reset_rsvd {Type I LastRead 0 FirstWrite -1}
		tdata_out {Type O LastRead -1 FirstWrite 2}
		tvalid_out {Type O LastRead -1 FirstWrite 2}
		tlast_out {Type O LastRead -1 FirstWrite 2}
		inst_buf_hi_not_empty {Type IO LastRead -1 FirstWrite -1}
		inst_buf_hi {Type IO LastRead -1 FirstWrite -1}
		inst_bit_count {Type IO LastRead -1 FirstWrite -1}
		inst_flush_pending {Type IO LastRead -1 FirstWrite -1}
		inst_flush_word {Type IO LastRead -1 FirstWrite -1}}}

set hasDtUnsupportedChannel 0

set PerformanceInfo {[
	{"Name" : "Latency", "Min" : "2", "Max" : "2"}
	, {"Name" : "Interval", "Min" : "1", "Max" : "1"}
]}

set PipelineEnableSignalInfo {[
	{"Pipeline" : "0", "EnableSignal" : "ap_enable_pp0"}
]}

set Spec2ImplPortList { 
	q_in { ap_none {  { q_in in_data 0 7 } } }
	r_in { ap_none {  { r_in in_data 0 8 } } }
	k_in { ap_none {  { k_in in_data 0 4 } } }
	u_in { ap_none {  { u_in in_data 0 11 } } }
	tlast_in { ap_none {  { tlast_in in_data 0 1 } } }
	reset_rsvd { ap_none {  { reset_rsvd in_data 0 1 } } }
	tdata_out { ap_vld {  { tdata_out out_data 1 32 }  { tdata_out_ap_vld out_vld 1 1 } } }
	tvalid_out { ap_vld {  { tvalid_out out_data 1 1 }  { tvalid_out_ap_vld out_vld 1 1 } } }
	tlast_out { ap_vld {  { tlast_out out_data 1 1 }  { tlast_out_ap_vld out_vld 1 1 } } }
}

set maxi_interface_dict [dict create]

# RTL port scheduling information:
set fifoSchedulingInfoList { 
}

# RTL bus port read request latency information:
set busReadReqLatencyList { 
}

# RTL bus port write response latency information:
set busWriteResLatencyList { 
}

# RTL array port load latency information:
set memoryLoadLatencyList { 
}
