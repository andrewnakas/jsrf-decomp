/* fuzzy: 69.4 */
extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);

// A loaded talk event of the list at +0x1584 (next at +0xd0, previous at +0xd4).
struct Talk_00038B90 {
    int key;
    int kind;
    int unknown_08;
    unsigned int counts[5];
    int *first[5];
    int *second[5];
    int *third[5];
    unsigned int *fourth[5];
    int *fifth[5];
    int **tables[5];
    int unknown_98;
    int unknown_9c;
    int unknown_a0;
    char **entries;
};

// Reads a talk event file into `talk` for `kind`: two words (+0x9c, +0xa0), a word stored at +0x98 and then
// replaced by 4 for kind 0 or 2 otherwise, a word (+0x08) and the five counts (+0x0c); then for each count k the
// arrays +0x5c, +0x20, +0x34, +0x48 and +0x70 of counts[k] words, and the tables +0x84 (counts[k] arrays of
// +0x5c[k][j] words). The strings follow, each ended by "$r": the groups of the kinds before `kind` are skipped,
// and the entries of `kind` (+0xa4) are copied out with a terminating zero.
// Retail passes `data` in eax (custom convention, see the conv column); here it is an ordinary first parameter.
void func_00038530(void *data, Talk_00038B90 *talk, unsigned int kind)
{
    int *p = (int *)data;
    talk->kind = kind;
    talk->unknown_9c = *p++;
    talk->unknown_a0 = *p++;
    talk->unknown_98 = *p++;
    talk->unknown_98 = kind == 0 ? 4 : 2;
    talk->unknown_08 = *p++;
    int k;
    for (k = 0; k < 5; k++)
        talk->counts[k] = *p++;
    unsigned int j;
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->fourth[k] = (unsigned int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->fourth[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->first[k] = (int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->first[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->second[k] = (int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->second[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->third[k] = (int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->third[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->fifth[k] = (int *)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++)
                talk->fifth[k][j] = *p++;
        }
    }
    for (k = 0; k < 5; k++) {
        if (talk->counts[k] > 0) {
            talk->tables[k] = (int **)operator new(talk->counts[k] * 4);
            for (j = 0; j < talk->counts[k]; j++) {
                talk->tables[k][j] = (int *)operator new(talk->fourth[k][j] * 4);
                for (unsigned int m = 0; m < talk->fourth[k][j]; m++)
                    talk->tables[k][j][m] = *p++;
            }
        }
    }
    char *text = (char *)p;
    for (unsigned int group = 0; group < kind; group++) {
        for (j = 0; j < talk->counts[group]; j++) {
            for (unsigned int m = 0; m < talk->fourth[group][j]; m++) {
                while (text[0] != '$' || text[1] != 'r')
                    text++;
                text += 2;
            }
        }
    }
    char *start = text;
    talk->entries = (char **)operator new(talk->counts[kind] * 4);
    for (j = 0; j < talk->counts[kind]; j++) {
        unsigned int m = 0;
        for (;; text++) {
            if (text[0] == '$' && text[1] == 'r') {
                text += 2;
                if (++m >= talk->fourth[kind][j])
                    break;
            }
        }
        unsigned int size = text - start + 1;
        talk->entries[j] = (char *)operator new(size);
        memcpy(talk->entries[j], start, size);
        talk->entries[j][size - 1] = 0;
        start = text;
    }
}
