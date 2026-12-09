/* Small SDK functions, batch f (VT pilot). Behaviour-checked only. */

extern float _builtin_sqrtf(float);
extern void *game_memset(void *d, int c, int n);
extern int kmSetFogDensity(int v);
extern int gdFsReopenHn(int a, int b, int c, int d);
extern int gdFsRead(int h, int a, int b);
extern void ADXSTMF_ExecHndl(char *p);
extern int kmiWriteRegister(int reg, int val);
extern int kmyiCheckNativeHandle(int h);
extern void ADXB_ExecOneAuUlaw(char *p);
extern void ADXB_ExecOneAu8(char *p);
extern void ADXB_ExecOneAu16(char *p);
extern int game_memcmp(char *a, char *b, int n);
extern int kmiReadRegister(int a);

extern unsigned int gNlPrintFlags;
extern int gLightGunPosition[];
extern char *gGdFsGlobalState;
extern char gAdxStreamFileHandles[];
extern int gAdxfInvalidateReadCache;
extern int gAdxfCommandHistoryWriteIndex;
extern char gAdxfCommandSequences[];
extern char gAdxfCommandHistory[];
extern char gAdxfPartitionInfoTable[];
extern char gAdxfFileHandles[];
extern int gSjRbfInitCount;
extern char gSjRbfHandles[];
extern char gRenderPacketQueues[];
extern char gRenderPacketQueueNextLinks[];
extern int gDisplayFilterUsesSharedFrameBuffer;
extern char *gMapleDriver;
extern char gAdxSpsdMagic[];


void ADXSTM_ExecServer(void)
{
    char *stream = gAdxStreamFileHandles;
    do {
        if (*stream == 1)
            ADXSTMF_ExecHndl(stream);
        stream += 100;
    } while (stream < gAdxStreamFileHandles + 3200);
}

int ADXSTM_SetBufSize(int *p, int a, int b)
{
    p[7] = a;
    p[6] = b;
    return 1;
}

void ADXF_Finish(void)
{
    gAdxfInvalidateReadCache = 0;
    gAdxfCommandHistoryWriteIndex = 0;
    game_memset(gAdxfCommandSequences, 0, 32);
    game_memset(gAdxfCommandHistory, 255, 4096);
    game_memset(gAdxfPartitionInfoTable, 0, 1024);
    game_memset(gAdxfFileHandles, 0, 768);
}

void SJRBF_Init(void)
{
    if (gSjRbfInitCount > 0)
        return;
    gSjRbfInitCount = gSjRbfInitCount + 1;
    game_memset(gSjRbfHandles, 0, 3072);
}

void SJRBF_Destroy(int *ring)
{
    if (ring) {
        game_memset(ring, 0, 48);
        ring[1] = 0;
    }
}


void ADXB_ExecOneAu(char *p)
{
    short t = *(short *)(p + 170);
    if (t == 2)
        ADXB_ExecOneAuUlaw(p);
    else if (t == 1)
        ADXB_ExecOneAu8(p);
    else
        ADXB_ExecOneAu16(p);
}

int ADXB_CheckSpsd(char *header)
{
    return game_memcmp(header, gAdxSpsdMagic, 4) == 0;
}

