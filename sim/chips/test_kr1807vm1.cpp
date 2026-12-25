// КР1807ВМ1 at its pins: power-up, each instruction's length against the
// T-11 Engineering Specification (App. B microcycles), interrupts, and what
// the documents leave open as the die settles it (docs/t11-model.md).
#include <doctest/doctest.h>

#include "Vkr1807vm1.h"
#include "cpu_bench.h"

#include <cstdint>
#include <string>
#include <vector>

namespace {

using Bench = CpuBench<Vkr1807vm1>;
constexpr int T = Bench::kTicksPerT;

// Registers set up for the cases: R0 = 2000, R1 = 2100, R2 = 2200, with
// pointers and a NOP wherever the cases look.
const std::vector<std::uint16_t> kSetup = {
    012700, 002000,     // MOV #2000, R0
    012701, 002100,     // MOV #2100, R1
    012702, 002200,     // MOV #2200, R2
};

void memory_for_cases(Bench& b)
{
    for (std::uint16_t a = 01000; a < 03000; a = static_cast<std::uint16_t>(a + 2))
        b.word(a) = 002400;                         // pointers into a quiet area
    b.word(001776) = 002400;
    for (std::uint16_t a = 002400; a < 002500; a = static_cast<std::uint16_t>(a + 2))
        b.word(a) = 000240;                         // NOPs
    b.word(000030) = 002400;                        // EMT vector
    b.word(000032) = 000340;
    b.word(000376) = 002400;                        // RTS / RTI pop this
    b.word(000400) = 000340;
}

// The T from the case's fetch to the next fetch.
int length_of(const std::vector<std::uint16_t>& instruction)
{
    Bench b;
    memory_for_cases(b);
    std::vector<std::uint16_t> program = kSetup;
    program.insert(program.end(), instruction.begin(), instruction.end());
    program.push_back(000240);
    b.load(0172000, program);
    b.power_up();
    b.run_fetches(5);
    const auto f = b.fetches();
    REQUIRE(f.size() >= 5);
    return static_cast<int>(f[4].tick - f[3].tick) / T;
}

struct Case {
    const char* name;
    std::vector<std::uint16_t> words;
    int microcycles;
    int extra_t = 0;                    // φD of an ASPI inside it
};

}  // namespace

TEST_CASE("КР1807ВМ1: power-up - -BCLR, the mode, the first fetch at the start address")
{
    Bench b;
    b.load(0172000, {000240, 000240});
    b.power_up();
    b.run_fetches(1);
    const auto f = b.fetches();
    REQUIRE(f.size() == 1);
    CHECK(f[0].address == 0172000);
    const double bclr_t = static_cast<double>(b.bclr_rose - b.pup_fell()) / T;
    CHECK(bclr_t >= 99.0);                          // tPBU 99T..100T
    CHECK(bclr_t <= 100.0);
    // the fetch begins a T before -RAS falls; tPFF 295T..315T
    const double fetch_t = static_cast<double>(f[0].tick - b.pup_fell()) / T - 1.0;
    CHECK(fetch_t >= 295.0);
    CHECK(fetch_t <= 315.0);
    // before it, no -RAS at all and one ASPI
    REQUIRE(b.log.size() == 2);
    CHECK(b.log[0].kind == Bench::Kind::Aspi);
}

