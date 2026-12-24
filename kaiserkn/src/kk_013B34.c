/* ROM 0x013B34: thunk to the fighter stand/idle state at 0x005606; leaves through jmp ($78(A2)). */
#include "kk_auto.h"

/* jsr to a routine that may wait for the next frame (jsr $a86 inside): the task then resumes at `ret`, so leave at once. */
#define CALLPC_Kk_0066D0 0x0066D0u
#define CALLPC_Kk_0066DE 0x0066DEu
#define CALLPC_Kk_00765C 0x00765Cu
#define CALL(fn, ret) do { push_long(m, r, (ret)); r->pc = CALLPC_##fn; \
    if (fn(m, r) < 0) return -1; \
    if (r->pc == 0x000A86u) return 0; } while (0)

static int s_exit(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[2] + 0x78u);                 /* movea.l $78(a2),a0 ; jmp (a0) */
    r->pc = r->a[0];
    return 0;
}

static void s_clr_vel(const f3mem_t *m, uint32_t a2)
{
    wr32(m, a2 + 0x34u, 0u);
    wr32(m, a2 + 0x38u, 0u);
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
}

/* 0x006008 */
static int s_6008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x000Cu);                       /* 0x006008 */
    if (!(rd8(m, a2 + 0x67u) & 0x02u))                  /* 0x00600E */
        wr16(m, a2 + 0x5Au, 0x000Eu);                   /* 0x006016 */
    CALL(Kk_0066D0, 0x00006020u);                       /* 0x00601C */
    wr16(m, a2 + 0x10u, 0x000Au);
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Eu));
    CALL(Kk_0066DE, 0x00006030u);                       /* 0x00602C */
    wr16(m, a2 + 0x9Eu, rd16(m, a2 + 0x62u));
    if (rd16(m, a2 + 0x5Eu) != 0u) {                    /* 0x006036 */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x10u));
        wr16(m, a2 + 0x5Eu, 0u);
        if (!(rd8(m, a2 + 0x67u) & 0x02u))
            wr16(m, a2 + 0x9Au, 0x0032u);
    }
    return s_exit(m, r);                                /* 0x006054 */
}

/* 0x005A0E */
static int s_5a0e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x0009u);                       /* 0x005A0E */
    CALL(Kk_0066D0, 0x00005A18u);                       /* 0x005A14 */
    if (rd16(m, a2 + 0xA0u) == 0u) {                    /* 0x005A24 */
        uint16_t w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a2 + 0x0Cu, w);
        wr16(m, a2 + 0x10u, 0x000Au);
    }
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA0u));           /* 0x005A3C */
    CALL(Kk_0066DE, 0x00005A46u);
    wr16(m, a2 + 0xA0u, rd16(m, a2 + 0x62u));
    if (rd16(m, a2 + 0x5Eu) != 0u) {                    /* 0x005A4C */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x08u));
        wr16(m, a2 + 0x5Eu, 0u);
        if (rd8(m, a2) & 0x40u)
            wr16(m, a2 + 0x9Au, 0x0032u);
    }
    return s_exit(m, r);                                /* 0x005A6A */
}

/* 0x005854 */
static int s_5854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x0004u);                       /* 0x005854 */
    CALL(Kk_0066D0, 0x0000585Eu);
    s_clr_vel(m, a2);                                   /* 0x00585E */
    wr16(m, a2 + 0x9Au, 0u);
    wr16(m, a2 + 0x10u, 0x000Au);
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA4u));
    CALL(Kk_0066DE, 0x00005888u);                       /* 0x005884 */
    wr16(m, a2 + 0xA4u, rd16(m, a2 + 0x62u));
    if (rd16(m, a2 + 0x5Eu) != 0u) {                    /* 0x00588E */
        wr16(m, a2 + 0xA4u, 0u);
        wr16(m, a2 + 0x5Eu, 0u);
    }
    return s_exit(m, r);                                /* 0x00589C */
}

int Kk_013B34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    /* 0x013B34 jmp $5606.w */
    if (r->pc == 0x005606u) goto L_005606;
L_005606:
    if (rd8(m, a2) & 0x10u)                             /* 0x005606 */
        return s_6008(m, r);
    if (rd8(m, a2) & 0x08u)                             /* 0x005610 */
        return s_5a0e(m, r);
    if (rd16(m, a2 + 0xA4u) != 0u || rd16(m, a2 + 0x9Au) != 0u) /* 0x00561A..0x005626 */
        return s_5854(m, r);

    wr16(m, a2 + 0x5Au, 0u);                            /* 0x00562A */
    CALL(Kk_0066D0, 0x00005632u);
    s_clr_vel(m, a2);                                   /* 0x005632 */
    wr16(m, a2 + 0x98u, 0u);
    wr16(m, a2 + 0x9Au, 0u);
    wr16(m, a2 + 0x9Cu, 0u);
    wr16(m, a2 + 0xA0u, 0u);
    wr16(m, a2 + 0xA2u, 0u);
    wr16(m, a2 + 0x10u, 0x000Au);                       /* 0x005656 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));

    if (rd8(m, a5 + 0x139Au) != 0u) {                   /* 0x005662 */
        wr16(m, a2 + 0x62u, 0u);
        CALL(Kk_0066DE, 0x00005670u);                   /* 0x00566C */
        return s_exit(m, r);
    }
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x96u));           /* 0x005676 */
    CALL(Kk_0066DE, 0x00005680u);
    wr16(m, a2 + 0x96u, rd16(m, a2 + 0x62u));
    CALL(Kk_00765C, 0x0000568Au);                       /* 0x005686 */
    return s_exit(m, r);
}
