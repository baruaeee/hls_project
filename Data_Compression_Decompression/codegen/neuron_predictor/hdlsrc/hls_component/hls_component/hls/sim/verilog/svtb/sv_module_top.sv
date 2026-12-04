//==============================================================
//Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
//Tool Version Limit: 2026.06
//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
//
//==============================================================

`ifndef SV_MODULE_TOP_SV
`define SV_MODULE_TOP_SV


`timescale 1ns/1ps


`include "uvm_macros.svh"
import uvm_pkg::*;
import file_agent_pkg::*;
import svr_pkg::*;
import neuron_predictor_fixpt_wrapper_subsystem_pkg::*;
`include "neuron_predictor_fixpt_wrapper_subsys_test_sequence_lib.sv"
`include "neuron_predictor_fixpt_wrapper_test_lib.sv"


module sv_module_top;


    misc_interface              misc_if ( .clock(apatb_neuron_predictor_fixpt_wrapper_top.AESL_clock), .reset(apatb_neuron_predictor_fixpt_wrapper_top.AESL_reset) );
    assign apatb_neuron_predictor_fixpt_wrapper_top.ap_start = misc_if.tb2dut_ap_start;
    assign misc_if.dut2tb_ap_done = apatb_neuron_predictor_fixpt_wrapper_top.ap_done;
    assign misc_if.dut2tb_ap_ready = apatb_neuron_predictor_fixpt_wrapper_top.ap_ready;
    initial begin
        uvm_config_db #(virtual misc_interface)::set(null, "uvm_test_top.top_env.*", "misc_if", misc_if);
    end


    svr_if #(11)  svr_x_in_if    (.clk  (apatb_neuron_predictor_fixpt_wrapper_top.AESL_clock), .rst(apatb_neuron_predictor_fixpt_wrapper_top.AESL_reset));
    assign apatb_neuron_predictor_fixpt_wrapper_top.x_in = svr_x_in_if.data[10:0];
    assign svr_x_in_if.ready = svr_x_in_if.valid & misc_if.tb2dut_ap_start;
    initial begin
        uvm_config_db #( virtual svr_if#(11) )::set(null, "uvm_test_top.top_env.env_master_svr_x_in.*", "vif", svr_x_in_if);
    end


    svr_if #(1)  svr_reset_rsvd_if    (.clk  (apatb_neuron_predictor_fixpt_wrapper_top.AESL_clock), .rst(apatb_neuron_predictor_fixpt_wrapper_top.AESL_reset));
    assign apatb_neuron_predictor_fixpt_wrapper_top.reset_rsvd = svr_reset_rsvd_if.data[0:0];
    assign svr_reset_rsvd_if.ready = svr_reset_rsvd_if.valid & misc_if.tb2dut_ap_start;
    initial begin
        uvm_config_db #( virtual svr_if#(1) )::set(null, "uvm_test_top.top_env.env_master_svr_reset_rsvd.*", "vif", svr_reset_rsvd_if);
    end


    svr_if #(10)  svr_residual_if    (.clk  (apatb_neuron_predictor_fixpt_wrapper_top.AESL_clock), .rst(apatb_neuron_predictor_fixpt_wrapper_top.AESL_reset));
    assign svr_residual_if.valid = apatb_neuron_predictor_fixpt_wrapper_top.residual_ap_vld;
    assign svr_residual_if.data[9:0] = apatb_neuron_predictor_fixpt_wrapper_top.residual;
    initial begin
        uvm_config_db #( virtual svr_if#(10) )::set(null, "uvm_test_top.top_env.env_slave_svr_residual.*", "vif", svr_residual_if);
    end


    svr_if #(11)  svr_predicted_if    (.clk  (apatb_neuron_predictor_fixpt_wrapper_top.AESL_clock), .rst(apatb_neuron_predictor_fixpt_wrapper_top.AESL_reset));
    assign svr_predicted_if.valid = apatb_neuron_predictor_fixpt_wrapper_top.predicted_ap_vld;
    assign svr_predicted_if.data[10:0] = apatb_neuron_predictor_fixpt_wrapper_top.predicted;
    initial begin
        uvm_config_db #( virtual svr_if#(11) )::set(null, "uvm_test_top.top_env.env_slave_svr_predicted.*", "vif", svr_predicted_if);
    end


    initial begin
        run_test();
    end
endmodule
`endif
