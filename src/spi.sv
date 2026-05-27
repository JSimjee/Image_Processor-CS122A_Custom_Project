module spi_data (
    input wire spi_clk,
    input wire cs_n,       // active low
    input wire mosi,
 
    output reg [7:0] mem_waddr,
    output reg [5:0] mem_wdata,
    output reg mem_we
);

logic [7:0] shift_reg;
logic [2:0] bit_cnt;    // 0–15, bits within current 16-bit value
 
always_ff @(negedge spi_clk) begin
    if (cs_n) begin
        bit_cnt   <= 0;
        mem_we    <= 0;
        mem_waddr <= 0;
        shift_reg <= 0;
    end else begin
        shift_reg <= {shift_reg[6:0], mosi}; // Overwrite the LSB, build the byte right to left
        mem_we  <= 0;
        if (bit_cnt == 7) begin
            mem_wdata <= shift_reg[7:2]; // Ignore bottom two bits because from the Pi's array, the last two bits are 0, and only the first 6 are used for actual color values
            mem_we  <= 1;
            // mem_waddr <= mem_waddr + 1; // Uncomment this and comment the if statement below if it doesn't work
            bit_cnt <= 0;
        end else begin
            bit_cnt <= bit_cnt + 1;
        end
        if (mem_we) begin
            mem_waddr <= mem_waddr + 1;
        end
    end
end

endmodule



// Old always block using 6-bit values on the Pi's array
// always_ff @(negedge spi_clk) begin
//     if (cs_n) begin
//         bit_cnt   <= 0;
//         mem_we    <= 0;
//         mem_waddr <= 0;
//         shift_reg <= 0;
//     end else begin
//         shift_reg <= {shift_reg[6:0], mosi}; // Overwrite the LSB, build the byte right to left
//         mem_we  <= 0;
//         if (bit_cnt == 7) begin
//             mem_wdata <= shift_reg[7:2]; // Ignore bottom two bits because from the Pi's array, the last two bits are 0, and only the first 6 are used for actual color values
//             mem_we  <= 1;
//             // mem_waddr <= mem_waddr + 1; // Uncomment this and comment the if statement below if it doesn't work
//             bit_cnt <= 0;
//         end else begin
//             bit_cnt <= bit_cnt + 1;
//         end
//         if (mem_we) begin
//             mem_waddr <= mem_waddr + 1;
//         end
//     end
// end

// endmodule
 


/*
module spi_data (
    input wire spi_clk,
    input wire cs_n,       // active low
    input wire mosi,
 
    output reg [7:0] mem_waddr,
    output reg [15:0] mem_wdata,
    output reg mem_we
);

logic [15:0] shift_reg;
logic [3:0] bit_cnt;    // 0–15, bits within current 16-bit value
 
always_ff @(negedge spi_clk) begin
    if (cs_n) begin
        bit_cnt   <= 0;
        mem_we    <= 0;
        mem_waddr <= 0;
        shift_reg <= 0;
    end else begin
        shift_reg <= {shift_reg[14:0], mosi};
        mem_we  <= 0;
        if (bit_cnt == 15) begin
            mem_wdata <= {shift_reg[14:0], mosi};
            mem_we  <= 1;
            bit_cnt <= 0;
        end else begin
            bit_cnt <= bit_cnt + 1;
        end
        if (mem_we) begin
            mem_waddr <= mem_waddr + 1;
        end
    end
end
 
endmodule
*/