TEST_CASE("КР1807ВМ1: the length of each instruction, App. B microcycles x 3T")
{
    const std::vector<Case> cases = {
        {"CLR R0", {005000}, 4},            {"CLR (R0)", {005010}, 7},
        {"CLR (R0)+", {005020}, 7},         {"CLR @(R0)+", {005030}, 9},
        {"CLR -(R0)", {005040}, 8},         {"CLR @-(R0)", {005050}, 10},
        {"CLR 10(R0)", {005060, 010}, 10},  {"CLR @10(R0)", {005070, 010}, 12},
        {"TST R0", {005700}, 4},            {"TST (R0)", {005710}, 6},
        {"TST @(R0)+", {005730}, 8},        {"TST -(R0)", {005740}, 7},
        {"TST @10(R0)", {005770, 010}, 11}, {"INCB (R0)+", {0105220}, 7},
        {"MOV R0,R1", {010001}, 4},         {"MOV (R0),(R1)", {011011}, 9},
        {"MOV #5,R1", {012701, 5}, 6},      {"MOV @10(R0),@20(R1)", {017071, 010, 020}, 19},
        {"MOV -(R0),@-(R1)", {014051}, 13}, {"MOVB (R0)+,R1", {0112001}, 6},
        {"CMP R0,R1", {020001}, 4},         {"CMP (R0),(R1)", {021011}, 8},
        {"CMP @#2000,10(R1)", {023761, 02000, 010}, 13},
        {"ADD -(R0),-(R1)", {064041}, 11},  {"BIT @(R0)+,R1", {033001}, 8},
        {"SUB R0,@(R1)+", {0160031}, 9},     {"BISB R0,(R1)", {0150011}, 7},
        {"XOR R0,R1", {074001}, 4},         {"XOR R0,(R1)", {074011}, 7},
        {"SWAB R1", {000301}, 4},           {"SXT R1", {006701}, 4},
        {"MFPS R1", {0106701}, 4},           {"MFPS (R1)", {0106711}, 7},
        {"MTPS R0", {0106400}, 8},           {"MTPS (R0)", {0106410}, 10},
        {"MTPS @10(R0)", {0106470, 010}, 15},
        {"JMP (R0)", {000110}, 5},          {"JMP (R0)+", {000120}, 6},
        {"JMP @(R0)+", {000130}, 6},        {"JMP -(R0)", {000140}, 6},
        {"JMP @-(R0)", {000150}, 7},        {"JMP 400(R0)", {000160, 0400}, 7},
        {"JMP @10(R0)", {000170, 010}, 9},
        {"JSR PC,(R0)", {004710}, 9},       {"JSR R5,@10(R0)", {004570, 010}, 13},
        {"RTS PC", {000207}, 7},            {"SOB R0,.", {077001}, 6},
        {"BR .+2", {000400}, 4},            {"BNE .+2", {001000}, 4},
        {"NOP", {000240}, 6},               {"SEC", {000261}, 6},
        {"MFPT", {000007}, 5},              {"EMT 0", {0104000}, 16},
        {"RTI", {000002}, 8},               {"RTT", {000006}, 8},
        {"HALT", {000000}, 15, 1},          {"RESET", {000005}, 39, 1},
        // App. B has no row for these traps; the die's times
        {"JMP R0", {000100}, 16},           {"JSR R5,R0", {004500}, 16},
        {"000010", {000010}, 17},           {"000210", {000210}, 17},
        {"MARK", {006400}, 17},             {"MFPI", {006500}, 17},
        {"MUL", {070000}, 17},              {"FPP", {0170000}, 17},
    };
    for (const Case& c : cases) {
        CAPTURE(std::string(c.name));
        CHECK(length_of(c.words) == 3 * c.microcycles + c.extra_t);
    }
}

TEST_CASE("КР1807ВМ1: the T-11's own source values (UG §B.2)")
{
    Bench b;
    b.load(0172000, {012700, 002000,            // MOV #2000, R0
                     010020,                    // MOV R0, (R0)+: R0 + 2 is stored
                     012701, 002100,            // MOV #2100, R1
                     010141,                    // MOV R1, -(R1): R1 - 2 is stored
                     012702, 002200,            // MOV #2200, R2
                     010762, 000010,            // MOV PC, 10(R2) at 172020: 172024
                     000240});
    b.power_up();
    b.run_fetches(8);
    CHECK(b.word(002000) == 002002);
    CHECK(b.word(002076) == 002076);
    CHECK(b.word(002210) == 0172024);
}

