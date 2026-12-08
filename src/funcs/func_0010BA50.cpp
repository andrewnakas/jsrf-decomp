/* sym: ?func_00011C90@Object_0010BA40@@UAEXXZ = 0x0010BA50 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;
};

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

// A model func_00025700 loads: bit 0 of +0x24 shows it, bit 3 hides it.
struct Model_0010BA50 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Score_0010BA50 {
    char unknown_00[0x44];
    int value;
    char unknown_48[4];
    int rank;
};

struct Rules_0010BA50 {
    char unknown_00[0x1c];
    int teams;
};

struct Mode_0010BA50 {
    char unknown_000[0x1040];
    Rules_0010BA50 *rules;
};

// A player's object: its entry at +0x8d4 and, on that entry, the character (+0xfbc), the player number (+0xc9c), the
// score step (+0xfc8) and the score (+0x101c).
struct Player_0010BA50 {
    char unknown_000[0x8d4];
    int entry;
    char unknown_8d8[0x3c4];
    int number;
    char unknown_ca0[0x31c];
    int character;
    char unknown_fc0[8];
    int step;
    char unknown_fcc[0x50];
    Score_0010BA50 *score;
};

struct Settings_0010BA50 {
    char unknown_00[0x10];
    int rounds;
};

struct Info_0004D460 {
    char unknown_000[0x114];
    Settings_0010BA50 *settings;
};

struct Object_00065730 {
    int func_00066FF0();
};

// A direct child of Node (table 0x1D2120, constructor func_0010B740, destructor func_0010BA40): the result screen of a
// multiplayer game.
struct Object_0010BA40 : Node {
    virtual ~Object_0010BA40();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    int unknown_040;
    Model_0010BA50 *sprites[4];
    Model_0010BA50 *models[4];
    Model_0010BA50 *poses[4];
    Model_0010BA50 *motions[4];
    float bars[4];
    unsigned int colors[4];
    void *frameModel;
    int unknown_0a8;
    float position[3];
    int rounds;
    int kinds[4];
    int teams[4];
    int characters[4];
    int players[4];
    int layout;
    int ownerId;
    float frameZ;
    int state;
    int unknown_10c;
    int unknown_110;
    int mode;
    int count;
    float total;
};

extern Game *data_0022FCE0;
extern Object_00065730 data_001FB8E8;
extern int data_0021C4B0[];
extern int data_0021C510[];

void *func_00025700(unsigned int index, int first, int second, int third);
void func_0004EA50(Info_0004D460 *info);
int __fastcall func_0014CC60(int value, int low, int high);

// Slot 1, by the state at 0x108: 0 waits until every player (objects 0xc..0xf) has an entry, takes their characters
// and numbers, loads the poses and motions of the layout (0x22.. for two teams of more than two, 0x1e.. otherwise),
// packs the kinds to the front and reads the round count and the length of the bars; 1 loads each player's sprite
// (by kind, 0x88..0x8d) and model (13, by character), colours them by team; 2 fills each bar from the player's score.
void Object_0010BA40::func_00011C90()
{
    int teamGame = 0;
    int found = 0;

    switch (state) {
    case 0: {
        Mode_0010BA50 *game = (Mode_0010BA50 *)data_0022FCE0->func_000128C0(9);
        if (game && (teamGame = game->rules->teams) != 0) {
            switch (mode) {
            case 5:
                count = 2;
                break;
            case 6:
                count = 4;
                break;
            default:
                count = data_0022FCE0->func_000127E0(0xc);
                break;
            }
        } else {
            count = 4;
        }

        for (int i = 0; i < 4; i++) {
            Player_0010BA50 *player = (Player_0010BA50 *)data_0022FCE0->func_000128C0(i + 0xc);
            if (player) {
                Player_0010BA50 *entry = (Player_0010BA50 *)data_0022FCE0->func_000128C0(player->entry);
                if (entry) {
                    characters[i] = data_0021C510[entry->character];
                    players[i] = entry->number;
                    found++;
                }
            }
        }
        if (found != count || count == 0 || found == 0) {
            break;
        }

        state = 1;
        if (teamGame && count > 2) {
            layout = 1;
        } else {
            layout = 0;
        }
        if (layout == 0) {
            frameZ = -18.7013f;
            poses[0] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x22);
            motions[0] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x1a);
            poses[1] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x23);
            motions[1] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x1b);
            poses[2] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x24);
            motions[2] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x1c);
            poses[3] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x25);
            motions[3] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x1d);
        } else if (layout == 1) {
            frameZ = 0.0f;
            poses[0] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x1e);
            motions[0] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x16);
            poses[1] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x1f);
            motions[1] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x17);
            poses[2] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x20);
            motions[2] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x18);
            poses[3] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x21);
            motions[3] = (Model_0010BA50 *)func_00025700(10, 0, 2, 0x19);
        }

        for (int i = 0; i < 4; i++) {
            if (kinds[i]) {
                for (int j = 0; j < i; j++) {
                    if (kinds[j] == 0) {
                        kinds[j] = kinds[i];
                        teams[j] = teams[i];
                        characters[j] = characters[i];
                        players[j] = players[i];
                        kinds[i] = 0;
                        teams[i] = 0;
                        characters[i] = 0;
                        players[i] = 0;
                        break;
                    }
                }
            }
        }

        Info_0004D460 info;
        func_0004EA50(&info);
        rounds = info.settings->rounds;
        if (rounds == 0) {
            rounds = 3;
        }
        total = (float)(unsigned int)(data_001FB8E8.func_00066FF0() * rounds);
        if (mode == 5) {
            kinds[1] = 5;
            layout = 0;
        }
        break;
    }
    case 1:
        for (int i = 0; i < 4; i++) {
            switch (kinds[i]) {
            case 1:
                sprites[i] = (Model_0010BA50 *)func_00025700(10, 0, 1, 0x88);
                colors[i] = 0xfffa9c37;
                break;
            case 2:
                sprites[i] = (Model_0010BA50 *)func_00025700(10, 0, 1, 0x89);
                colors[i] = 0xffb4d400;
                break;
            case 3:
                sprites[i] = (Model_0010BA50 *)func_00025700(10, 0, 1, 0x8a);
                colors[i] = 0xff007db8;
                break;
            case 4:
                sprites[i] = (Model_0010BA50 *)func_00025700(10, 0, 1, 0x8b);
                colors[i] = 0xff00ab4a;
                break;
            case 5:
                sprites[i] = (Model_0010BA50 *)func_00025700(10, 0, 1, 0x8c);
                colors[i] = 0xffff6400;
                break;
            case 6:
                sprites[i] = (Model_0010BA50 *)func_00025700(10, 0, 1, 0x8d);
                colors[i] = 0xff00ffff;
                break;
            }
            if (teams[i] == 1) {
                colors[i] = 0xffdcb400;
            } else if (teams[i] == 2) {
                colors[i] = 0xff009696;
            }
            models[i] = (Model_0010BA50 *)func_00025700(13, data_0021C4B0[characters[i]], 0, 0);
            if (models[i]) {
                models[i]->flags &= ~1;
                models[i]->flags |= 1;
                models[i]->flags &= ~8;
            }
            if (sprites[i]) {
                sprites[i]->flags &= ~1;
                sprites[i]->flags |= 1;
                sprites[i]->flags &= ~8;
            }
        }
        state = 2;
        break;
    case 2: {
        int length = data_001FB8E8.func_00066FF0();
        for (int i = 0; i < 4; i++) {
            Player_0010BA50 *player = (Player_0010BA50 *)data_0022FCE0->func_000128C0(players[i] + 0xc);
            if (player) {
                Player_0010BA50 *entry = (Player_0010BA50 *)data_0022FCE0->func_000128C0(player->entry);
                if (entry && entry->score) {
                    int value = func_0014CC60(entry->score->value, 0, length);
                    int rank = entry->score->rank;
                    if (rank < 0) {
                        bars[i] = 0.0f;
                    } else if (rank >= rounds) {
                        bars[i] = 1.0f;
                    } else {
                        bars[i] = (float)(entry->step * length + value) / total;
                    }
                }
            }
        }
        break;
    }
    }
}
