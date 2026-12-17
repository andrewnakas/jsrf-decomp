void func_00106D40(unsigned int id, int value, int a, int b, int c);
void func_00106F10(unsigned int id, int value);
void func_00106F40(unsigned int id, int value);

struct Game {
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Finish_00054150 {
    char unknown_00[0x10];
};

struct Place_00054150 {
    int kind;
    char unknown_04[0x28];
    int unknown_2c;
    Finish_00054150 *finish;
};

struct Level_00054150 {
    char unknown_00[0xdc];
    Finish_00054150 *finishes;
};

struct Object_00053270 {
    char unknown_000[0x544];
    Place_00054150 places[1];
};

struct Voice_00053270 {
    char unknown_000[0x23c];
    unsigned int id;
};

struct Racer_00053270 {
    char unknown_000[0x8a4];
    int slot;
    char unknown_8a8[0xc];
    int mode;
    char unknown_8b8[0x1c];
    int holder;
    int voice;
};

struct Progress_00054150 {
    char unknown_00[0x44];
    int checkpoint;
    float dist;
    int lap;
};

struct Player_00054150 {
    char unknown_000[0xca0];
    int team;
    char unknown_ca4[0x320];
    int rank;
    int maxLap;
    int finished;
    int finishTime;
    char unknown_fd4[0x48];
    Progress_00054150 *progress;
};

struct Object_0004ABA0 {
    char unknown_000[0x2b8];
    Place_00054150 places[4];
    char unknown_388[0xc44];
    int teams[4];
    unsigned int teamCount;
    char unknown_fe0[0x60];
    Level_00054150 *level;
    int unknown_1044;
    int timer;

    unsigned int func_0004CCF0();
    void func_0004CDC0();
    int func_00054150(int targetLaps, int finishIndex);

    __forceinline void applyFinish(Place_00054150 *dst, int kind, int flag, Finish_00054150 *finish)
    {
        dst->kind = kind;
        dst->unknown_2c = flag;
        dst->finish = finish;
    }

