/* fuzzy: 96.4 */
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

// An event (+0xc0c of object 7, one per index); see func_0002AD60. Only the fields this function writes are named.
struct Event_0002AD60 {
    char unknown_00[8];
    int value08;
    char unknown_0c[0xdc];
    unsigned int counts[5];
    int *tableFc[5];
    int *table110[5];
    int *table124[5];
    int *table138[5];
    int **table14c[5];
    unsigned int *sizes160[5];
    int mode174;
    int unknown_178;
    int unknown_17c;
    int unknown_180;
    char **names184;
};

// Reads an event's tables from `data`: four header words, five counts, five tables of counts[k] words each
// (+0x160 first), per-entry word lists sized by +0x160, then strings ending in "$r"; the strings of group
// `value` are copied to +0x184. Retail passes `data` in eax (custom convention, see the conv column); here it is
// an ordinary parameter.
void func_00029F50(char *data /* eax */, Event_0002AD60 *event, int value)
{
    int *words = (int *)data;
    unsigned int k;
    unsigned int j;
    unsigned int i;

    event->value08 = value;
    event->unknown_17c = *words++;
    event->unknown_180 = *words++;
    event->mode174 = *words++;
    if (value == 0) {
        event->mode174 = 3;
    } else {
        event->mode174 = 1;
    }
    event->unknown_178 = *words++;
    for (k = 0; k < 5; k++) {
        event->counts[k] = *words++;
    }

    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->sizes160[k] = new unsigned int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->sizes160[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->tableFc[k] = new int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->tableFc[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->table110[k] = new int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->table110[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->table124[k] = new int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->table124[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->table138[k] = new int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->table138[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->table14c[k] = new int *[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->table14c[k][j] = new int[event->sizes160[k][j]];
                for (i = 0; i < event->sizes160[k][j]; i++) {
                    event->table14c[k][j][i] = *words++;
                }
            }
        }
    }

    char *text = (char *)words;
    for (k = 0; k < (unsigned int)value; k++) {
        for (j = 0; j < event->counts[k]; j++) {
            for (i = 0; i < event->sizes160[k][j]; i++) {
                while (text[0] != '$' || text[1] != 'r') {
                    text++;
                }
                text += 2;
            }
        }
    }

    char *end = text;
    event->names184 = new char *[event->counts[value]];
    for (j = 0; j < event->counts[value]; j++) {
        i = 0;
        for (;;) {
            if (end[0] == '$' && end[1] == 'r') {
                end += 2;
                if (++i >= event->sizes160[value][j]) {
                    break;
                }
            }
            end++;
        }
        unsigned int length = end - text + 1;
        event->names184[j] = new char[length];
        memcpy(event->names184[j], text, length);
        event->names184[j][length - 1] = 0;
        text = end;
    }
}
