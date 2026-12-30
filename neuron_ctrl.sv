module neuron_ctrl (
    input  logic       clk,
    input  logic       rst,
    input  logic       start,  // pulse high to begin
    output logic [1:0] idx,    // which input/weight pair: 0 to 3
    output logic       en,     // to the MAC
    output logic       clear,  // to the MAC
    output logic       done    // the MAC total is ready
);

    typedef enum logic [1:0] {IDLE, RUN, DONE} state_t;
    state_t state;

    always_ff @(posedge clk) begin
        if (rst) begin
            state <= IDLE;
            idx   <= 2'd0;
        end else begin
            case (state)
                IDLE: if (start) begin
                    state <= RUN;
                    idx   <= 2'd0;
                end
                RUN: begin
                    idx <= idx + 2'd1;
                    if (idx == 2'd3) state <= DONE;
                end
                DONE:    state <= IDLE;
                default: state <= IDLE;
            endcase
        end
    end

    assign done  = (state == DONE);
    assign en    = (state == RUN);
    assign clear = (state == RUN) && (idx == 2'd0);

endmodule
