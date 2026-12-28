// ms7004_keys: a PC keyboard on the МС 7004's matrix, for the MiSTer core
// - MiSTer's ps2_key in, the matrix's pressed keys out (rtl/parts/
// ms7004_matrix.sv puts them on the return lines).  The keyboard itself is
// the МС 7004 (rtl/board/ms7004_machine.sv), its own firmware sending the
// codes; this only presses its keys.  The tables: ms7004_keys_pkg
// (tools/ms7004_keys.py, from netlist/ms7004/pc_keys.csv).
//
// Two modes, the menu's.  By position (mode 1): a PC key presses the
// МС 7004 key where it stands, Shift and all, as long as it is held - for
// programs and games that read keys.  By character (mode 0): a PC key gives
// the character on its cap - the МС 7004 key that has it, its ВР pressed or
// let go as the character needs (an «@», Shift+2 on a PC, is Ю/@ unshifted
// in ЛАТ), and РУС/ЛАТ turned over and back for a character the mode at hand
// lacks.  Which mode the machine is in the translator reads off the
// keyboard's ЛАТ indicator (`rus`: dark), which the computer sets.  The
// modifiers - СУ, КМП, ФКС, РУС/ЛАТ - pass by position in both modes, the
// PC's Shift as the МС 7004's ВР between characters.
//
// The firmware scans its matrix every 3.5 ms and takes a key after 2 ms
// more for its bounce (ТО 5.3): each step of a character - РУС/ЛАТ, ВР, the
// key - holds STEP ticks, two scans and more; keys typed meanwhile wait in
// a queue.  A key held is held: the firmware repeats it.  Characters' keys
// are held together, as by position, while they want ВР alike and РУС/ЛАТ
// as it stands - what the firmware does with several (it repeats the first
// and sees no other until that one is let go) is its own; a character that
// wants ВР otherwise, or РУС/ЛАТ turned over, lets the held ones go first.
module ms7004_keys
    import ms7004_keys_pkg::*;
