//==============================================================
//Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
//Tool Version Limit: 2026.06
//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
//
//==============================================================
`ifndef NEURON_PREDICTOR_FIXPT_WRAPPER_CONFIG__SV                        
    `define NEURON_PREDICTOR_FIXPT_WRAPPER_CONFIG__SV                    
                                                            
    class neuron_predictor_fixpt_wrapper_config extends uvm_object;            
                                                            
        int check_ena;                                      
        int cover_ena;                                      
        svr_pkg::svr_config port_x_in_cfg;
        svr_pkg::svr_config port_reset_rsvd_cfg;
        svr_pkg::svr_config port_residual_cfg;
        svr_pkg::svr_config port_predicted_cfg;

        `uvm_object_utils_begin(neuron_predictor_fixpt_wrapper_config)         
        `uvm_field_object(port_x_in_cfg, UVM_DEFAULT)
        `uvm_field_object(port_reset_rsvd_cfg, UVM_DEFAULT)
        `uvm_field_object(port_residual_cfg, UVM_DEFAULT)
        `uvm_field_object(port_predicted_cfg, UVM_DEFAULT)
        `uvm_field_int   (check_ena , UVM_DEFAULT)          
        `uvm_field_int   (cover_ena , UVM_DEFAULT)          
        `uvm_object_utils_end                               

        function new (string name = "neuron_predictor_fixpt_wrapper_config");
            super.new(name);                                
            port_x_in_cfg = svr_pkg::svr_config::type_id::create("port_x_in_cfg");
            port_reset_rsvd_cfg = svr_pkg::svr_config::type_id::create("port_reset_rsvd_cfg");
            port_residual_cfg = svr_pkg::svr_config::type_id::create("port_residual_cfg");
            port_predicted_cfg = svr_pkg::svr_config::type_id::create("port_predicted_cfg");
        endfunction                                         
                                                            
    endclass                                                
                                                            
`endif                                                      
