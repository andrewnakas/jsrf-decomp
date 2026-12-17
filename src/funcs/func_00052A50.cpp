int func_00106FB0(unsigned int id);
void func_00106F40(unsigned int id, int value);
void func_00106F10(unsigned int id, int value);
void func_00060C90();

struct Game {
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// A racer's place record (0x34 bytes): its kind and the place it starts from (+0xc).
struct Place_00052A50 {
    int kind;
    char unknown_04[8];
    int place[6];
    char unknown_24[0x10];
};

// A start entry of the level (0x2c bytes): the place at +0x8.
struct Start_00052A50 {
    char unknown_00[8];
    int place[6];
    char unknown_20[0xc];
};

struct Level_00052A50 {
    char unknown_00[0x3c];
    Start_00052A50 *starts;
};

// Object 0xb: the racers' place records at +0x544.
struct Object_00052A50 {
    char unknown_000[0x544];
    Place_00052A50 places[1];
};

// What a racer's +0x8d8 names: its sound id at +0x23c.
struct Voice_00052A50 {
    char unknown_000[0x23c];
    unsigned int id;
};

// Objects 0xc to 0x2b: their place slot (+0x8a4), mode (+0x8b4), holder (+0x8d4) and voice (+0x8d8).
struct Racer_00052A50 {
    char unknown_000[0x8a4];
    int slot;
    char unknown_8a8[0xc];
    int mode;
    char unknown_8b8[0x1c];
    int holder;
    int voice;
};

// The player a racer is held by: its team at +0xca0.
struct Player_00052A50 {
    char unknown_000[0xca0];
    int team;
};

// The stage: the start entry to use (+0x14).
struct Stage_00052A50 {
    char unknown_00[0x14];
    int start;
};

struct Object_0004ABA0 {
    char unknown_000[0x5c];
    int state;
    char unknown_060[0x8d8];
    Place_00052A50 places[1];
    char unknown_96c[0x64c];
    Stage_00052A50 *stage;
    char unknown_fbc[0x10];
    int teams[4];
    unsigned int teamCount;
    char unknown_fe0[0x60];
    Level_00052A50 *level;

    void func_00052A50();
};

// State handler 54 of the table at 0x1F9888: for objects 0xc to 0x2b held by a player: in mode 0xb sets the voice's
// sound to 8 (when it plays); with a team not listed at +0xfcc goes to mode 0xc with sound 9; otherwise copies object
// 0xb's place record for its slot (from the stage's start entry, kind 0xa, when there is one), hands it to the game's
// entry 0x6d + slot, clears entry 0x8d + slot and sets the voice's sound 0xe. Then runs func_00060C90 and goes to
// state 0x37.
void Object_0004ABA0::func_00052A50()
{
    for (int id = 0xc; id <= 0x2b; id++) {
        Racer_00052A50 *racer = (Racer_00052A50 *)data_0022FCE0->func_000128C0(id);
        if (!racer)
            continue;
        Player_00052A50 *player = (Player_00052A50 *)data_0022FCE0->func_000128C0(racer->holder);
        if (!player)
            continue;
        if (racer->mode == 0xb) {
            Voice_00052A50 *voice = (Voice_00052A50 *)data_0022FCE0->func_000128C0(racer->voice);
            if (voice && func_00106FB0(voice->id) >= 0)
                func_00106F40(voice->id, 8);
            continue;
        }
        unsigned int i;
        for (i = 0; i < teamCount; i++) {
            if (teams[i] == player->team)
                break;
        }
        if (i < teamCount) {
            int start = stage->start;
            int slot = racer->slot;
            Object_00052A50 *places = (Object_00052A50 *)data_0022FCE0->func_000128C0(0xb);
            Place_00052A50 *place = &this->places[slot];
            *place = places->places[slot];
            if (start >= 0) {
                Start_00052A50 *entry = &level->starts[start];
                place->kind = 0xa;
                place->place[0] = entry->place[0];
                place->place[1] = entry->place[1];
                place->place[2] = entry->place[2];
                place->place[3] = entry->place[3];
                place->place[4] = entry->place[4];
                place->place[5] = entry->place[5];
            }
            data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
            data_0022FCE0->func_000127C0(slot + 0x8d, 0);
            Voice_00052A50 *voice = (Voice_00052A50 *)data_0022FCE0->func_000128C0(racer->voice);
            if (voice)
                func_00106F10(voice->id, 0xe);
        } else {
            racer->mode = 0xc;
            Voice_00052A50 *voice = (Voice_00052A50 *)data_0022FCE0->func_000128C0(racer->voice);
            if (voice)
                func_00106F40(voice->id, 9);
        }
    }
    func_00060C90();
    state = 0x37;
}
