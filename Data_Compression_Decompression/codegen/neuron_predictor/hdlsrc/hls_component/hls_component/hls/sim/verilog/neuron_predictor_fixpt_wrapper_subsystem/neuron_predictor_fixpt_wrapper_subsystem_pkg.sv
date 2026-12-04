//==============================================================
//Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
//Tool Version Limit: 2026.06
//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
//
//==============================================================
`timescale 1ns/1ps 

`ifndef NEURON_PREDICTOR_FIXPT_WRAPPER_SUBSYSTEM_PKG__SV          
    `define NEURON_PREDICTOR_FIXPT_WRAPPER_SUBSYSTEM_PKG__SV      
                                                     
    package neuron_predictor_fixpt_wrapper_subsystem_pkg;               
                                                     
        import uvm_pkg::*;                           
        import file_agent_pkg::*;                    
        import svr_pkg::*;
                                                     
        `include "uvm_macros.svh"                  
                                                     
        `include "neuron_predictor_fixpt_wrapper_config.sv"           
        `include "neuron_predictor_fixpt_wrapper_reference_model.sv"  
        `include "neuron_predictor_fixpt_wrapper_scoreboard.sv"       
        `include "neuron_predictor_fixpt_wrapper_subsystem_monitor.sv"
        `include "neuron_predictor_fixpt_wrapper_virtual_sequencer.sv"
        `include "neuron_predictor_fixpt_wrapper_pkg_sequence_lib.sv" 
        `include "neuron_predictor_fixpt_wrapper_env.sv"              
                                                     
    endpackage                                       
                                                     
`endif                                               
