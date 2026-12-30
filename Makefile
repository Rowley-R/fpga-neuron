.PHONY: test wave clean

# Build the simulation and run it.
test:
	verilator -Wall --trace --cc --exe --build --top-module mac mac.sv tb_mac.cpp
	./obj_dir/Vmac

# Open the recorded signals in a waveform viewer.
wave: test
	gtkwave mac.vcd

clean:
	rm -rf obj_dir mac.vcd

.PHONY: relu
relu:
	verilator -Wall --cc --exe --build --Mdir obj_relu --top-module relu relu.sv tb_relu.cpp
	./obj_relu/Vrelu

.PHONY: neuron
neuron:
	verilator -Wall --cc --exe --build --Mdir obj_neuron --top-module neuron neuron.sv neuron_ctrl.sv mac.sv relu.sv tb_neuron.cpp
	./obj_neuron/Vneuron
