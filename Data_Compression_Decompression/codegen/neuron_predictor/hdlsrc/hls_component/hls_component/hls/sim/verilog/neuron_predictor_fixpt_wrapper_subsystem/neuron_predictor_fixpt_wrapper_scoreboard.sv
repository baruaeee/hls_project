//==============================================================
//Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
//Tool Version Limit: 2026.06
//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
//
//==============================================================
`ifndef NEURON_PREDICTOR_FIXPT_WRAPPER_SCOREBOARD__SV                                                       
    `define NEURON_PREDICTOR_FIXPT_WRAPPER_SCOREBOARD__SV                                                   
                                                                                               
    `define AUTOTB_TVOUT_residual_residual_wrapc  "../tv/rtldatafile/rtl.neuron_predictor_fixpt_wrapper.autotvout_residual.dat"
    `define AUTOTB_TVOUT_predicted_predicted_wrapc  "../tv/rtldatafile/rtl.neuron_predictor_fixpt_wrapper.autotvout_predicted.dat"
                                                                                               
    class neuron_predictor_fixpt_wrapper_scoreboard extends uvm_component;                                        
                                                                                               
        neuron_predictor_fixpt_wrapper_reference_model refm;                                                      
                                                                                               
        typedef integer TRANS_SIZE_QUEUE_TYPE [$];                                      
        TRANS_SIZE_QUEUE_TYPE TVOUT_transaction_size_queue;                                
        int write_file_done_residual_residual;                                                          
        int write_file_done_predicted_predicted;                                                          
        int write_section_done_residual_residual = 0;                                                   
        int write_section_done_predicted_predicted = 0;                                                   
                                                                                           
        file_agent_pkg::file_write_agent#(10) file_wr_port_residual_residual;
    svr_transfer#(10) residual_apvld_rxtr;
        file_agent_pkg::file_write_agent#(11) file_wr_port_predicted_predicted;
    svr_transfer#(11) predicted_apvld_rxtr;
                                                                                               
        `uvm_component_utils_begin(neuron_predictor_fixpt_wrapper_scoreboard)                                     
        `uvm_field_object(refm  , UVM_DEFAULT)                                                 
        `uvm_field_queue_int(TVOUT_transaction_size_queue, UVM_DEFAULT)                    
        `uvm_field_object(file_wr_port_residual_residual, UVM_DEFAULT)
        `uvm_field_int(write_file_done_residual_residual, UVM_DEFAULT)
        `uvm_field_int(write_section_done_residual_residual, UVM_DEFAULT)
        `uvm_field_object(file_wr_port_predicted_predicted, UVM_DEFAULT)
        `uvm_field_int(write_file_done_predicted_predicted, UVM_DEFAULT)
        `uvm_field_int(write_section_done_predicted_predicted, UVM_DEFAULT)
        `uvm_component_utils_end                                                               
                                                                                               
        virtual function void build_phase(uvm_phase phase);                                    
            if (!uvm_config_db #(neuron_predictor_fixpt_wrapper_reference_model)::get(this, "", "refm", refm))
                `uvm_fatal(this.get_full_name(), "No refm from high level")                  
            `uvm_info(this.get_full_name(), "get reference model by uvm_config_db", UVM_MEDIUM) 
                                                                                               
            file_wr_port_residual_residual = file_agent_pkg::file_write_agent#(10)::type_id::create("file_wr_port_residual_residual", this);
            file_wr_port_predicted_predicted = file_agent_pkg::file_write_agent#(11)::type_id::create("file_wr_port_predicted_predicted", this);
        endfunction                                                                            
                                                                                               
        function new (string name = "", uvm_component parent = null);                        
            super.new(name, parent);                                                           
            write_file_done_residual_residual = 0;                                                          
            write_file_done_predicted_predicted = 0;                                                          
        endfunction                                                                            
                                                                                               
        virtual task run_phase(uvm_phase phase);                                               
            create_TVOUT_transaction_size_queue_by_depth(1);
            file_wr_port_residual_residual.config_file(   
                    `AUTOTB_TVOUT_residual_residual_wrapc,
                    TVOUT_transaction_size_queue                            
                );                                                          
                                                                            
            create_TVOUT_transaction_size_queue_by_depth(1);
            file_wr_port_predicted_predicted.config_file(   
                    `AUTOTB_TVOUT_predicted_predicted_wrapc,
                    TVOUT_transaction_size_queue                            
                );                                                          
                                                                            

            fork                                                                               
                                                                                               
                forever begin
                    @refm.dut2tb_ap_done;
                    `uvm_info(this.get_full_name(), "receive dut2tb_ap_done and do axim dump", UVM_LOW)
            if (residual_apvld_rxtr) file_wr_port_residual_residual.write_TVOUT_data(residual_apvld_rxtr.data[9: 0]);
                    file_wr_port_residual_residual.receive_ap_done();
             residual_apvld_rxtr = null;
            if (predicted_apvld_rxtr) file_wr_port_predicted_predicted.write_TVOUT_data(predicted_apvld_rxtr.data[10: 0]);
                    file_wr_port_predicted_predicted.receive_ap_done();
             predicted_apvld_rxtr = null;
                end                                                                            
                begin                                                                          
                    @refm.finish;                                                              
                    `uvm_info(this.get_full_name(), "receive FINISH", UVM_LOW)               
                    file_wr_port_residual_residual.wait_write_file_done();
                    file_wr_port_predicted_predicted.wait_write_file_done();
                end                                                                            
                begin                                                                      
                    forever begin                                                              
                        wait(write_section_done_residual_residual && write_section_done_predicted_predicted);                          
                        write_section_done_residual_residual = 0;                                               
                        write_section_done_predicted_predicted = 0;                                               
                        -> refm.allsvr_output_done;                                         
                    end                                                                        
                end                                                                        
            join                                                                               
        endtask                                                                                
                                                                                               
        virtual function void create_TVOUT_transaction_size_queue_by_depth(integer depth); 
            integer i;                                                                     
            TVOUT_transaction_size_queue.delete();                                         
            for (i = 0; i < 256; i++)                                    
                TVOUT_transaction_size_queue.push_back(depth);                             
        endfunction                                                                        
                                                                                           
        virtual function void write_svr_master_x_in(svr_transfer#(11) tr);
            `uvm_info(this.get_full_name(), "port x_in collected one pkt", UVM_DEBUG);          
        endfunction
                   
        virtual function void write_svr_master_reset_rsvd(svr_transfer#(1) tr);
            `uvm_info(this.get_full_name(), "port reset_rsvd collected one pkt", UVM_DEBUG);          
        endfunction
                   
        virtual function void write_svr_slave_residual(svr_transfer#(10) tr);
            `uvm_info(this.get_full_name(), "port residual collected one pkt", UVM_DEBUG);          
             residual_apvld_rxtr = tr;
            write_section_done_residual_residual = 1;
        endfunction
                   
        virtual function void write_svr_slave_predicted(svr_transfer#(11) tr);
            `uvm_info(this.get_full_name(), "port predicted collected one pkt", UVM_DEBUG);          
             predicted_apvld_rxtr = tr;
            write_section_done_predicted_predicted = 1;
        endfunction
                   
    endclass                                                                                   
                                                                                               
`endif                                                                                         
