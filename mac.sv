// Signed 8-bit multiply-accumulate (MAC) unit.
//
// On each rising clock edge:
//   rst            -> acc = 0
//   en and clear   -> acc = a*b         (first pair of a new dot product)
//   en             -> acc = acc + a*b   (every later pair)
//   neither        -> acc holds its value
module mac (
    input  logic               clk,
    input  logic               rst,    // synchronous, active high
    input  logic               en,     // a and b are valid this cycle
    input  logic               clear,  // start a new sum (only matters with en)
    input  logic signed [7:0]  a,      // input value
    input  logic signed [7:0]  b,      // weight
    output logic signed [31:0] acc     // running total
);

    // 8-bit x 8-bit signed needs 16 bits: the largest result is -128 * -128 = 16384.
    logic signed [15:0] product;
    assign product = a * b;

    // Sign-extend to 32 bits so negative products stay negative when added.
    logic signed [31:0] product_ext;
    assign product_ext = {{16{product[15]}}, product};

    always_ff @(posedge clk) begin
        if (rst)
            acc <= 32'sd0;
        else if (en)
            acc <= clear ? product_ext : acc + product_ext;
    end

endmodule
