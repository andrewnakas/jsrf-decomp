/* fuzzy: 36.6 */
/* const: 0x2bf20 */
/* const: 0x1a5e0 */
struct Record_00073440 {
    int score;
    int value;
    int first;
    int second;
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int seconds;
};

struct Object_00039BE0 {
    void func_0003B7E0(unsigned int stage, int kind, Record_00073440 *record);
};

extern Object_00039BE0 data_001EFFB0;
extern int data_0021C098[];
extern int data_0021C0F8[];
extern int data_0021C12C[];
extern int data_0021C160[];
extern int data_0021C194[];
extern unsigned int data_0021C638[][13];
extern unsigned int data_0021C770[][13];
extern unsigned int data_0021C8A8[][6];
extern unsigned int data_0021C938[][7];

// Populates the default ranking records (func_0003B7E0 of data_001EFFB0) for all four challenge modes across their
// stages (13, 13, 6, and 7 stages respectively), five entries per stage.
void func_00077400()
{
    int characters[5];
    characters[0] = 0;
    characters[1] = 1;
    characters[2] = 2;
    characters[3] = 3;
    characters[4] = 6;

    for (int i = 0; i < 13; i++) {
        unsigned int stage = data_0021C098[data_0021C0F8[i]];
        for (unsigned int j = 0; j < 5; j++) {
            Record_00073440 record;
            record.value = characters[j];
            if (j < 4) {
                record.score = data_0021C638[3 - j][i];
            } else {
                record.score = 0x2bf20;
            }
            record.first = 0;
            record.second = 4 - j;
            record.year = 2002;
            record.month = i + 2;
            record.day = j + 1;
            record.hour = 0;
            record.seconds = 0;
            data_001EFFB0.func_0003B7E0(stage, 0, &record);
        }
    }

    for (int i = 0; i < 13; i++) {
        unsigned int stage = data_0021C098[data_0021C12C[i]];
        for (unsigned int j = 0; j < 5; j++) {
            Record_00073440 record;
            record.value = characters[j];
            if (j < 4) {
                record.score = data_0021C770[4 - j][i];
            } else {
                record.score = 100;
            }
            record.first = 4 - j;
            record.second = 0;
            record.year = 2002;
            record.month = i + 2;
            record.day = j + 1;
            record.hour = 0;
            record.seconds = 0;
            data_001EFFB0.func_0003B7E0(stage, 1, &record);
        }
    }

    for (int i = 0; i < 6; i++) {
        unsigned int stage = data_0021C098[data_0021C160[i]];
        for (unsigned int j = 0; j < 5; j++) {
            Record_00073440 record;
            record.value = characters[j];
            if (j < 4) {
                record.score = data_0021C8A8[3 - j][i];
            } else {
                record.score = 0xd2f0;
            }
            record.first = 0;
            record.second = 4 - j;
            record.year = 2002;
            record.month = i + 2;
            record.day = j + 1;
            record.hour = 0;
            record.seconds = 0;
            data_001EFFB0.func_0003B7E0(stage, 2, &record);
        }
    }

    for (int i = 0; i < 7; i++) {
        unsigned int stage = data_0021C098[data_0021C194[i]];
        for (unsigned int j = 0; j < 5; j++) {
            Record_00073440 record;
            record.value = characters[j];
            if (j < 4) {
                record.score = data_0021C938[3 - j][i];
            } else {
                record.score = 0x1a5e0;
            }
            record.first = 0;
            record.second = 4 - j;
            record.year = 2002;
            record.month = i + 2;
            record.day = j + 1;
            record.hour = 0;
            record.seconds = 0;
            data_001EFFB0.func_0003B7E0(stage, 3, &record);
        }
    }
}
