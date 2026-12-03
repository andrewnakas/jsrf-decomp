struct Vector3 {
    float x;
    float y;
    float z;
};

struct Cell_000A6DC0 {
    char unknown_00[0x90];
    Vector3 center;
    char unknown_9c[0x20];
    int *neighbors;
    unsigned int neighborCount;
    char unknown_c4[0xc];
};

struct Section_000A6DC0 {
    char unknown_00[0x10];
    Cell_000A6DC0 *cells;
};

int func_0004A6F0(Vector3 *point, Cell_000A6DC0 *cell);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

extern int data_00257C64;

struct Object_000A63C0 {
    char unknown_000[0x80];
    unsigned int sectionIndex;
    int firstCell;
    char unknown_088[0x10];
    int bestPath[512];
    unsigned int bestCount;
    float *weights;
    float bestDistance;

    int func_000A6510(Section_000A6DC0 *section, Cell_000A6DC0 *cell, int arg, int *path, int depth, int flags,
                      Vector3 *point, int *out, unsigned int section_index);
};

// Recursively searches section cell adjacency graph from `cell` toward target `(Vector3 *)arg`, pruning by cached
// remaining-distance weights and recording the shortest path into bestPath (+0x98) and bestCount (+0x898).
int Object_000A63C0::func_000A6510(Section_000A6DC0 *section, Cell_000A6DC0 *cell, int arg, int *path, int depth,
                                   int flags, Vector3 *point, int *out, unsigned int section_index)
{
    int found = 0;
    float minRem = 0.0f;
    data_00257C64++;
    if ((unsigned int)depth < 512) {
        if (func_0004A6F0((Vector3 *)arg, cell)) {
            float rem = func_0014C530((Vector3 *)arg, point);
            *(float *)out = rem;
            float total = rem + *(float *)&flags;
            if (total < bestDistance) {
                for (unsigned int i = 0; i < (unsigned int)depth; i++) {
                    bestPath[i] = path[i];
                }
                firstCell = path[0];
                bestDistance = total;
                bestCount = depth;
                sectionIndex = section_index;
                return 1;
            }
            return 0;
        }

        for (unsigned int i = 0; i < cell->neighborCount; i++) {
            unsigned int j;
            for (j = 0; j < (unsigned int)depth; j++) {
                if (path[j] == cell->neighbors[i]) {
                    break;
                }
            }
            if (j < (unsigned int)depth) {
                continue;
            }
            int nextIdx = cell->neighbors[i];
            path[depth] = nextIdx;
            if (weights[nextIdx] == 0.0f) {
                continue;
            }
            float nextDist = func_0014C530(&section->cells[nextIdx].center, point) + *(float *)&flags;
            if (weights[path[depth]] < 0.0f) {
                float subRem;
                Cell_000A6DC0 *nc = &section->cells[path[depth]];
                if (func_000A6510(section, nc, arg, path, depth + 1, *(int *)&nextDist,
                                  &nc->center, (int *)&subRem, section_index)) {
                    found = 1;
                    if (subRem == 0.0f) {
                        weights[path[depth]] = 0.0f;
                    } else {
                        weights[path[depth]] = subRem;
                        if (minRem == 0.0f) {
                            minRem = subRem;
                        } else if (minRem > subRem) {
                            minRem = subRem;
                        }
                    }
                } else {
                    weights[path[depth]] = 0.0f;
                }
            } else {
                float total = nextDist + weights[path[depth]];
                if (total < bestDistance) {
                    float subRem;
                    minRem = weights[path[depth]];
                    if (sectionIndex == section_index) {
                        unsigned int k;
                        for (k = 0; k < bestCount; k++) {
                            if (bestPath[k] == path[depth]) {
                                break;
                            }
                        }
                        if (k < bestCount) {
                            for (unsigned int m = k; m < bestCount; m++) {
                                path[depth + m - k] = bestPath[m];
                            }
                            bestCount = bestCount + (depth - k);
                            for (unsigned int n = 0; n < bestCount; n++) {
                                bestPath[n] = path[n];
                            }
                            firstCell = path[0];
                            bestDistance = total;
                            found = 1;
                        } else {
                            Cell_000A6DC0 *nc = &section->cells[path[depth]];
                            if (func_000A6510(section, nc, arg, path, depth + 1,
                                              *(int *)&nextDist, &nc->center, (int *)&subRem,
                                              section_index)) {
                                found = 1;
                            }
                        }
                    } else {
                        Cell_000A6DC0 *nc = &section->cells[path[depth]];
                        if (func_000A6510(section, nc, arg, path, depth + 1,
                                          *(int *)&nextDist, &nc->center, (int *)&subRem,
                                          section_index)) {
                            found = 1;
                        }
                    }
                }
            }
        }
    }
    if (found) {
        *(float *)out = minRem;
    } else {
        *(float *)out = 0.0f;
    }
    return found;
}
