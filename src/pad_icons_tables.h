// SvR 2009's textures with Xbox buttons, and where the buttons are on them: read by pad_icons.cpp
// (inside its namespace, after the types). Hashes: the FNV-1a 64 of the base level as stored on
// the disc and with its 16-bit words swapped. The game runs in HD here; the SD copies (fontSD.pac,
// LoadSD.pac, game2dSD.pac) are listed where they differ, should it ever load them.

// The fonts' icon page: 256 x 512 (fontHD.pac and fontSD.pac; game2dHD.pac, _EvtGdHD.pac and
// _EvtFont.pac carry copies), and the loading screens' font's (LoadHD.pac, LoadSD.pac: the same
// places, its buttons drawn a little smaller).
constexpr uint64_t kPageHashes[] = {
    0x8FF1C07D837540DBull, 0xB2D7C535EA212CFFull,  // fontHD
    0xC98352CE72084071ull, 0xFBCC19F87A3DE999ull,  // fontSD
    0xF7AB056DA945382Aull, 0x5B8A87B7981829F4ull,  // LoadHD
    0x5ADA67086E4FE3F1ull, 0x5F2886A9AFAECE6Dull,  // LoadSD
};

// The places of the Xbox buttons on the page (x, y, width, height), from the fonts' icon glyphs;
// tools/pad_icons/make_playstation_icons.ps1 draws the PlayStation ones in the same places
// (playstation.png).
constexpr Cell kCells[] = {
    {0, 0, 64, 52},    {64, 0, 64, 52},    {128, 0, 64, 52},   {192, 0, 64, 52},   // X Y B A
    {0, 56, 64, 52},   {64, 56, 64, 52},   {128, 56, 64, 52},  {66, 336, 64, 52},  // sticks
    {0, 224, 76, 52},  {76, 224, 76, 52},  {152, 224, 96, 52},                      // LB RB Back
    {0, 280, 76, 52},  {76, 280, 76, 52},  {152, 280, 96, 52},                      // LT RT Start
};

// The main menus' font's own page, 512 x 512 (fontHD.pac FNTM, and fontSD.pac's): its left half is
// the page above again; on the right are the sticks with arrows (three columns 84 apart, six rows
// 76 apart: LS, then RS). Their "LS" / "RS" get a stick top with PlayStation's L / R laid over
// them; the arrows stay.
constexpr uint64_t kBigPageHashes[] = {0x9307FE43B2AF86DDull, 0x5D9113865C612F71ull,
                                       0x5360B2E1981A98F2ull, 0xD7746C5EC5501FE0ull};
constexpr Cell kStickLabels[] = {
    {287, 19, 36, 35},  {371, 19, 36, 35},  {455, 19, 36, 35},   // LS
    {287, 95, 36, 35},  {371, 95, 36, 35},  {455, 95, 36, 35},
    {287, 171, 36, 35}, {371, 171, 36, 35}, {455, 171, 36, 35},
    {287, 247, 36, 35}, {371, 247, 36, 35}, {455, 247, 36, 35},  // RS
    {287, 323, 36, 35}, {371, 323, 36, 35}, {455, 323, 36, 35},
    {287, 399, 36, 35}, {371, 399, 36, 35}, {455, 399, 36, 35},
};

// The button of each place, for the keyboard's keys (key_glyphs.h).
constexpr Btn kCellKeys[] = {
    Square, Triangle, Circle, Cross, LStick, RStick, R3, L3, L1, R1, Select, L2, R2, Start,
};
constexpr Btn kStickLabelKeys[] = {
    LStick, LStick, LStick, LStick, LStick, LStick, LStick, LStick, LStick,
    RStick, RStick, RStick, RStick, RStick, RStick, RStick, RStick, RStick,
};

constexpr Page kPages[] = {
    {256, 512, kPageHashes, "playstation", kCells, {}, kCellKeys},
    {512, 512, kBigPageHashes, "playstation_512", kCells, kStickLabels, kCellKeys,
     kStickLabelKeys},
};

