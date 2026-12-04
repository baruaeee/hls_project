# 2026-12-01T15:35:41.420986449
import vitis

client = vitis.create_client()
client.set_workspace(path="hdlsrc")

comp = client.get_component(name="hls_component")
comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

cfg = client.get_config_file(path="/home/exotic/HLS_Thesis/Data_Compression_Decompression/codegen/neuron_predictor/hdlsrc/hls_component/hls_config.cfg")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="C_SIMULATION")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="SYNTHESIS")

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

comp.run(operation="SYNTHESIS")

cfg.set_values(key="syn.file", values=["../ap_fixed_ostream.hpp", "../hlsutils.hpp", "../neuron_predictor_fixptClass.hpp", "../neuron_predictor_fixpt_main.cpp", "../neuron_predictor_fixpt_wrapper.cpp", "../predicted_expected.dat", "../reset_rsvd.dat", "../residual_expected.dat", "../rt_defines.h", "../rtwtypes.hpp", "../x_in.dat"])

cfg.set_values(key="tb.file", values=["../neuron_predictor_fixptClass_tb.hpp"])

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="CO_SIMULATION")