TEST_CASE("КР1807ВМ1: a level-4 request is masked at priority 7, taken at 0 through 060")
{
    Bench b;
    memory_for_cases(b);
    b.word(000060) = 002400;
    b.word(000062) = 000340;
    b.load(0172000, {012706, 001000,            // MOV #1000, SP
                     000240,                    // NOP
                     0106427, 000000,            // MTPS #0
                     000240, 000240});
    b.ai = static_cast<std::uint8_t>(0xFF & ~(1u << 4) & ~(1u << 3));  // -CP0, -CP1 low: level 4, 060
    b.power_up();
    b.run_fetches(4);
    const auto f = b.fetches();
    REQUIRE(f.size() == 4);
    CHECK(f[1].address == 0172004);             // masked: the NOP runs
    CHECK(f[2].address == 0172006);             // MTPS #0
    CHECK(f[3].address == 002400);              // taken at its end: the handler
    // after MTPS's read of #0: IACK, PS and PC pushed below 1000, the vector
    std::vector<Bench::Access> after;
    for (const auto& a : b.log)
        if (a.tick > f[2].tick && a.tick < f[3].tick) after.push_back(a);
    REQUIRE(after.size() == 6);
    CHECK(after[0].kind == Bench::Kind::Read);  // the #0
    CHECK(after[1].kind == Bench::Kind::Iack);
    CHECK(after[2].kind == Bench::Kind::Write);
    CHECK(after[2].address == 000776);
    CHECK(after[2].data == 000000);             // the PS: priority 0
    CHECK(after[3].kind == Bench::Kind::Write);
    CHECK(after[3].address == 000774);
    CHECK(after[3].data == 0172012);            // the PC after MTPS
    CHECK(after[4].address == 000060);
    CHECK(after[5].address == 000062);
    // MTPS #0, then I N N W Ref N W R R N: 14 microcycles and IACK's φD
    CHECK(static_cast<int>(f[3].tick - f[2].tick) / T == 3 * 10 + 3 * 14 + 1);
}

// ── Against the die ─────────────────────────────────────────────────────
// Where the documents leave the processor open or contradict each other:
// the answers of the gate-level model of the KR1807VM1 / DC310 die
// (1801BM1/cpu11, t11), run beside this model on the same programs.

namespace {

constexpr std::uint16_t kHandler = 002000;      // a vector's service: NOP, BR .
constexpr std::uint16_t kTraced = 002100;       // the trace trap's: BR .

// SP at 1000, the vectors to kHandler (PS 340) but 14 to kTraced; the
// program at 172000 behind MOV #1000, SP.
void die_case(Bench& b, const std::vector<std::uint16_t>& program)
{
    for (std::uint16_t v = 0; v < 0400; v = static_cast<std::uint16_t>(v + 4)) {
        b.word(v) = kHandler;
        b.word(static_cast<std::uint16_t>(v + 2)) = 000340;
    }
    b.word(000014) = kTraced;
    b.load(kHandler, {000240, 000777});
    b.load(kTraced, {000777});
    std::vector<std::uint16_t> code = {012706, 001000};
    code.insert(code.end(), program.begin(), program.end());
    b.load(0172000, code);
    b.power_up();
}

// The program pushes `ps` and `pc` (the address after the RTT) and RTTs to
// them: the instruction after it runs with PS `ps` - T set lets it run, then
// traces it.  `after` follows the RTT.
std::vector<std::uint16_t> rtt_to(std::uint16_t ps, const std::vector<std::uint16_t>& after)
{
    std::vector<std::uint16_t> p = {012746, ps, 012746, 0172016, 000006};
    p.insert(p.end(), after.begin(), after.end());
    return p;
}

std::vector<Bench::Access> writes_after(const Bench& b, std::uint64_t tick)
{
    std::vector<Bench::Access> w;
    for (const auto& a : b.log)
        if (a.kind == Bench::Kind::Write && a.tick > tick) w.push_back(a);
    return w;
}

}  // namespace

TEST_CASE("КР1807ВМ1 as the die: JMP and JSR with a register destination trap through 4")
{
    for (std::uint16_t op : {std::uint16_t{000100}, std::uint16_t{004500}}) {
        CAPTURE(op);
        Bench b;
        die_case(b, {op});
        b.word(000010) = kTraced;                   // 10 would go elsewhere
        b.run_fetches(3);
        const auto f = b.fetches();
        REQUIRE(f.size() == 3);
        CHECK(f[2].address == kHandler);
    }
}

