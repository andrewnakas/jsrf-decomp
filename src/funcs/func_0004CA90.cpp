struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// Objects 0xc-0x2b: the mode at +0x8b4 and the player's id at +0x8d4.
struct Owner_0004CA90 {
    char unknown_000[0x8b4];
    int mode;
    char unknown_8b8[0x1c];
    int player;
};

// What the player keeps at +0x101c: two scores and a time, compared in that order.
struct Score_0004CA90 {
    char unknown_00[0x44];
    int second;
    float time;
    int first;
};

// The player (table 0x1CCFF8).
struct Object_000A1C50 {
    char unknown_0000[0xfc4];
    int rank;
    int best;
    char unknown_0fcc[0x50];
    Score_0004CA90 *score;
};

// Object 9.
struct Object_0004ABA0 {
    void func_0004CA90();
};

// Called by func_00056990 (it does not use `this`): ranks the players of slots 0xc-0x2b. Players whose owner is not
// in mode 0xb take part (rank 0; +0xfc8 keeps the best first score), the others get rank -1. Each round picks the
// unranked player with the highest first score, then the highest second score, then the lowest time, and gives it
// the next rank (from 1); players still negative at the end get the number of players who took part.
void Object_0004ABA0::func_0004CA90()
{
    unsigned int count = 0;
    int i;
    for (i = 0xc; i <= 0x2b; i++) {
        Owner_0004CA90 *owner = (Owner_0004CA90 *)data_0022FCE0->func_000128C0(i);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player) {
                if (owner->mode != 0xb) {
                    if (player->best < player->score->first)
                        player->best = player->score->first;
                    count++;
                    player->rank = 0;
                } else {
                    player->rank = -1;
                }
            }
        }
    }
    for (unsigned int rank = 0; rank < count; rank++) {
        int first = -100;
        int second = -100;
        float time = 10000.0f;
        int found = -1;
        for (i = 0xc; i <= 0x2b; i++) {
            Owner_0004CA90 *owner = (Owner_0004CA90 *)data_0022FCE0->func_000128C0(i);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player && player->rank == 0) {
                    Score_0004CA90 *score = player->score;
                    if (score->first > first) {
                        first = score->first;
                        second = score->second;
                        time = score->time;
                        found = i;
                    } else if (score->first == first) {
                        if (score->second > second) {
                            first = score->first;
                            second = score->second;
                            time = score->time;
                            found = i;
                        } else if (score->second == second && score->time < time) {
                            first = score->first;
                            second = score->second;
                            time = score->time;
                            found = i;
                        }
                    }
                }
            }
        }
        if (found >= 0) {
            Owner_0004CA90 *owner = (Owner_0004CA90 *)data_0022FCE0->func_000128C0(found);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player)
                    player->rank = rank + 1;
            }
        }
    }
    for (i = 0xc; i <= 0x2b; i++) {
        Owner_0004CA90 *owner = (Owner_0004CA90 *)data_0022FCE0->func_000128C0(i);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player && player->rank < 0)
                player->rank = count;
        }
    }
}
