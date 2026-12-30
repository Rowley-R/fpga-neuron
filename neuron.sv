module neuron (
    input  logic               clk,
    input  logic               rst,
    input  logic               start,
    input  logic signed [7:0]  x [0:3],  // the 4 inputs
    output logic               done,     // out is ready
    output logic signed [31:0] out
);

    localparam logic signed [31:0] BIAS = 32'sd2;

    // Weight memory: 4 signed bytes, loaded from a file.
    logic signed [7:0] weights [0:3];
    initial $readmemh("weights.hex", weights);

    // Wires between the modules.
    logic [1:0]         idx;
    logic               en, clear;
    logic signed [31:0] acc;

    neuron_ctrl ctrl_i (
        .clk(clk), .rst(rst), .start(start),
        .idx(idx), .en(en), .clear(clear), .done(done)
    );

    mac mac_i (
        .clk(clk), .rst(rst), .en(en), .clear(clear),
        .a(x[idx]),
        .b(weights[idx]),
        .acc(acc)
    );

    relu relu_i (.in(acc + BIAS), .out(out));

endmodule