TEST_CASE("КР1807ВМ1 as the die: JSR SP pushes SP as the push moved it")
{
    Bench b;
    die_case(b, {012701, 002200, 004611});          // JSR SP,(R1)
    b.word(002200) = 000777;
    b.run_fetches(4);
    const auto f = b.fetches();
    REQUIRE(f.size() == 4);
    const auto w = writes_after(b, f[2].tick);
    REQUIRE(!w.empty());
    CHECK(w[0].address == 000776);
    CHECK(w[0].data == 000776);
}

TEST_CASE("КР1807ВМ1 as the die: RTS SP leaves SP holding the word it popped")
{
    // RTS SP jumps to the stack, 776, which holds MOV SP,-(SP): with SP
    // the popped 010646 it stores at 010644
    Bench b;
    die_case(b, {012746, 010646, 000206});
    b.word(001000) = 000777;
    b.run_fetches(5);
    const auto f = b.fetches();
    REQUIRE(f.size() == 5);
    CHECK(f[3].address == 000776);
    const auto w = writes_after(b, f[3].tick);
    REQUIRE(!w.empty());
    CHECK(w[0].address == 010644);
}

TEST_CASE("КР1807ВМ1 as the die: a service whose new PS has T is traced before its first instruction")
{
    Bench b;
    die_case(b, {0104000});                         // EMT
    b.word(000032) = 000020;
    b.run_fetches(3);
    const auto f = b.fetches();
    REQUIRE(f.size() == 3);
    CHECK(f[2].address == kTraced);
    const auto w = writes_after(b, f[1].tick);
    REQUIRE(w.size() >= 4);
    CHECK(w[3].data == kHandler);                   // the trace pushed the handler's start
}

TEST_CASE("КР1807ВМ1 as the die: the trace trap only while the PS has T")
{
    SUBCASE("a trap begun under T through a vector without T") {
        Bench b;
        die_case(b, rtt_to(000020, {0104000}));     // EMT under T, its vector PS 340
        b.run_fetches(7);
        const auto f = b.fetches();
        REQUIRE(f.size() == 7);
        CHECK(f[5].address == kHandler);
        CHECK(f[6].address == kHandler + 2);
    }
    SUBCASE("HALT under T") {
        Bench b;
        die_case(b, rtt_to(000020, {000000}));
        b.run_fetches(6);
        const auto f = b.fetches();
        REQUIRE(f.size() == 6);
        CHECK(f[5].address == 0172004);
    }
}

TEST_CASE("КР1807ВМ1 as the die: RTI and RTT run under T")
{
    // the first RTT returns under T to the second return, which returns to
    // NOP, BR . with PS `ps`
    const auto twice = [](std::uint16_t second, std::uint16_t ps) {
        Bench b;
        die_case(b, {012746, ps, 012746, 0172030, 012746, 000020, 012746, 0172026,
                     000006, second, 000240, 000777});
        b.run_fetches(9);
        return b.fetches();
    };
    SUBCASE("RTI to a PS without T: not traced") {
        const auto f = twice(000002, 0);
        REQUIRE(f.size() == 9);
        CHECK(f[7].address == 0172030);
        CHECK(f[8].address == 0172032);
    }
    SUBCASE("RTT to a PS without T: not traced") {
        const auto f = twice(000006, 0);
        REQUIRE(f.size() == 9);
        CHECK(f[7].address == 0172030);
        CHECK(f[8].address == 0172032);
    }
    SUBCASE("RTI to a PS with T: traced at once") {
        const auto f = twice(000002, 000020);
        REQUIRE(f.size() == 9);
        CHECK(f[7].address == kTraced);
    }
    SUBCASE("RTT to a PS with T: the NOP runs, then the trace, 11 microcycles") {
        const auto f = twice(000006, 000020);
        REQUIRE(f.size() == 9);
        CHECK(f[7].address == 0172030);
        CHECK(f[8].address == kTraced);
        CHECK(static_cast<int>(f[7].tick - f[6].tick) / T == 3 * 11);
    }
}

