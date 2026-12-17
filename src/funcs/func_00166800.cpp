/* sym: ??0Object_001E3828@@QAE@PAUUnknown@@@Z = 0x00167D60 */
/* const: 0x6c479 */
struct Unknown;

// Called once, before the first device is made.
void __stdcall func_001BD5FA(unsigned long, void *);
// Set once func_001BD5FA has run.
extern int data_00265190;

// A device (table 0x1E3828, 0x480 bytes); slot 2 is its Release.
struct Object_001E3828 {
    Object_001E3828(Unknown *outer);
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
    char unknown_04[0x47c];
};

// DirectInput8 (table 0x1E21A0); Initialize is slot 7.
struct DirectInput8 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual long __stdcall func_00166800(void *argument1, void *argument2);

    Unknown *outer;
    long references;
    void *ready;
    void *argument;
    unsigned long unknown_14;
    Object_001E3828 *entries[4];
};

// Initialize: only once (else 0x800401F1) and only for version 0x800 (a later one 0x8007047E, an earlier one
// E_FAIL). Runs func_001BD5FA the first time, then makes the four devices; when one cannot be made, all are
// released again and E_OUTOFMEMORY is returned. Keeps the first argument and marks the object ready with 0x800.
long __stdcall DirectInput8::func_00166800(void *argument1, void *argument2)
{
    long result;
    if (ready) {
        result = 0x800401f1;
    } else {
        unsigned long version = (unsigned long)argument2;
        if (version == 0x800) {
            if (!data_00265190) {
                func_001BD5FA(0, 0);
                data_00265190 = 1;
            }
            for (unsigned int i = 0; i < 4; ++i) {
                entries[i] = new Object_001E3828(0);
                if (entries[i])
                    result = 0;
                else
                    result = 0x8007000e;
                if (result < 0)
                    break;
            }
            if (result >= 0) {
                argument = argument1;
                ready = (void *)0x800;
            } else {
                for (unsigned int j = 0; j < 4; ++j) {
                    if (entries[j]) {
                        entries[j]->slot2();
                        entries[j] = 0;
                    }
                }
            }
        } else {
            result = version > 0x800 ? 0x8007047e : 0x80004005;
        }
    }
    return result;
}
