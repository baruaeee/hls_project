# 2026-11-28T14:52:28.700614147
import vitis

client = vitis.create_client()
client.set_workspace(path="hdlsrc")

comp = client.get_component(name="hls_component")
comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

cfg = client.get_config_file(path="/home/exotic/HLS_Thesis/Data_Compression_Decompression/codegen/golomb_rice_encode/hdlsrc/hls_component/hls_config.cfg")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../golomb_rice_encode_fixptClass.hpp", "../golomb_rice_encode_fixpt_main.cpp", "../golomb_rice_encode_fixpt_wrapper.cpp", "../hlsutils.hpp", "../k_in.dat", "../q_in.dat", "../reset_rsvd.dat", "../r_in.dat", "../rt_defines.h", "../rtwtypes.hpp", "../tdata_out_expected.dat", "../tlast_in.dat", "../tlast_out_expected.dat", "../tvalid_out_expected.dat", "../u_in.dat"])

cfg.set_values(key="tb.file", values=["../golomb_rice_encode_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="tb.file", values=["../golomb_rice_encode_fixptClass_tb.hpp"])

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../golomb_rice_encode_fixptClass.hpp", "../golomb_rice_encode_fixpt_main.cpp", "../golomb_rice_encode_fixpt_wrapper.cpp", "../hlsutils.hpp", "../k_in.dat", "../q_in.dat", "../reset_rsvd.dat", "../r_in.dat", "../rt_defines.h", "../rtwtypes.hpp", "../tdata_out_expected.dat", "../tlast_in.dat", "../tlast_out_expected.dat", "../tvalid_out_expected.dat", "../u_in.dat"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../golomb_rice_encode_fixptClass.hpp", "../golomb_rice_encode_fixpt_main.cpp", "../golomb_rice_encode_fixpt_wrapper.cpp", "../hlsutils.hpp", "../k_in.dat", "../q_in.dat", "../reset_rsvd.dat", "../r_in.dat", "../rt_defines.h", "../rtwtypes.hpp", "../tdata_out_expected.dat", "../tlast_in.dat", "../tlast_out_expected.dat", "../tvalid_out_expected.dat", "../u_in.dat"])

cfg.set_values(key="tb.file", values=["../golomb_rice_encode_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../golomb_rice_encode_fixptClass.hpp", "../golomb_rice_encode_fixpt_main.cpp", "../golomb_rice_encode_fixpt_wrapper.cpp", "../hlsutils.hpp", "../k_in.dat", "../q_in.dat", "../reset_rsvd.dat", "../r_in.dat", "../rt_defines.h", "../rtwtypes.hpp", "../tdata_out_expected.dat", "../tlast_in.dat", "../tlast_out_expected.dat", "../tvalid_out_expected.dat", "../u_in.dat"])

cfg.set_values(key="tb.file", values=["../golomb_rice_encode_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../golomb_rice_encode_fixptClass.hpp", "../golomb_rice_encode_fixpt_main.cpp", "../golomb_rice_encode_fixpt_wrapper.cpp", "../hlsutils.hpp", "../k_in.dat", "../q_in.dat", "../reset_rsvd.dat", "../r_in.dat", "../rt_defines.h", "../rtwtypes.hpp", "../tdata_out_expected.dat", "../tlast_in.dat", "../tlast_out_expected.dat", "../tvalid_out_expected.dat", "../u_in.dat"])

cfg.set_values(key="tb.file", values=["../golomb_rice_encode_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../golomb_rice_encode_fixptClass.hpp", "../golomb_rice_encode_fixpt_main.cpp", "../golomb_rice_encode_fixpt_wrapper.cpp", "../hlsutils.hpp", "../k_in.dat", "../q_in.dat", "../reset_rsvd.dat", "../r_in.dat", "../rt_defines.h", "../rtwtypes.hpp", "../tdata_out_expected.dat", "../tlast_in.dat", "../tlast_out_expected.dat", "../tvalid_out_expected.dat", "../u_in.dat"])

cfg.set_values(key="tb.file", values=["../golomb_rice_encode_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../golomb_rice_encode_fixptClass.hpp", "../golomb_rice_encode_fixpt_main.cpp", "../golomb_rice_encode_fixpt_wrapper.cpp", "../hlsutils.hpp", "../k_in.dat", "../q_in.dat", "../reset_rsvd.dat", "../r_in.dat", "../rt_defines.h", "../rtwtypes.hpp", "../tdata_out_expected.dat", "../tlast_in.dat", "../tlast_out_expected.dat", "../tvalid_out_expected.dat", "../u_in.dat"])

cfg.set_values(key="tb.file", values=["../golomb_rice_encode_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../golomb_rice_encode_fixptClass.hpp", "../golomb_rice_encode_fixpt_main.cpp", "../golomb_rice_encode_fixpt_wrapper.cpp", "../hlsutils.hpp", "../k_in.dat", "../q_in.dat", "../reset_rsvd.dat", "../r_in.dat", "../rt_defines.h", "../rtwtypes.hpp", "../tdata_out_expected.dat", "../tlast_in.dat", "../tlast_out_expected.dat", "../tvalid_out_expected.dat", "../u_in.dat"])

cfg.set_values(key="tb.file", values=["../golomb_rice_encode_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