TEST_CASE("КР1807ВМ1 as the die: the trace goes before -PF; RTT to T holds -PF back, not -HLT")
{
    // the pin goes low as the RTT is fetched, NOP under T behind it
    const auto run = [](Bench& b, std::uint8_t ai) {
        die_case(b, rtt_to(000020, {000240, 000240}));
        b.run_fetches(4);
        b.ai = ai;
        b.run_fetches(6);
    };
    SUBCASE("-PF: the NOP, its trace, then the power fail") {
        Bench b;
        run(b, 0xBF);
        const auto f = b.fetches();
        REQUIRE(f.size() >= 5);
        CHECK(f[4].address == 0172016);
        const auto w = writes_after(b, f[4].tick);
        REQUIRE(w.size() >= 4);
        CHECK(w[1].data == 0172020);                // the trace
        CHECK(w[3].data == kTraced);                // then PF, before the trace's handler
    }
    SUBCASE("-HLT: taken at the RTT's end, 10 microcycles after its fetch") {
        Bench b;
        run(b, 0x7F);
        const auto f = b.fetches();
        REQUIRE(f.size() >= 5);
        const auto w = writes_after(b, f[3].tick);
        REQUIRE(w.size() >= 2);
        CHECK(w[1].data == 0172016);
        CHECK(static_cast<int>(w[0].tick - f[3].tick) / T == 30);
    }
}

TEST_CASE("КР1807ВМ1 as the die: the trace trap's service, 15 microcycles")
{
    Bench b;
    die_case(b, rtt_to(000020, {000240}));          // NOP under T
    b.run_fetches(6);
    const auto f = b.fetches();
    REQUIRE(f.size() == 6);
    CHECK(f[5].address == kTraced);
    CHECK(static_cast<int>(f[5].tick - f[4].tick) / T == 3 * (6 + 15));
}

TEST_CASE("КР1807ВМ1 as the die: WAIT's first ASPI 11T after its fetch")
{
    Bench b;
    die_case(b, {000001});
    b.run_ticks(2000 * T);
    const auto f = b.fetches();
    REQUIRE(f.size() == 2);
    std::uint64_t aspi = 0;
    for (const auto& a : b.log)
        if (a.kind == Bench::Kind::Aspi && a.tick > f[1].tick) { aspi = a.tick; break; }
    REQUIRE(aspi != 0);
    CHECK(static_cast<int>(aspi - f[1].tick) / T == 11);
}

TEST_CASE("КР1807ВМ1 as the die: WAIT serves what its ASPI saw after the loop's two NOPs")
{
    Bench b;
    die_case(b, {0106427, 000000, 000001});         // MTPS #0, WAIT
    b.word(000060) = kHandler;
    b.run_ticks(400 * T);
    b.ai = static_cast<std::uint8_t>(0xFF & ~(1u << 4) & ~(1u << 3));  // level 4, 060
    b.run_fetches(1);
    std::uint64_t aspi = 0, iack = 0;
    for (const auto& a : b.log) {
        if (a.kind == Bench::Kind::Iack) { iack = a.tick; break; }
        if (a.kind == Bench::Kind::Aspi) aspi = a.tick;
    }
    REQUIRE(iack != 0);
    REQUIRE(aspi != 0);
    CHECK(static_cast<int>(iack - aspi) / T == 11);      // the ASPI, N N, then IACK
}