    __forceinline void finishRacer(int slot, int finishIndex)
    {
        Object_00053270 *obj = (Object_00053270 *)data_0022FCE0->func_000128C0(0xb);
        Place_00054150 *dst = &places[slot];
        *dst = obj->places[slot];
        applyFinish(dst, 4, 0, &level->finishes[finishIndex]);
        obj->places[slot] = *dst;
        data_0022FCE0->func_000127C0(slot + 0x6d, (int)dst);
        data_0022FCE0->func_000127C0(slot + 0xcd, 1);
    }
};

// Updates racer lap counts, assigns race rankings by lap/checkpoint/distance, finishes racers reaching targetLaps,
// and closes out the race when all but one racer have finished or <= 1 active racer remains.
int Object_0004ABA0::func_00054150(int targetLaps, int finishIndex)
{
    unsigned int racerCount = 0;
    for (int id = 0xc; id <= 0x2b; id++) {
        Racer_00053270 *racer = (Racer_00053270 *)data_0022FCE0->func_000128C0(id);
        if (!racer)
            continue;
        Player_00054150 *player = (Player_00054150 *)data_0022FCE0->func_000128C0(racer->holder);
        if (!player)
            continue;
        if (player->maxLap < player->progress->lap) {
            player->maxLap = player->progress->lap;
            if (player->maxLap >= targetLaps) {
                player->maxLap = targetLaps;
            }
            if (player->maxLap == targetLaps - 1) {
                Voice_00053270 *voice = (Voice_00053270 *)data_0022FCE0->func_000128C0(racer->voice);
                if (voice) {
                    func_00106D40(voice->id, 2, 0, 0, 0);
                }
            }
        }
        racerCount++;
    }

    unsigned int rank = 0;
    for (int id = 0xc; id <= 0x2b && rank < racerCount; id++) {
        Racer_00053270 *racer = (Racer_00053270 *)data_0022FCE0->func_000128C0(id);
        if (!racer)
            continue;
        Player_00054150 *player = (Player_00054150 *)data_0022FCE0->func_000128C0(racer->holder);
        if (!player)
            continue;
        if (player->finished) {
            rank++;
        } else if (racer->mode != 0xb) {
            player->rank = 0;
        }
    }

    for (; rank < racerCount; rank++) {
        int bestLap = -1000;
        int bestCheckpoint = -1000;
        float bestDist = 10000.0f;
        int bestId = -1;
        for (int id = 0xc; id <= 0x2b; id++) {
            Racer_00053270 *racer = (Racer_00053270 *)data_0022FCE0->func_000128C0(id);
            if (!racer)
                continue;
            Player_00054150 *player = (Player_00054150 *)data_0022FCE0->func_000128C0(racer->holder);
            if (!player)
                continue;
            if (racer->mode == 0xb) {
                if (player->rank >= 0) {
                    Voice_00053270 *voice = (Voice_00053270 *)data_0022FCE0->func_000128C0(racer->voice);
                    if (voice) {
                        func_00106F40(voice->id, 8);
                    }
                    player->rank = -1;
                }
                continue;
            }
            if (player->finished || player->rank)
                continue;
            Progress_00054150 *prog = player->progress;
            if (prog->lap > bestLap) {
                bestLap = prog->lap;
                bestCheckpoint = prog->checkpoint;
                bestDist = prog->dist;
                bestId = id;
            } else if (prog->lap == bestLap) {
                if (prog->checkpoint > bestCheckpoint) {
                    bestLap = prog->lap;
                    bestCheckpoint = prog->checkpoint;
                    bestDist = prog->dist;
                    bestId = id;
                } else if (prog->checkpoint == bestCheckpoint) {
                    if (prog->dist < bestDist) {
                        bestLap = prog->lap;
                        bestCheckpoint = prog->checkpoint;
                        bestDist = prog->dist;
                        bestId = id;
                    }
                }
            }
        }
        if (bestId >= 0) {
            Racer_00053270 *racer = (Racer_00053270 *)data_0022FCE0->func_000128C0(bestId);
            if (racer) {
                Player_00054150 *player = (Player_00054150 *)data_0022FCE0->func_000128C0(racer->holder);
                if (player) {
                    player->rank = rank + 1;
                }
            }
        }
    }

    unsigned int finishedCount = 0;
    for (int i = 0; i < 4; i++) {
        Racer_00053270 *racer = (Racer_00053270 *)data_0022FCE0->func_000128C0(i + 0xc);
        if (!racer)
            continue;
        Player_00054150 *player = (Player_00054150 *)data_0022FCE0->func_000128C0(racer->holder);
        if (!player)
            continue;
        if (player->finished || racer->mode == 0xb) {
            finishedCount++;
            continue;
        }
        if (player->progress->lap >= targetLaps) {
            finishedCount++;
            if (player->rank == 1) {
                teams[0] = player->team;
                teamCount = 1;
            }
            player->finished = 1;
            finishRacer(i, finishIndex);
            player->finishTime = timer;
            Voice_00053270 *voice = (Voice_00053270 *)data_0022FCE0->func_000128C0(racer->voice);
            if (voice) {
                if (racerCount > 2) {
                    func_00106F10(voice->id, 0xd);
                } else {
                    func_00106F10(voice->id, 0xd);
                }
            }
        }
    }

    if (finishedCount >= racerCount - 1) {
        for (int id = 0xc; id <= 0x2b; id++) {
            Racer_00053270 *racer = (Racer_00053270 *)data_0022FCE0->func_000128C0(id);
            if (!racer || racer->mode != 0)
                continue;
            Player_00054150 *player = (Player_00054150 *)data_0022FCE0->func_000128C0(racer->holder);
            if (!player || player->finished)
                continue;
            finishRacer(racer->slot, finishIndex);
            player->finishTime = 0;
            player->finished = 1;
            Voice_00053270 *voice = (Voice_00053270 *)data_0022FCE0->func_000128C0(racer->voice);
            if (voice && player->rank == 1) {
                teams[0] = player->team;
                teamCount = 1;
            }
        }
        return 1;
    }

    if (func_0004CCF0() <= 1) {
        func_0004CDC0();
        return 1;
    }
    return 0;
}
