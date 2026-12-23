/* Straight-line functions with calls and guards (batch gen_in): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

extern int _builtin_get_imask(void);
extern void _builtin_prefetch(void *);
extern void _builtin_set_imask(int);
int charaTexFree(int);
int cpuAimPointSet(int, int, float, float);
int entryCountJoined(void);
int kmtex_GetTextureLevel(int, int);
int kmyCopyToTexture(int, int, int, int);
int kmyCopyToTextureRom(int, int, int, int);
int kmyMemCopy(int, int, int);
int ndbIsValid(void);
int ndbLoadStart(void);
int nlRand(void);
int padDirAny(int);
int padDirRepeat(int, int);
int selCellClear(int);
int selModelSpawn(int, int);
int selSlot0FlagSet(void);
int set_event(int, int);
int sndSe05_04(void);
int sndSeCursor(void);
int syG2AicaFifoWaitEmpty(void);
int syG2DmaResumeAll(void);
int syG2DmaSuspendAll(void);
int syG2FifoWaitEmpty(void);
int selCursorInputB(int a4, int a5, int a6, int a7);
int selCursorInput(int a4, int a5);
int ndbGetTargets(int a4, int a5, int a6);
int cpuMeterInput(int a4, int a5, int a6, float f4, float f5, float f6, float f7);
int resultTallyStart(int a4, int a5, int a6, int a7);
int kmSetUserClipping(int a4, int a5, int a6, int a7);
int syG2Write(int a4, int a5, int a6, int a7, int a8, int a9);
int _pd_peripheral_set_data(int a4, int a5, int a6);
int kmtex_ConvertSmallVQToMem(int a4, int a5, int a6, int a7);
int copySmallVQToTextureRom(int a4, int a5, int a6, int a7);
int cpuDblIsMyBall(int a4);




int resultTallyStart(int a4, int a5, int a6, int a7)
{
    int t0;
    int t87;
    int t1;
    int t2;
    int t35;
    int t37;
    int t38;
    int t39;
    int t41;
    int t50;
    int t51;
    int t62;
    int t63;
    int t84;

    t0 = *(int *)0x8C287D5C;
    t87 = t0;
    if (t0 == 2) {
    } else {
        t1 = set_event(0x50, 0x8C085C24);
        *(float *)((t1 + 0x18)) = 0.0f;
        *(unsigned int *)((t1 + 0x20)) = 0x0;
        *(unsigned int *)((t1 + 0x40)) = 0x0;
        *(unsigned int *)((t1 + 0x48)) = 0x0;
        *(unsigned int *)((t1 + 0x3C)) = 0x0;
        *(unsigned int *)((t1 + 0x4C)) = 0x0;
        t2 = *(int *)0x8C301BC4;
        if (t2 == 4) {
            *(unsigned int *)((t1 + 0x20)) = 0x1;
            *(unsigned int *)((t1 + 0x24)) = 0xFFFFFFFF;
            if ((*(int *)0x8C287B00) == (*(int *)0x8C287C64)) {
                *(unsigned int *)((t1 + 0x1C)) = (*(int *)0x8C343268);
            } else {
                *(unsigned int *)((t1 + 0x1C)) = (*(int *)0x8C3432A0);
            }
        } else {
            if (t2 == 0) {
                *(unsigned int *)((t1 + 0x20)) = 0x0;
                *(unsigned int *)((t1 + 0x24)) = (*(int *)0x8C287AD0);
                if ((*(int *)0x8C287B00) != (*(int *)0x8C287C64)) {
                    *(unsigned int *)((t1 + 0x1C)) = 0x1;
                } else {
                    *(unsigned int *)((t1 + 0x1C)) = 0x0;
                }
            } else {
                if (t2 == 1) {
                    *(unsigned int *)((t1 + 0x20)) = 0x0;
                    *(unsigned int *)((t1 + 0x24)) = (*(int *)0x8C287AD4);
                    if ((*(int *)0x8C287B04) == (*(int *)0x8C287C64)) {
                        *(unsigned int *)((t1 + 0x1C)) = 0x1;
                    } else {
                        *(unsigned int *)((t1 + 0x1C)) = 0x0;
                    }
                }
            }
        }
        *(unsigned int *)((t1 + 0x44)) = (*(int *)0x8C287B88);
        *(unsigned int *)((t1 + 0x38)) = 0x1E;
        *(unsigned int *)((t1 + 0x14)) = 0xC8;
        if ((*(int *)0x8C287ADC) == 2) {
            t35 = *(int *)((t1 + 0x1C));
            *(unsigned int *)((t1 + 0x28)) = (*(int *)(((((((t35 << 2) << 1) + t35) << 2) + 0x8C287B8C) + 0x4)));
            t37 = *(int *)((t1 + 0x1C));
            t38 = *(int *)(((((((t37 << 2) << 1) + t37) << 2) + 0x8C287B8C) + 0x0));
            *(unsigned int *)((t1 + 0x2C)) = t38;
            if (t38 == 0) {
                t39 = *(int *)((t1 + 0x1C));
                *(unsigned int *)((t1 + 0x28)) = (*(int *)(((((((((-t39) + 0x1) << 2) << 1) + ((-t39) + 0x1)) << 2) + 0x8C287B8C) + 0x4)));
                t41 = *(int *)((t1 + 0x1C));
                *(unsigned int *)((t1 + 0x2C)) = (*(int *)(((((((((-t41) + 0x1) << 2) << 1) + ((-t41) + 0x1)) << 2) + 0x8C287B8C) + 0x0)));
            }
        } else {
            if ((*(int *)0x8C287B00) == (*(int *)0x8C287C64)) {
                *(unsigned int *)((t1 + 0x28)) = ((*(int *)0x8C287B90) + (*(int *)0x8C287BD8));
                t50 = *(int *)0x8C287B8C;
                t51 = *(int *)0x8C287BD4;
                *(unsigned int *)((t1 + 0x2C)) = (t50 + t51);
                if ((t50 + t51) == 0) {
                    *(unsigned int *)((t1 + 0x28)) = ((*(int *)0x8C287BB4) + (*(int *)0x8C287BFC));
                    *(unsigned int *)((t1 + 0x2C)) = ((*(int *)0x8C287BB0) + (*(int *)0x8C287BF8));
                }
            } else {
                *(unsigned int *)((t1 + 0x28)) = ((*(int *)0x8C287BB4) + (*(int *)0x8C287BFC));
                t62 = *(int *)0x8C287BB0;
                t63 = *(int *)0x8C287BF8;
                *(unsigned int *)((t1 + 0x2C)) = (t62 + t63);
                if ((t62 + t63) == 0) {
                    *(unsigned int *)((t1 + 0x28)) = ((*(int *)0x8C287B90) + (*(int *)0x8C287BD8));
                    *(unsigned int *)((t1 + 0x2C)) = ((*(int *)0x8C287B8C) + (*(int *)0x8C287BD4));
                }
            }
        }
        t84 = (int)((int)((*(int *)((t1 + 0x2C))) - (*(int *)((t1 + 0x28)))) / (int)0x1E);
        *(unsigned int *)((t1 + 0x30)) = t84;
        *(unsigned int *)((t1 + 0x34)) = ((*(int *)((t1 + 0x2C))) - (*(int *)((t1 + 0x28))));
        t87 = t84;
    }
    return t87;
}


