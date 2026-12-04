//==============================================================
//Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
//Tool Version Limit: 2026.06
//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
//
//==============================================================
`ifndef NEURON_PREDICTOR_FIXPT_WRAPPER_ENV__SV                                                                                   
    `define NEURON_PREDICTOR_FIXPT_WRAPPER_ENV__SV                                                                               
                                                                                                                    
                                                                                                                    
    class neuron_predictor_fixpt_wrapper_env extends uvm_env;                                                                          
                                                                                                                    
        neuron_predictor_fixpt_wrapper_virtual_sequencer neuron_predictor_fixpt_wrapper_virtual_sqr;                                                      
        neuron_predictor_fixpt_wrapper_config neuron_predictor_fixpt_wrapper_cfg;                                                                         
                                                                                                                    
        svr_pkg::svr_env#(11) env_master_svr_x_in;
        svr_pkg::svr_env#(1) env_master_svr_reset_rsvd;
        svr_pkg::svr_env#(10) env_slave_svr_residual;
        svr_pkg::svr_env#(11) env_slave_svr_predicted;
                                                                                                                    
        neuron_predictor_fixpt_wrapper_reference_model   refm;                                                                         
                                                                                                                    
        neuron_predictor_fixpt_wrapper_subsystem_monitor subsys_mon;                                                                   
                                                                                                                    
        `uvm_component_utils_begin(neuron_predictor_fixpt_wrapper_env)                                                                 
        `uvm_field_object (env_master_svr_x_in,  UVM_DEFAULT | UVM_REFERENCE)
        `uvm_field_object (env_master_svr_reset_rsvd,  UVM_DEFAULT | UVM_REFERENCE)
        `uvm_field_object (env_slave_svr_residual,  UVM_DEFAULT | UVM_REFERENCE)
        `uvm_field_object (env_slave_svr_predicted,  UVM_DEFAULT | UVM_REFERENCE)
        `uvm_field_object (refm, UVM_DEFAULT | UVM_REFERENCE)                                                       
        `uvm_field_object (neuron_predictor_fixpt_wrapper_virtual_sqr, UVM_DEFAULT | UVM_REFERENCE)                                    
        `uvm_field_object (neuron_predictor_fixpt_wrapper_cfg        , UVM_DEFAULT)                                                    
        `uvm_component_utils_end                                                                                    
                                                                                                                    
        function new (string name = "neuron_predictor_fixpt_wrapper_env", uvm_component parent = null);                              
            super.new(name, parent);                                                                                
        endfunction                                                                                                 
                                                                                                                    
        extern virtual function void build_phase(uvm_phase phase);                                                  
        extern virtual function void connect_phase(uvm_phase phase);                                                
        extern virtual task          run_phase(uvm_phase phase);                                                    
                                                                                                                    
    endclass                                                                                                        
                                                                                                                    
    function void neuron_predictor_fixpt_wrapper_env::build_phase(uvm_phase phase);                                                    
        super.build_phase(phase);                                                                                   
        neuron_predictor_fixpt_wrapper_cfg = neuron_predictor_fixpt_wrapper_config::type_id::create("neuron_predictor_fixpt_wrapper_cfg", this);                           
                                                                                                                    
        neuron_predictor_fixpt_wrapper_cfg.port_x_in_cfg.svr_type = svr_pkg::SVR_MASTER ;
        env_master_svr_x_in  = svr_env#(11)::type_id::create("env_master_svr_x_in", this);
        uvm_config_db#(svr_pkg::svr_config)::set(this, "env_master_svr_x_in*", "cfg", neuron_predictor_fixpt_wrapper_cfg.port_x_in_cfg);
        neuron_predictor_fixpt_wrapper_cfg.port_x_in_cfg.prt_type = svr_pkg::AP_NONE;
        neuron_predictor_fixpt_wrapper_cfg.port_x_in_cfg.is_active = svr_pkg::SVR_ACTIVE;
        neuron_predictor_fixpt_wrapper_cfg.port_x_in_cfg.spec_cfg = svr_pkg::NORMAL;
        neuron_predictor_fixpt_wrapper_cfg.port_x_in_cfg.reset_level = svr_pkg::RESET_LEVEL_HIGH;
 
        neuron_predictor_fixpt_wrapper_cfg.port_reset_rsvd_cfg.svr_type = svr_pkg::SVR_MASTER ;
        env_master_svr_reset_rsvd  = svr_env#(1)::type_id::create("env_master_svr_reset_rsvd", this);
        uvm_config_db#(svr_pkg::svr_config)::set(this, "env_master_svr_reset_rsvd*", "cfg", neuron_predictor_fixpt_wrapper_cfg.port_reset_rsvd_cfg);
        neuron_predictor_fixpt_wrapper_cfg.port_reset_rsvd_cfg.prt_type = svr_pkg::AP_NONE;
        neuron_predictor_fixpt_wrapper_cfg.port_reset_rsvd_cfg.is_active = svr_pkg::SVR_ACTIVE;
        neuron_predictor_fixpt_wrapper_cfg.port_reset_rsvd_cfg.spec_cfg = svr_pkg::NORMAL;
        neuron_predictor_fixpt_wrapper_cfg.port_reset_rsvd_cfg.reset_level = svr_pkg::RESET_LEVEL_HIGH;
 
        neuron_predictor_fixpt_wrapper_cfg.port_residual_cfg.svr_type = svr_pkg::SVR_SLAVE ;
        env_slave_svr_residual  = svr_env#(10)::type_id::create("env_slave_svr_residual", this);
        uvm_config_db#(svr_pkg::svr_config)::set(this, "env_slave_svr_residual*", "cfg", neuron_predictor_fixpt_wrapper_cfg.port_residual_cfg);
        neuron_predictor_fixpt_wrapper_cfg.port_residual_cfg.prt_type = svr_pkg::AP_VLD;
        neuron_predictor_fixpt_wrapper_cfg.port_residual_cfg.is_active = svr_pkg::SVR_ACTIVE;
        neuron_predictor_fixpt_wrapper_cfg.port_residual_cfg.spec_cfg = svr_pkg::NORMAL;
        neuron_predictor_fixpt_wrapper_cfg.port_residual_cfg.reset_level = svr_pkg::RESET_LEVEL_HIGH;
 
        neuron_predictor_fixpt_wrapper_cfg.port_predicted_cfg.svr_type = svr_pkg::SVR_SLAVE ;
        env_slave_svr_predicted  = svr_env#(11)::type_id::create("env_slave_svr_predicted", this);
        uvm_config_db#(svr_pkg::svr_config)::set(this, "env_slave_svr_predicted*", "cfg", neuron_predictor_fixpt_wrapper_cfg.port_predicted_cfg);
        neuron_predictor_fixpt_wrapper_cfg.port_predicted_cfg.prt_type = svr_pkg::AP_VLD;
        neuron_predictor_fixpt_wrapper_cfg.port_predicted_cfg.is_active = svr_pkg::SVR_ACTIVE;
        neuron_predictor_fixpt_wrapper_cfg.port_predicted_cfg.spec_cfg = svr_pkg::NORMAL;
        neuron_predictor_fixpt_wrapper_cfg.port_predicted_cfg.reset_level = svr_pkg::RESET_LEVEL_HIGH;
 



        refm = neuron_predictor_fixpt_wrapper_reference_model::type_id::create("refm", this);


        uvm_config_db#(neuron_predictor_fixpt_wrapper_reference_model)::set(this, "*", "refm", refm);


        `uvm_info(this.get_full_name(), "set reference model by uvm_config_db", UVM_LOW)


        subsys_mon = neuron_predictor_fixpt_wrapper_subsystem_monitor::type_id::create("subsys_mon", this);


        neuron_predictor_fixpt_wrapper_virtual_sqr = neuron_predictor_fixpt_wrapper_virtual_sequencer::type_id::create("neuron_predictor_fixpt_wrapper_virtual_sqr", this);
        `uvm_info(this.get_full_name(), "build_phase done", UVM_LOW)
    endfunction


    function void neuron_predictor_fixpt_wrapper_env::connect_phase(uvm_phase phase);
        super.connect_phase(phase);


        neuron_predictor_fixpt_wrapper_virtual_sqr.svr_port_x_in_sqr = env_master_svr_x_in.m_agt.sqr;
        env_master_svr_x_in.m_agt.mon.item_collect_port.connect(subsys_mon.svr_master_x_in_imp);
 
        neuron_predictor_fixpt_wrapper_virtual_sqr.svr_port_reset_rsvd_sqr = env_master_svr_reset_rsvd.m_agt.sqr;
        env_master_svr_reset_rsvd.m_agt.mon.item_collect_port.connect(subsys_mon.svr_master_reset_rsvd_imp);
 
        neuron_predictor_fixpt_wrapper_virtual_sqr.svr_port_residual_sqr = env_slave_svr_residual.s_agt.sqr;
        env_slave_svr_residual.s_agt.mon.item_collect_port.connect(subsys_mon.svr_slave_residual_imp);
 
        neuron_predictor_fixpt_wrapper_virtual_sqr.svr_port_predicted_sqr = env_slave_svr_predicted.s_agt.sqr;
        env_slave_svr_predicted.s_agt.mon.item_collect_port.connect(subsys_mon.svr_slave_predicted_imp);
 
        refm.neuron_predictor_fixpt_wrapper_cfg = neuron_predictor_fixpt_wrapper_cfg;
        `uvm_info(this.get_full_name(), "connect phase done", UVM_LOW)
    endfunction


    task neuron_predictor_fixpt_wrapper_env::run_phase(uvm_phase phase);
        `uvm_info(this.get_full_name(), "neuron_predictor_fixpt_wrapper_env is running", UVM_LOW)
    endtask


`endif
