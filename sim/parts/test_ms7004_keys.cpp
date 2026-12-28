// ms7004_keys: a PC keyboard on the МС 7004's matrix (rtl/parts/
// ms7004_keys.sv; its tables from netlist/ms7004/pc_keys.csv).  A step
// here is 8 ticks (the core's is 20 ms).  The places: (ГР - 1) * 16 + (ВР - 1)
// of matrix.csv - Й/J SA12 49, Ю/@ SA58 103, Э/\ SA66 104, СУ SA6 80, ВР SA8
// 112, РУС/ЛАТ SA15 97.
#include <doctest/doctest.h>

#include "Vms7004_keys.h"

#include <memory>
#include <vector>

namespace {

constexpr int kSay = 49, kAt = 103, kBackslash = 104, kCtrl = 80, kShift = 112, kRusLat = 97;

class Keys {
public:
    explicit Keys(int mode, int rus)
    {
        m_->mode = static_cast<CData>(mode);
        m_->rus = static_cast<CData>(rus);
        m_->ps2_key = 0;
        run(4);
    }

    void key(int code, bool down)
    {
        toggle_ ^= 1;
        m_->ps2_key = static_cast<SData>(toggle_ << 10 | (down ? 1 : 0) << 9 | (code & 0x1FF));
        run(1);
    }

    void run(int ticks)
    {
        for (int i = 0; i < ticks; ++i, ++t_) {
            m_->clk = 0;
            m_->eval();
            m_->clk = 1;
            m_->eval();
            for (int p = 0; p < 128; ++p) {
                const bool now = bit(p);
                if (now != was_[p]) { changes.push_back(now ? p : -1 - p); at.push_back(t_); }
                was_[p] = now;
            }
        }
    }

    bool bit(int p) const { return (m_->pressed[p / 32] >> (p % 32)) & 1; }

    // the order the places went down (p) and up (-1 - p)
    std::vector<int> changes;
    std::vector<long> at;               // the tick of each change

private:
    std::unique_ptr<Vms7004_keys> m_ = std::make_unique<Vms7004_keys>();
    int toggle_ = 0;
    long t_ = 0;
    bool was_[128] = {};
};

}  // namespace

TEST_CASE("ms7004_keys: by position - Q is Й, down while held")
{
    Keys k(1, 0);
    k.key(0x15, true);
    k.run(4);
    CHECK(k.bit(kSay));
    k.key(0x15, false);
    k.run(4);
    CHECK(!k.bit(kSay));
}

TEST_CASE("ms7004_keys: by character in ЛАТ - Shift+2 is @, Ю/@ with ВР let go, ВР back after")
{
    Keys k(0, 0);
    k.key(0x12, true);                  // the PC's Shift
    k.run(4);
    CHECK(k.bit(kShift));
    k.changes.clear();
    k.key(0x1E, true);                  // 2
    k.run(40);
    CHECK(k.bit(kAt));
    CHECK(!k.bit(kShift));
    k.key(0x1E, false);
    k.run(40);
    CHECK(!k.bit(kAt));
    CHECK(k.bit(kShift));
    CHECK(k.changes == std::vector<int>{-1 - kShift, kAt, -1 - kAt, kShift});
}

TEST_CASE("ms7004_keys: by character in РУС - \\ turns РУС/ЛАТ over for it, and back")
{
    Keys k(0, 1);
    k.key(0x5D, true);
    k.run(60);
    CHECK(k.bit(kBackslash));
    k.key(0x5D, false);
    k.run(60);
    CHECK(k.changes == std::vector<int>{kRusLat, -1 - kRusLat, kBackslash, -1 - kBackslash, kRusLat,
                                        -1 - kRusLat});
}

TEST_CASE("ms7004_keys: the modifiers by position in either mode - Ctrl is СУ")
{
    for (int mode : {0, 1}) {
        Keys k(mode, 0);
        k.key(0x14, true);
        k.run(4);
        CHECK(k.bit(kCtrl));
        k.key(0x14, false);
        k.run(4);
        CHECK(!k.bit(kCtrl));
    }
}

