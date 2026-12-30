module relu (
input  logic signed [31:0] in,
output logic signed [31:0] out
);
assign out = (in < 0) ? 32'sd0 : in;
endmodule