// Pictures of their own, replaced whole by the drawing of the same size: Create-a-Superstar's RB
// and X buttons (menuHD.pac CAS_button01/02) and the controller picture and its silhouette
// (ScrLayHD.pac contro_01/02).
constexpr Whole kWhole[] = {
    {64, 64, {0x13A380FF106D297Eull, 0xB2947530CA7DECF8ull}, "cas_r1", R1},
    {64, 64, {0x5671CA293600785Full, 0x4EAACC4B7A93E49Bull}, "cas_square", Square},
    {128, 128, {0xB0D8BCB7D1084377ull, 0x341F667D41E6D96Bull}, "controller"},
    {128, 128, {0x0BEBB17435AF9450ull, 0xD2F34FD4442089BAull}, "controller_shadow"},
};

// The match's own button pictures (game2dHD.pac; game2dSD.pac has the same ones): one per language
// where the text differs (GA2D English, GF2D French, GG2D German, GI2D Italian, GS2D Spanish, GJ2D
// Japanese). Round buttons fill their place: the game stores some squeezed or stretched, to be
// drawn the other way.
constexpr Prompt kPrompts[] = {
    // BASE/0/7/1, the finisher prompt's Y (beside 0/7/0 "Steal / Finisher / Signature Move"): every
    // language.
    {32, 32, {0xFEF0D82AC2A2DAA3ull, 0xBDAC84B77F51F507ull}, "finisher prompt",
     {{0, 0, 32, 32, Triangle, true}}},
    // BASE/0/6/0, "[LB] + [LT] Store Signature Move": English, French, German, Italian, Spanish,
    // Japanese.
    {256, 64, {0x61FFB9C906CD70A3ull, 0xD105BC7A2410F387ull}, "store signature prompt",
     {{85, 8, 38, 25, L1}, {143, 0, 27, 39, L2}}},
    {256, 64, {0xB5FCB1F424DFFD85ull, 0xC6126B783A3B4631ull}, "store signature prompt",
     {{86, 7, 37, 26, L1}, {143, 0, 27, 37, L2}}},
    {256, 64, {0x19D5DFD0D7C0977Aull, 0x2557D667575B95B0ull}, "store signature prompt",
     {{86, 7, 37, 26, L1}, {144, 0, 26, 39, L2}}},
    {256, 64, {0x43DF97AB4D34F0C0ull, 0x82F2BFDC8F1BFF3Eull}, "store signature prompt",
     {{86, 7, 37, 26, L1}, {144, 0, 26, 39, L2}}},
    {256, 64, {0x3F8AE45C180CA0B5ull, 0x3CEB302D30A56999ull}, "store signature prompt",
     {{86, 7, 37, 26, L1}, {144, 0, 26, 39, L2}}},
    {256, 64, {0x9EAAFDDF6B80EF1Aull, 0xD9D183754251BCE0ull}, "store signature prompt",
     {{86, 7, 37, 26, L1}, {144, 0, 26, 39, L2}}},
    // BASE/0/11/0, "REVERSAL [LT] or [RT]": English/Japanese, French, German, Italian, Spanish.
    {128, 64, {0x9E377C1AA59A33DEull, 0xFC2748A93E2657A4ull}, "reversal prompt",
     {{16, 31, 37, 33, L2}, {77, 31, 40, 33, R2}}},
    {128, 64, {0x11D9352870760B4Eull, 0x2A52F79EFDC6EAD8ull}, "reversal prompt",
     {{16, 31, 37, 33, L2}, {77, 31, 40, 33, R2}}},
    {128, 64, {0x820D2668A7DB298Bull, 0x5F8961ECCB27D703ull}, "reversal prompt",
     {{16, 31, 37, 33, L2}, {77, 31, 40, 33, R2}}},
    {128, 64, {0x46A19ED3FA0A0CD3ull, 0x209FF278DD6333E7ull}, "reversal prompt",
     {{16, 31, 37, 33, L2}, {77, 31, 40, 33, R2}}},
    {128, 64, {0xA69E5F272908D38Cull, 0x6C7F8D02D91F548Aull}, "reversal prompt",
     {{16, 31, 37, 33, L2}, {77, 31, 40, 33, R2}}},
    // BASE/0/26/1, the A of "Tap repeatedly" (0/26/0): every language.
    {32, 32, {0xE94CD8A665201B76ull, 0x915F44C9EECE3708ull}, "button mash prompt",
     {{0, 0, 32, 32, Cross, true}}},
    // BASE/8/1/0, the big X of button prompts (also 13/1/0, 13/5/0): every language.
    {128, 128, {0xD7DFD99A0FAD5DACull, 0x4DAECB7421D476DAull}, "big X",
     {{0, 0, 128, 128, Square, true}}},
    // BASE/8/2/0, the big A (also 13/2/0, 13/6/0): every language.
    {128, 128, {0x8F7DB18ADF65DE6Cull, 0xA811358514B6772Aull}, "big A",
     {{0, 0, 128, 128, Cross, true}}},
    // BASE/8/3/0, the big B (also 13/3/0, 13/7/0): every language.
    {128, 128, {0x9A52EB4FCE062C1Eull, 0x932FD1CE683D3E24ull}, "big B",
     {{0, 0, 128, 128, Circle, true}}},
    // BASE/8/4/0, the big Y (also 13/4/0, 13/8/0): every language.
    {128, 128, {0x91A4806628F5A968ull, 0x6A823A047B3B04B6ull}, "big Y",
     {{0, 0, 128, 128, Triangle, true}}},
    // BASE/0/2/0, "Move [RS] to Wrench": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0x4DE27540C51F8A2Aull, 0x73B29332A1EFF0D4ull}, "wrench prompt",
     {{80, 0, 39, 32, RStick, true}}},
    {256, 32, {0x54A235D0692AB493ull, 0xA558BDBB93A84B17ull}, "wrench prompt",
     {{84, 0, 39, 32, RStick, true}}},
    {256, 32, {0x2D2A67A2D6653B18ull, 0x613F2B0F325873BAull}, "wrench prompt",
     {{72, 0, 39, 32, RStick, true}}},
    {256, 32, {0xEB472ACF169F5F5Eull, 0xF060D0D5EDFE2258ull}, "wrench prompt",
     {{72, 0, 39, 32, RStick, true}}},
    {256, 32, {0x534A97B418557463ull, 0xC0D929ACBDC8612Bull}, "wrench prompt",
     {{66, 0, 39, 32, RStick, true}}},
    {256, 32, {0x36ADA5BBFC384550ull, 0x567177EDD90AD962ull}, "wrench prompt",
     {{42, 0, 38, 32, RStick, true}}},
    // BASE/0/3/0, "Move [RS] to Escape": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0x76E219A3C15546FEull, 0x6F39BFE828979FC0ull}, "escape prompt",
     {{81, 0, 40, 32, RStick, true}}},
    {256, 32, {0x17ED573F535D3B78ull, 0x9371C48AD6916FCAull}, "escape prompt",
     {{75, 0, 39, 32, RStick, true}}},
    {256, 32, {0x174E546F34340217ull, 0xA89DA590CB756A0Full}, "escape prompt",
     {{73, 0, 39, 32, RStick, true}}},
    {256, 32, {0xEB091019301D3F2Aull, 0xECEA25641C63FFF0ull}, "escape prompt",
     {{68, 0, 39, 32, RStick, true}}},
    {256, 32, {0xD4FE0292D89459B5ull, 0x02478F4D3E7B9F71ull}, "escape prompt",
     {{70, 0, 39, 32, RStick, true}}},
    {256, 32, {0x4BF8DBF1A6FD2310ull, 0x5BF952073CC8D21Eull}, "escape prompt",
     {{60, 0, 39, 32, RStick, true}}},
    // BASE/0/8/0, "Wiggle [RS]": every language.
    {128, 64, {0x919F99FC0BB3E86Bull, 0x5604830FC7E48F5Bull}, "wiggle prompt",
     {{83, 5, 45, 54, RStick, true}}},
    // BASE/0/10/0, "[RS] [RS] HOLD, RELEASE": English/Japanese, French, German, Italian, Spanish.
    {128, 128, {0x43FEF6B1BE1285FFull, 0x1B54976D8A305257ull}, "hold and release prompt",
     {{1, 1, 50, 50, RStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0x8DF1E9A948331390ull, 0x6D485872FB8D488Aull}, "hold and release prompt",
     {{1, 1, 50, 50, RStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0x8082C2D417187CF6ull, 0xED60AD131C79A28Cull}, "hold and release prompt",
     {{1, 1, 50, 50, RStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0x4CB4844708DC1DD7ull, 0xE5D92AB78DDC8117ull}, "hold and release prompt",
     {{1, 1, 50, 50, RStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0x91AF6723F6EF5117ull, 0x4D4F5328F6EEF6E7ull}, "hold and release prompt",
     {{1, 1, 50, 50, RStick, true}, {53, 1, 50, 50, RStick, true}}},
    // BASE/7/0/0, "[LS] [RS] Reach or (up)": English, French, German, Italian, Spanish, Japanese.
    {128, 128, {0x07E6833AEE70CED4ull, 0x124C30CCA56E58FEull}, "reach prompt",
     {{1, 1, 50, 50, LStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0xFBA1B4D27A1B8984ull, 0x429EAB738C87CE7Aull}, "reach prompt",
     {{1, 1, 50, 50, LStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0x24ADE341D0CDD6E3ull, 0xFB2F2E2B5B891853ull}, "reach prompt",
     {{1, 1, 50, 50, LStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0x22BC20B6A76442B3ull, 0x90FFEED7D146DA0Full}, "reach prompt",
     {{1, 1, 50, 50, LStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0x6BDF2DB72E6A7A36ull, 0x90ECBE5A3EEE6228ull}, "reach prompt",
     {{1, 1, 50, 50, LStick, true}, {53, 1, 50, 50, RStick, true}}},
    {128, 128, {0xBE8B8A52764840D2ull, 0x2D8CF1FFCB2652D4ull}, "reach prompt",
     {{1, 1, 50, 50, LStick, true}, {53, 1, 50, 50, RStick, true}}},
    // BASE/7/1/0, "Hold the [LS] [RS] in Position": English, French, German, Italian, Spanish,
    // Japanese.
    {128, 64, {0x80F740E875726709ull, 0xEF019893A14F6635ull}, "position prompt",
     {{0, 0, 49, 35, LStick, true}, {49, 0, 50, 35, RStick, true}}},
    {128, 64, {0x928F13EADAB60CACull, 0xB57B4572ACEC1CFAull}, "position prompt",
     {{0, 0, 49, 35, LStick, true}, {49, 0, 50, 35, RStick, true}}},
    {128, 64, {0xEE84EB6108F591C3ull, 0xA3AEC29370B64E1Full}, "position prompt",
     {{0, 0, 49, 35, LStick, true}, {49, 0, 50, 35, RStick, true}}},
    {128, 64, {0xF30A06208D90CBABull, 0xA1762F1EEC16E32Full}, "position prompt",
     {{0, 0, 49, 35, LStick, true}, {49, 0, 50, 35, RStick, true}}},
    {128, 64, {0x6495B8AF338965F9ull, 0xB2E409EFCDB2DCEDull}, "position prompt",
     {{0, 0, 49, 35, LStick, true}, {49, 0, 50, 35, RStick, true}}},
    {128, 64, {0x4D332E728EDD6CB0ull, 0xF224A57CB9976A42ull}, "position prompt",
     {{0, 0, 49, 35, LStick, true}, {49, 0, 50, 35, RStick, true}}},
    // BASE/13/11/0, "Move [LS] to Drag": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0x0B5691822218E694ull, 0x413D2520BC39FACAull}, "drag prompt",
     {{98, 0, 36, 32, LStick, true}}},
    {256, 32, {0x7F8446DC8BE0CD82ull, 0x4A9F37BB4A2ACEDCull}, "drag prompt",
     {{88, 0, 36, 32, LStick, true}}},
    {256, 32, {0x1378149008CEAA0Bull, 0xF345411797BB988Bull}, "drag prompt",
     {{75, 0, 36, 32, LStick, true}}},
    {256, 32, {0x6FF8E997286613F5ull, 0x580215402E9D4AD1ull}, "drag prompt",
     {{71, 0, 36, 32, LStick, true}}},
    {256, 32, {0xB9B7A2479DC05255ull, 0x6D2CA5BE470BAC99ull}, "drag prompt",
     {{74, 0, 36, 32, LStick, true}}},
    {256, 32, {0x0C7E596C649F1C9Eull, 0xF93F2B8968F81FB0ull}, "drag prompt",
     {{58, 0, 36, 32, LStick, true}}},
    // BASE/12/90/13, the left stick: every language.
    {64, 64, {0x9C2460B6A64ED794ull, 0xA93355A23344C5D6ull}, "left stick",
     {{5, 5, 54, 54, LStick, true}}},
    // BASE/0/25/0, "Hold [LT] + [RT] Guard": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0xBB7D2DDD08E6A473ull, 0xA6FE4D1AA28DB9A3ull}, "guard prompt",
     {{87, 0, 24, 32, L2}, {131, 0, 25, 32, R2}}},
    {256, 32, {0xBF8726CE467CE37Eull, 0x1D8A2A8E0885C5ACull}, "guard prompt",
     {{184, 0, 23, 32, L2}, {228, 0, 25, 32, R2}}},
    {256, 32, {0x932B73034EA760F8ull, 0xFB415E3DE6230046ull}, "guard prompt",
     {{83, 0, 24, 32, L2}, {127, 0, 25, 32, R2}}},
    {256, 32, {0xE3E02B469FB6A2ABull, 0xDB3CC784787A589Bull}, "guard prompt",
     {{119, 0, 24, 32, L2}, {163, 0, 25, 32, R2}}},
    {256, 32, {0x52C836D0B585F9E5ull, 0x71AE256CF8C2FF15ull}, "guard prompt",
     {{92, 0, 23, 32, L2}, {136, 0, 25, 32, R2}}},
    {256, 32, {0x212C49BC44B9CF84ull, 0xF78040BE3481818Aull}, "guard prompt",
     {{88, 0, 23, 32, L2}, {132, 0, 25, 32, R2}}},
    // BASE/8/0/0, "[RB] + [Y] Hot Tag": English/Italian/German/Spanish/French, Japanese.
    {256, 32, {0x71005D248DDCD612ull, 0x484BAA784FCC9AF8ull}, "hot tag prompt",
     {{34, 3, 44, 24, R1}, {96, 0, 42, 32, Triangle, true}}},
    {256, 32, {0x8274F132926FA531ull, 0x9F499EC3792CD5A9ull}, "hot tag prompt",
     {{7, 3, 45, 25, R1}, {70, 0, 41, 32, Triangle, true}}},
    // BASE/8/6/0, "Tag! + [LS] [A]" (also 13/9/0): English/Italian/German/French/Japanese, Spanish.
    {128, 128, {0x4D374527913484E1ull, 0x56C0DA08A77CF0DDull}, "tag prompt",
     {{5, 69, 54, 54, LStick, true}, {72, 72, 48, 48, Cross, true}}},
    {128, 128, {0xEC5B6EC291E96BF0ull, 0xD2EA1234862048AEull}, "tag prompt",
     {{5, 69, 54, 54, LStick, true}, {72, 72, 48, 48, Cross, true}}},
    // BASE/0/4/0, "[Y] HEAL": English, French, German, Italian, Spanish, Japanese.
    {128, 32, {0x1D1E6C82B72AC14Aull, 0xDCC7905279F357D4ull}, "heal prompt",
     {{19, 0, 37, 32, Triangle, true}}},
    {128, 32, {0x3745659141A4C360ull, 0xABA5205985A3BF0Aull}, "heal prompt",
     {{19, 0, 37, 32, Triangle, true}}},
    {128, 32, {0xAF9C95455D94FBE0ull, 0x9EBB5FDF50A1402Eull}, "heal prompt",
     {{8, 0, 37, 32, Triangle, true}}},
    {128, 32, {0x7B8A8BC75B50EA1Cull, 0xE1D553547917A90Eull}, "heal prompt",
     {{0, 0, 35, 32, Triangle, true}}},
    {128, 32, {0xA4D4001908F08888ull, 0x5D3D9AD3F73E8B7Aull}, "heal prompt",
     {{16, 0, 37, 32, Triangle, true}}},
    {128, 32, {0xF7B54A38C0F2C8D3ull, 0x837F06B5C0978FE3ull}, "heal prompt",
     {{0, 0, 37, 32, Triangle, true}}},
    // BASE/0/9/0, "[Y] Argue": English/Japanese, French, German, Italian, Spanish.
    {128, 32, {0x111B226953E06B7Eull, 0x9D6C0B5A9FC9B4F8ull}, "argue prompt",
     {{20, 0, 33, 32, Triangle, true}}},
    {128, 32, {0x2080EDDB60AEA2B5ull, 0xF9A01F483CE6D6F5ull}, "argue prompt",
     {{0, 0, 31, 32, Triangle, true}}},
    {128, 32, {0x6AF39B9049820C26ull, 0x33DC8EF10B17F3FCull}, "argue prompt",
     {{2, 0, 33, 32, Triangle, true}}},
    {128, 32, {0x02EA701EC0929EF0ull, 0x909C93D0C20C99F2ull}, "argue prompt",
     {{1, 0, 33, 32, Triangle, true}}},
    {128, 32, {0x4BBE160B1865507Eull, 0xC8D1AB3B9630EF60ull}, "argue prompt",
     {{2, 0, 33, 32, Triangle, true}}},
    // BASE/0/20/0, "[Y] KIP-UP!": English, French, German, Italian, Spanish, Japanese.
    {128, 32, {0x88B4372E9EF2AD53ull, 0xB0F05EE206D19137ull}, "kip-up prompt",
     {{7, 0, 36, 32, Triangle, true}}},
    {128, 32, {0xF2F88991CD1466B0ull, 0x1145BBC1D3C997AAull}, "kip-up prompt",
     {{0, 0, 35, 32, Triangle, true}}},
    {128, 32, {0x1BA131A74AB40302ull, 0xDD6BDAFAB99EC974ull}, "kip-up prompt",
     {{0, 0, 35, 32, Triangle, true}}},
    {256, 32, {0x208DA3465E0EF4C1ull, 0x8EFCDD019CC547F1ull}, "kip-up prompt",
     {{0, 0, 57, 32, Triangle, true}}},
    {128, 32, {0x73C45602228E999Bull, 0xEFF9F795B43DF823ull}, "kip-up prompt",
     {{0, 0, 36, 32, Triangle, true}}},
    {128, 32, {0x1B2CA69A4B70DEF7ull, 0x3F9626A2171214AFull}, "kip-up prompt",
     {{0, 0, 35, 32, Triangle, true}}},
    // BASE/0/21/0, "[Y] Lock Pick": English/German, French, Italian, Spanish, Japanese.
    {128, 32, {0x33AF358D6AFC3FC5ull, 0xF1C3F3A31993CAD5ull}, "lock pick prompt",
     {{6, 0, 30, 32, Triangle, true}}},
    {128, 32, {0xB04467629C9AF410ull, 0xD26100D20E76DCAAull}, "lock pick prompt",
     {{1, 0, 30, 32, Triangle, true}}},
    {128, 32, {0x2592F2DE9400B6C9ull, 0xF342F3B02A869FB1ull}, "lock pick prompt",
     {{0, 0, 28, 32, Triangle, true}}},
    {128, 32, {0xC6A568EDCE306060ull, 0x910E357F32F5DFCEull}, "lock pick prompt",
     {{21, 0, 29, 32, Triangle, true}}},
    {128, 32, {0xBB0DB19D5C5FFDF2ull, 0xF2AE4BA5A9C81240ull}, "lock pick prompt",
     {{0, 0, 29, 32, Triangle, true}}},
    // BASE/0/23/0, "[Y] Hardcore Resurrection": English, French, German, Italian, Spanish,
    // Japanese.
    {256, 64, {0xE04D2156E2BA39CDull, 0x74884258432512D1ull}, "hardcore resurrection prompt",
     {{20, 7, 44, 50, Triangle, true}}},
    {256, 64, {0xF5BA35FEFDC0CE9Bull, 0x2FF72BB7E00C85E7ull}, "hardcore resurrection prompt",
     {{21, 7, 44, 50, Triangle, true}}},
    {256, 64, {0xCC0B33E74141048Full, 0x105C67240B9B1E5Full}, "hardcore resurrection prompt",
     {{2, 7, 43, 50, Triangle, true}}},
    {256, 64, {0x184504BA2263180Bull, 0xA4B4CF1EB2758727ull}, "hardcore resurrection prompt",
     {{21, 7, 43, 50, Triangle, true}}},
    {256, 64, {0xAF3E3174359728A6ull, 0xD1654ED1C72B2810ull}, "hardcore resurrection prompt",
     {{20, 7, 44, 50, Triangle, true}}},
    {256, 64, {0x79619C7414D24553ull, 0xD12694642B67898Bull}, "hardcore resurrection prompt",
     {{14, 7, 44, 50, Triangle, true}}},
    // BASE/12/0/0, "[Y] Ignite": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0x2941DAC18ED05483ull, 0x3CD7709B57B6564Full}, "ignite prompt",
     {{55, 0, 50, 32, Triangle, true}}},
    {256, 32, {0x68A489B17FB7BEE0ull, 0x276A377D9B30A562ull}, "ignite prompt",
     {{28, 0, 50, 32, Triangle, true}}},
    {256, 32, {0x3F4F615BDEA484D0ull, 0x85296E2645A6EAA6ull}, "ignite prompt",
     {{22, 0, 50, 32, Triangle, true}}},
    {256, 32, {0xE512A66B39C62997ull, 0xDF6D6CD2E7D16B1Bull}, "ignite prompt",
     {{34, 0, 50, 32, Triangle, true}}},
    {256, 32, {0x0C95794CD9EDFB51ull, 0x8E74AE5835AB9D05ull}, "ignite prompt",
     {{33, 0, 50, 32, Triangle, true}}},
    {256, 32, {0x75B4AFBDA79DB300ull, 0x73EF1CD4C0A10622ull}, "ignite prompt",
     {{38, 0, 50, 32, Triangle, true}}},
    // BASE/15/1/0, "[Y] Do Magic": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0x6E3765772C86B103ull, 0xC2A0662AE6508313ull}, "magic prompt",
     {{36, 0, 50, 32, Triangle, true}}},
    {256, 32, {0x5C9F9A3005DDE5F7ull, 0x30678D7D81ACE0AFull}, "magic prompt",
     {{61, 0, 50, 32, Triangle, true}}},
    {256, 32, {0x7F3128BB7E782C5Bull, 0x36A897255919CE37ull}, "magic prompt",
     {{50, 0, 50, 32, Triangle, true}}},
    {256, 32, {0x5980AD740791F1F0ull, 0x3AAC4DCCF6640662ull}, "magic prompt",
     {{37, 0, 50, 32, Triangle, true}}},
    {256, 32, {0x8EEC8B87555E12FFull, 0x48DD15E03E2A4D77ull}, "magic prompt",
     {{24, 0, 50, 32, Triangle, true}}},
    {256, 32, {0xDAFFEA0B462A1D1Cull, 0x60BC9A68C0618EFAull}, "magic prompt",
     {{0, 0, 49, 32, Triangle, true}}},
    // BASE/15/2/0, "[X] Do Magic": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0x90AEC0714FAC7418ull, 0xAD1CC46263FF9D46ull}, "magic prompt",
     {{36, 0, 50, 32, Square, true}}},
    {256, 32, {0x95E58ECE17A9E488ull, 0x3C3917F67FE28972ull}, "magic prompt",
     {{61, 0, 50, 32, Square, true}}},
    {256, 32, {0x95D69510BDA06B60ull, 0xA8353D20EFE6AA8Aull}, "magic prompt",
     {{50, 0, 50, 32, Square, true}}},
    {256, 32, {0x447D34924947C61Bull, 0x7653691D522144FBull}, "magic prompt",
     {{37, 0, 50, 32, Square, true}}},
    {256, 32, {0xF54A51568EC2B1CDull, 0x79ED0C25DAD91BE1ull}, "magic prompt",
     {{24, 0, 50, 32, Square, true}}},
    {256, 32, {0x7774DD522B3121C2ull, 0x0490B1EAA970C1B4ull}, "magic prompt",
     {{0, 0, 49, 32, Square, true}}},
    // BASE/0/28/0, "[A] Wedge": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0xB5D2CAF8F2D38BF8ull, 0xDB3452E6870893BEull}, "wedge prompt",
     {{50, 0, 50, 32, Cross, true}}},
    {256, 32, {0xCEEDFFA4A2397B55ull, 0x919BC00FA667F6F9ull}, "wedge prompt",
     {{47, 0, 50, 32, Cross, true}}},
    {256, 32, {0x36132F1E7027BE2Bull, 0xECDFE49294B7D7EFull}, "wedge prompt",
     {{40, 0, 50, 32, Cross, true}}},
    {256, 32, {0x8D79BE42067ED0D3ull, 0x556F31FA93D4469Bull}, "wedge prompt",
     {{34, 0, 50, 32, Cross, true}}},
    {256, 32, {0x85CFF7C13AE82658ull, 0x660C47C66ADB8546ull}, "wedge prompt",
     {{42, 0, 50, 32, Cross, true}}},
    {256, 32, {0x625C06B7558DE137ull, 0x3FB61D51C116824Bull}, "wedge prompt",
     {{39, 0, 50, 32, Cross, true}}},
    // BASE/0/29/0, "[A] Stack": English, French, German, Italian, Spanish, Japanese.
    {128, 32, {0x0259BBC3DE739BD1ull, 0x9FAE91A207491C51ull}, "stack prompt",
     {{13, 0, 35, 32, Cross, true}}},
    {128, 32, {0x814F96AC6429F889ull, 0xC8DFCF7453E39629ull}, "stack prompt",
     {{7, 0, 35, 32, Cross, true}}},
    {128, 32, {0xCF44E278C3869C8Aull, 0x2296A9356E3C2E7Cull}, "stack prompt",
     {{5, 0, 35, 32, Cross, true}}},
    {128, 32, {0x9E7E86EEB4B4E6C7ull, 0x473A4F67326186F7ull}, "stack prompt",
     {{15, 0, 35, 32, Cross, true}}},
    {128, 32, {0x9FB4045FC24E6072ull, 0xBB4583ABA45C8B78ull}, "stack prompt",
     {{13, 0, 35, 32, Cross, true}}},
    {128, 32, {0x4A7E3F110621D791ull, 0x8DC4F722DD88F799ull}, "stack prompt",
     {{0, 0, 34, 32, Cross, true}}},
    // BASE/0/30/0, "[A] ACTION": English/German/French/Japanese, Italian, Spanish.
    {256, 32, {0x12BC5AF82707FE6Dull, 0x3E94BB707C8C75F1ull}, "action prompt",
     {{54, 0, 50, 32, Cross, true}}},
    {256, 32, {0x388B33FB13EC2C98ull, 0x62451A06C874E6C6ull}, "action prompt",
     {{51, 0, 50, 32, Cross, true}}},
    {256, 32, {0x3209707B82919623ull, 0xBA380ACF1D653337ull}, "action prompt",
     {{51, 0, 50, 32, Cross, true}}},
    // BASE/0/31/0, "[A] Lean": English, French, German, Italian, Spanish, Japanese.
    {128, 32, {0xB45E9B87747D388Aull, 0xBAA611CD3D1FDA7Cull}, "lean prompt",
     {{19, 0, 34, 32, Cross, true}}},
    {128, 32, {0x48B103E0FAE1EAC2ull, 0x3C6249969E8A834Cull}, "lean prompt",
     {{10, 0, 35, 32, Cross, true}}},
    {128, 32, {0x2337BBA9D0C66959ull, 0xDB2736AEAEF16289ull}, "lean prompt",
     {{0, 0, 33, 32, Cross, true}}},
    {128, 32, {0x7FEEFBB14B27C64Cull, 0xC8BFB5A7FB332366ull}, "lean prompt",
     {{0, 0, 33, 32, Cross, true}}},
    {128, 32, {0x7BDC3B19A9666382ull, 0x0B45F72FCA20FDB0ull}, "lean prompt",
     {{4, 0, 35, 32, Cross, true}}},
    {128, 32, {0xDB1851F358687EC3ull, 0xB26A0B3DB83CB39Full}, "lean prompt",
     {{0, 0, 33, 32, Cross, true}}},
    // BASE/15/0/0, "[A] Come to the ring": English, French, German, Italian, Spanish, Japanese.
    {256, 32, {0x29457AC04E29009Cull, 0x15EE5000417DA0C6ull}, "come to the ring prompt",
     {{34, 0, 33, 32, Cross, true}}},
    {256, 32, {0x688CD4DB38BB9F47ull, 0xF5455D1991A4C63Bull}, "come to the ring prompt",
     {{12, 0, 33, 32, Cross, true}}},
    {256, 32, {0xA95FF101D0EC72BFull, 0xDFA88318D7BC2A8Bull}, "come to the ring prompt",
     {{6, 0, 34, 32, Cross, true}}},
    {256, 32, {0x1508B1FA3A96F0F9ull, 0xAB00F867B9B4D5F5ull}, "come to the ring prompt",
     {{29, 0, 33, 32, Cross, true}}},
    {256, 32, {0xD395D79007F38905ull, 0x172140FE51983715ull}, "come to the ring prompt",
     {{55, 0, 33, 32, Cross, true}}},
    {256, 32, {0xBA6B54F0DDA2FAD2ull, 0xF51D97F02C6895DCull}, "come to the ring prompt",
     {{46, 0, 33, 32, Cross, true}}},
};