TEST_CASE("ms7004_keys: by character - a key held stays down under the next, as by position")
{
    // J then K, the same ВР: both on the matrix, the firmware's to sort
    // out (it repeats the first and sees the second only when it is let go)
    Keys k(0, 0);
    k.key(0x3B, true);                  // J
    k.run(40);
    REQUIRE(k.bit(kSay));
    k.changes.clear();
    k.key(0x42, true);                  // K
    k.run(40);
    CHECK(k.bit(kSay));
    REQUIRE(k.changes.size() == 1);
    const int kay = k.changes[0];
    CHECK(kay >= 0);
    k.key(0x42, false);
    k.run(40);
    CHECK(k.bit(kSay));
    CHECK(!k.bit(kay));
    k.key(0x3B, false);
    k.run(40);
    CHECK(!k.bit(kSay));
    CHECK(k.changes == std::vector<int>{kay, -1 - kay, -1 - kSay});
}

TEST_CASE("ms7004_keys: by character - a key wanting РУС/ЛАТ turned over lets the held one go first")
{
    Keys k(0, 1);
    k.key(0x1E, true);                  // 2, in РУС as it stands
    k.run(40);
    REQUIRE(k.changes.size() == 1);
    const int two = k.changes[0];
    k.changes.clear();
    k.key(0x5D, true);                  // the backslash, not in РУС
    k.run(60);
    CHECK(k.bit(kBackslash));
    CHECK(!k.bit(two));
    REQUIRE(k.changes.size() >= 2);
    CHECK(k.changes[0] == -1 - two);
    CHECK(k.changes[1] == kRusLat);
}

TEST_CASE("ms7004_keys: by character - five keys: four held, the fifth dropped")
{
    // the firmware takes three keys; the matrix carries four, a fifth is
    // not worth a slot
    Keys k(0, 0);
    for (int code : {0x3B, 0x42, 0x4B, 0x33}) {   // J K L H
        k.key(code, true);
        k.run(20);
    }
    const auto four = k.changes;
    REQUIRE(four.size() == 4);
    for (int p : four) CHECK(p >= 0);
    k.key(0x34, true);                  // G
    k.run(40);
    CHECK(k.changes.size() == 4);
    k.key(0x4B, false);                 // L let go: L up, G stays dropped
    k.run(40);
    CHECK(k.changes.size() == 5);
    CHECK(k.changes[4] == -1 - four[2]);
}

TEST_CASE("ms7004_keys: by character - a key three steps after ВР let go, one after it pressed")
{
    // The firmware reports ВР let go (263) after a key pressed 20 ms later
    // in some phases of its loop, and the computer takes the key shifted:
    // Shift then ; came as * (on the board, typing EX0:).  40 ms was always
    // enough on the firmware; three steps are given.  A key 2-5 ms after
    // ВР pressed went before ВР's 256; one step is given.
    constexpr int kColonStar = 73;      // :/* SA72, ВР10 ГР5
    constexpr int kStep = 8;
    Keys k(0, 0);
    k.key(0x12, true);                  // the PC's Shift: ВР pressed at once
    k.run(6);
    REQUIRE(k.bit(kShift));
    k.key(0x4C, true);                  // ; with Shift: :, ВР let go
    k.run(60);
    k.key(0x4C, false);
    k.run(60);
    REQUIRE(k.changes.size() >= 3);
    CHECK(k.changes[0] == kShift);
    CHECK(k.changes[1] == -1 - kShift);
    CHECK(k.changes[2] == kColonStar);
    CHECK(k.at[2] - k.at[1] >= 3 * kStep);

    Keys j(0, 0);                       // ' is ВР with 7: ВР first, a step before
    j.key(0x52, true);
    j.run(60);
    REQUIRE(j.changes.size() >= 2);
    CHECK(j.changes[0] == kShift);
    CHECK(j.at[1] - j.at[0] >= kStep);
}