#(
    parameter int STEP = 2_400_000      // 20 ms of the 120 MHz master clock
) (
    input  logic         clk,
    input  logic [10:0]  ps2_key,       // [10] toggles each event, [9] pressed, [8] extended, [7:0] the code
    input  logic         mode,          // 0 by character, 1 by position
    input  logic         rus,           // the machine in РУС mode (the ЛАТ indicator dark)
    output logic [127:0] pressed
);
    // ---- the events, queued -------------------------------------------------
    logic       toggle_was;
    logic [9:0] fifo [8];               // {pressed, code}
    logic [2:0] head, tail;
    logic       empty;
    logic [9:0] ev;                     // the head as it stands now
    logic [8:0] ev_q;                   // the head's code a tick ago: what the tables look up
    assign empty = head == tail;
    assign ev = fifo[head];

    // the modifiers, by position in both modes: the Shifts, Ctrl, the Alts, Caps
    function automatic logic modifier(logic [8:0] code);
        return code == 9'h012 || code == 9'h059 || code == 9'h014 || code == 9'h011 ||
               code == 9'h111 || code == 9'h058;
    endfunction

    // ---- the keys held by position, the PC's Shift ---------------------------------
    logic [127:0] held;
    logic         shift_l, shift_r, pc_shift;
    assign pc_shift = shift_l || shift_r;

    // ---- a character, step by step ----------------------------------------------------
    typedef enum logic [3:0] {
        IDLE, LAT_PRESS, LAT_RELEASE, SET_SHIFT, PRESS, RELEASE, BACK_PRESS, BACK_RELEASE
    } step_t;
    step_t       st;
    logic [22:0] wait_n;
    logic [8:0]  cur;                   // the PC key being typed
    logic [6:0]  place;
    logic [1:0]  need;                  // ВР: 0 as the PC's Shift, 1 let go, 2 pressed
    logic        lat;                   // РУС/ЛАТ turned over for the keys down
    logic        ms_shift, lat_down;
    // ВР as the matrix has it, and how long it has stood: the firmware
    // reports ВР let go (263) after a key pressed 20 ms later in some phases
    // of its loop - the key then taken shifted (Shift then ; came as *) -
    // and a key 2-5 ms after ВР pressed before ВР's 256; 40 ms and 10 ms
    // were always enough on it.  A character's key waits three steps after
    // ВР let go, one after it pressed.
    localparam int SETTLE_UP = 3 * STEP;
    logic        vr_was;
    logic [23:0] vr_age;
    logic        settled;
    assign settled = vr_was ? vr_age >= 24'(STEP) : vr_age >= 24'(SETTLE_UP);
    // the characters' keys down: held together as by position, so long as
    // they want ВР alike and РУС/ЛАТ as it stands (the firmware takes three
    // keys; the matrix carries what is held, as by position)
    localparam int KEYS = 4;
    logic [KEYS-1:0] down;
    logic [8:0]      codes [KEYS];
    logic [6:0]      places [KEYS];
    logic [1:0]      free;              // the first slot up (any, when none is)
    always_comb begin
        free = 2'd0;
        for (int i = KEYS - 1; i >= 0; i--)
            if (!down[i]) free = 2'(i);
    end
    function automatic logic holding(logic [8:0] code);
        for (int i = 0; i < KEYS; i++)
            if (down[i] && codes[i] == code) return 1'b1;
        return 1'b0;
    endfunction
    // the tables looked up for the queue's head two ticks late (they are
    // large, and the queue's read before them misses 120 MHz in one): the
    // head is registered, then looked up; after taking an event the steps
    // wait two ticks for the next
    logic [10:0] found;
    logic [7:0]  pos;
    logic        stood, looked;         // the head has stood a tick, two: found and pos are its

    // the character table as a ROM in block memory, by {code, Shift, РУС}:
    // as logic its lookup was most of a 120 MHz tick
    logic [10:0] characters [2048];
    initial
        for (int i = 0; i < 2048; i++)
            characters[i] = character(i[10:2], i[1], i[0]);

    always_ff @(posedge clk) begin
        ev_q <= ev[8:0];
        found <= characters[{ev_q, pc_shift, rus}];
        pos <= position(ev_q);
        stood <= !empty;
        looked <= stood && !empty;
        toggle_was <= ps2_key[10];
        if (ps2_key[10] != toggle_was && tail + 3'd1 != head) begin
            fifo[tail] <= {ps2_key[9], ps2_key[8:0]};
            tail <= tail + 3'd1;
        end
        vr_was <= !mode && ms_shift;
        if ((!mode && ms_shift) != vr_was) vr_age <= '0;
        else if (vr_age != 24'(SETTLE_UP)) vr_age <= vr_age + 1'b1;
        if (wait_n != '0)
            wait_n <= wait_n - 1'b1;
        else
            step();
    end

    // a key by position: the matrix's key where the PC key stands; the PC's
    // Shifts tracked, and in mode 0 put on ВР only between characters
    task automatic by_position(logic [9:0] e, logic [7:0] p);
        if (e[8:0] == 9'h012) shift_l <= e[9];
        if (e[8:0] == 9'h059) shift_r <= e[9];
        if (p[7] && (mode || (e[8:0] != 9'h012 && e[8:0] != 9'h059)))
            held[p[6:0]] <= e[9];
        if (!mode && (e[8:0] == 9'h012 || e[8:0] == 9'h059) && st == IDLE && down == '0)
            ms_shift <= e[9] || (e[8:0] == 9'h012 ? shift_r : shift_l);
    endtask

    // the queue's head taken: two ticks for the tables' lookup of the next
    task automatic next_event();
        head <= head + 3'd1;
        wait_n <= 23'd2;
    endtask

    task automatic pause(step_t next);
        wait_n <= 23'(STEP);
        st <= next;
    endtask

    // a character's key held with the ones down: ВР as it stands, РУС/ЛАТ
    // not turned over for any of them
    function automatic logic fits(logic turn, logic [1:0] want);
        logic vr = want == 2'd0 ? pc_shift : want == 2'd2;
        return !turn && !lat && !(vr ^ ms_shift);
    endfunction

    task automatic let_go_of(logic [8:0] code);
        logic others = 1'b0;
        for (int i = 0; i < KEYS; i++)
            if (down[i] && codes[i] == code) down[i] <= 1'b0;
            else if (down[i]) others = 1'b1;
        pause(others ? IDLE : RELEASE);
    endtask

    task automatic step();
        case (st)
            IDLE: if (!empty && looked) begin
                if (mode || modifier(ev[8:0])) begin
                    next_event();
                    by_position(ev, pos);
                end else if (!ev[9]) begin                        // a key let go
                    next_event();
                    if (holding(ev[8:0])) let_go_of(ev[8:0]);
                end else if (!found[10]) begin                    // no character
                    next_event();
                end else if (down == '0) begin                    // the first
                    next_event();
                    cur <= ev[8:0];
                    place <= found[9:3];
                    need <= found[2:1];
                    lat <= found[0];
                    st <= found[0] ? LAT_PRESS : SET_SHIFT;
                end else if (fits(found[0], found[2:1])) begin    // on top, as by position
                    if (settled) begin
                        next_event();
                        if (down != '1) begin
                            down[free] <= 1'b1;
                            codes[free] <= ev[8:0];
                            places[free] <= found[9:3];
                            pause(IDLE);
                        end
                    end
                end else begin                                    // the held ones up first
                    down <= '0;
                    pause(RELEASE);
                end
            end
            LAT_PRESS: begin lat_down <= 1'b1; pause(LAT_RELEASE); end
            LAT_RELEASE: begin lat_down <= 1'b0; pause(SET_SHIFT); end
            SET_SHIFT: begin
                ms_shift <= need == 2'd0 ? pc_shift : need == 2'd2;
                pause(PRESS);
            end
            PRESS: if (settled) begin
                down[0] <= 1'b1;
                codes[0] <= cur;
                places[0] <= place;
                pause(IDLE);
            end
            RELEASE: begin ms_shift <= pc_shift; pause(lat ? BACK_PRESS : IDLE); end
            BACK_PRESS: begin lat_down <= 1'b1; pause(BACK_RELEASE); end
            BACK_RELEASE: begin lat_down <= 1'b0; lat <= 1'b0; pause(IDLE); end
            default: st <= IDLE;
        endcase
    endtask

    always_comb begin
        pressed = held;
        for (int i = 0; i < KEYS; i++)
            if (down[i]) pressed[places[i]] = 1'b1;
        if (lat_down) pressed[RUS_LAT] = 1'b1;
        if (!mode && ms_shift) pressed[SHIFT_L] = 1'b1;
    end
endmodule
