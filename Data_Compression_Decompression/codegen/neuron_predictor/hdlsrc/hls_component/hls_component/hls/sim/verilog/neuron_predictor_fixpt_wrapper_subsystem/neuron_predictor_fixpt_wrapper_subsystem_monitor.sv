//==============================================================
//Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
//Tool Version Limit: 2026.06
//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
//
//==============================================================

`ifndef NEURON_PREDICTOR_FIXPT_WRAPPER_SUBSYSTEM_MONITOR_SV
`define NEURON_PREDICTOR_FIXPT_WRAPPER_SUBSYSTEM_MONITOR_SV

`uvm_analysis_imp_decl(_svr_master_x_in)
`uvm_analysis_imp_decl(_svr_master_reset_rsvd)
`uvm_analysis_imp_decl(_svr_slave_residual)
`uvm_analysis_imp_decl(_svr_slave_predicted)

class neuron_predictor_fixpt_wrapper_subsystem_monitor extends uvm_component;

    neuron_predictor_fixpt_wrapper_reference_model refm;
    neuron_predictor_fixpt_wrapper_scoreboard scbd;

    `uvm_component_utils_begin(neuron_predictor_fixpt_wrapper_subsystem_monitor)
    `uvm_component_utils_end

    uvm_analysis_imp_svr_master_x_in#(svr_pkg::svr_transfer#(11), neuron_predictor_fixpt_wrapper_subsystem_monitor) svr_master_x_in_imp;
    uvm_analysis_imp_svr_master_reset_rsvd#(svr_pkg::svr_transfer#(1), neuron_predictor_fixpt_wrapper_subsystem_monitor) svr_master_reset_rsvd_imp;
    uvm_analysis_imp_svr_slave_residual#(svr_pkg::svr_transfer#(10), neuron_predictor_fixpt_wrapper_subsystem_monitor) svr_slave_residual_imp;
    uvm_analysis_imp_svr_slave_predicted#(svr_pkg::svr_transfer#(11), neuron_predictor_fixpt_wrapper_subsystem_monitor) svr_slave_predicted_imp;

    virtual function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(neuron_predictor_fixpt_wrapper_reference_model)::get(this, "", "refm", refm))
            `uvm_fatal(this.get_full_name(), "No refm from high level")
        `uvm_info(this.get_full_name(), "get reference model by uvm_config_db", UVM_MEDIUM)
        scbd = neuron_predictor_fixpt_wrapper_scoreboard::type_id::create("scbd", this);
    endfunction

    virtual function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
    endfunction

    function new (string name = "", uvm_component parent = null);
        super.new(name, parent);
        svr_master_x_in_imp = new("svr_master_x_in_imp", this);
        svr_master_reset_rsvd_imp = new("svr_master_reset_rsvd_imp", this);
        svr_slave_residual_imp = new("svr_slave_residual_imp", this);
        svr_slave_predicted_imp = new("svr_slave_predicted_imp", this);
    endfunction

    virtual function void write_svr_master_x_in(svr_transfer#(11) tr);
        refm.write_svr_master_x_in(tr);
        scbd.write_svr_master_x_in(tr);
    endfunction

    virtual function void write_svr_master_reset_rsvd(svr_transfer#(1) tr);
        refm.write_svr_master_reset_rsvd(tr);
        scbd.write_svr_master_reset_rsvd(tr);
    endfunction

    virtual function void write_svr_slave_residual(svr_transfer#(10) tr);
        refm.write_svr_slave_residual(tr);
        scbd.write_svr_slave_residual(tr);
    endfunction

    virtual function void write_svr_slave_predicted(svr_transfer#(11) tr);
        refm.write_svr_slave_predicted(tr);
        scbd.write_svr_slave_predicted(tr);
    endfunction
endclass
`endif