TEST_CASE("КР1807ВМ1 as the die: -PF is taken when two samples have seen it, its trap 3 NOPs in")
{
    // the pin goes low at the same moment for both, as an instruction is
    // fetched: -HLT is taken at its end, -PF, sampled once there, at the
    // end of the next INC - or at the end of a MOV #n,R0, whose fetch and
    // literal sample it twice
    const auto pushed = [](std::uint8_t ai, std::uint16_t op) {
        Bench b;
        std::vector<std::uint16_t> code;            // 30 INC R0s, or 15 MOV #0,R0s
        for (int i = 0; i < 15; ++i)
            code.insert(code.end(), {op, op == 012700 ? std::uint16_t{0} : op});
        die_case(b, code);
        b.run_fetches(6);
        b.ai = ai;
        b.run_fetches(3);
        const auto f = b.fetches();
        std::uint64_t last = 0;
        const auto w = writes_after(b, f[5].tick);
        for (const auto& a : f)
            if (a.tick < w.at(0).tick) last = a.tick;
        return std::pair<std::uint16_t, int>{w.at(1).data, static_cast<int>(w.at(0).tick - last) / T};
    };
    const auto halt = pushed(0x7F, 005200);         // -HLT
    const auto pf = pushed(0xBF, 005200);           // -PF
    CHECK(pf.first == halt.first + 2);              // one INC more
    CHECK(halt.second == 12 + 6);                   // INC, then N N W
    CHECK(pf.second == 12 + 9);                     // INC, then N N N W
    const auto halt_mov = pushed(0x7F, 012700);
    const auto pf_mov = pushed(0xBF, 012700);
    CHECK(pf_mov.first == halt_mov.first);          // the same MOV
    CHECK(pf_mov.second == 18 + 9);                 // MOV #n,R0, then N N N W
}

TEST_CASE("КР1807ВМ1 as the die: an odd word address goes out as it is, but a read-modify-write's write")
{
    Bench b;
    b.load(0172000, {012706, 001001,                // MOV #1001, SP
                     012746, 000005,                // MOV #5, -(SP): read 777, write 776
                     004737, 002200});              // JSR PC, @#2200: push at 775
    b.load(002200, {005737, 002003,                 // TST @#2003: read 2003
                    000137, 002301});               // JMP @#2301: fetch at 2301
    b.word(002300) = 000777;
    b.power_up();
    b.run_fetches(7);
    std::vector<std::uint16_t> data;                // the data transactions' addresses
    for (const auto& a : b.log)
        if (a.kind == Bench::Kind::Read || a.kind == Bench::Kind::Write) data.push_back(a.address);
    const std::vector<std::uint16_t> want = {0172002, 0172006, 000777, 000776, 0172012, 000775,
                                             002202, 002003, 002206};
    REQUIRE(data.size() >= want.size());
    for (std::size_t i = 0; i < want.size(); ++i) {
        CAPTURE(i);
        CHECK(data[i] == want[i]);
    }
    const auto f = b.fetches();
    REQUIRE(f.size() == 7);
    CHECK(f[5].address == 002301);
}

TEST_CASE("КР1807ВМ1 as the die: RTI at an odd SP takes the PS from the byte A0 picks")
{
    // SP 775: PC from the word at 774, the PS the high byte of 776's - T
    Bench b;
    die_case(b, {012706, 000775, 000002});
    b.word(000774) = kHandler;
    b.word(000776) = 010000;
    b.run_fetches(4);
    const auto f = b.fetches();
    REQUIRE(f.size() == 4);
    CHECK(f[3].address == kTraced);                 // RTI to a PS with T traps at once
}

TEST_CASE("КР1807ВМ1 as the die: SOB PC branches from the PC it decremented")
{
    Bench b;
    die_case(b, {077701});                          // SOB PC, .-2 at 172004
    b.run_fetches(3);
    const auto f = b.fetches();
    REQUIRE(f.size() == 3);
    CHECK(f[2].address == 0172003);                 // 172006 - 1 - 2
}

TEST_CASE("КР1807ВМ1 as the die: an external vector's IACK has no NOP of its own")
{
    Bench b;
    die_case(b, {0106427, 000000, 000240, 000240, 000240});
    b.ai = static_cast<std::uint8_t>(0xFF & ~(1u << 5) & ~(1u << 4) & ~(1u << 3));  // -VEC, level 4
    b.run_fetches(5);
    std::uint64_t iack = 0, push = 0;
    for (const auto& a : b.log) {
        if (a.kind == Bench::Kind::Iack && iack == 0) iack = a.tick;
        if (a.kind == Bench::Kind::Write && iack != 0) { push = a.tick; break; }
    }
    REQUIRE(push != 0);
    CHECK(static_cast<int>(push - iack) / T == 4 + 3 + 3);   // I N N W, as a coded vector's
    bool handled = false;                           // through 374, the bus's pull-ups
    for (const auto& a : b.fetches())
        handled = handled || a.address == kHandler;
    CHECK(handled);
}
