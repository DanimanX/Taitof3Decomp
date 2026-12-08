/* ROM 0x0613E0: per-part state machine: drop the timer when A2+0xF bit7 is
 * set, skip while A2+0x1C is in 0x40..0x63, else jump through the offset
 * table at 0x061418 (0x00CC = bare rts, 0x0008 / 0x0046 / 0x0096 = handlers).
 * Handler calls 0x0424AE and 0x03A3B8 are not translated yet. */
#include "gl_auto.h"

/* ROM 0x0613E0: per-part switch, dispatched through the offset table at
 * 0x061418 (entries 0x00CC 0x0008 0x0046 0x0096). */
int Gl_0613E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];
    int idx;

    if (rd16(m, r->a[5] - 0x5CE4u) != 0u) {             /* 0x0613E0 */
        r->a[7] = sp + 4u;                              /* 0x0613E6 rts */
        return 0;
    }
    if ((rd8(m, a2 + 0x0Fu) & 0x80u) != 0u) {           /* 0x0613E8 tst.b $f(a2) ; bpl */
        wr16(m, a2 + 0x0Eu, 0u);                        /* 0x0613EE clr.w $e(a2) */
        r->a[7] = sp + 4u;                              /* 0x0613F2 rts */
        return 0;
    }
    if ((int16_t)rd16(m, a2 + 0x1Cu) > 0x63) {          /* 0x0613F4 cmpi.w #$63 ; bgt */
        /* 0x061406 */
    } else if (((uint16_t)(rd16(m, a2 + 0x1Cu) - 0x40u) & 0x8000u) != 0u) { /* 0x0613FC cmpi.w #$40 ; bmi */
        /* 0x061406 */
    } else {
        r->a[7] = sp + 4u;                              /* 0x061404 rts */
        return 0;
    }
    /* 0x061406 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (rd16(m, a2 + 0x0Eu) & 3u);
    idx = (int)(uint16_t)rd16(m, 0x061418u + (r->d[0] & 0xFFFFu) * 2u); /* 0x06140E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)idx;
    switch (idx) {
    case 0x00CC:
        r->a[7] = sp + 4u;                              /* 0x0614E4 rts */
        return 0;
    case 0x0008:
        /* 0x061420 */
        r->d[0] = rd32(m, r->a[4] + 0xA0u);
        r->d[1] = rd32(m, r->a[4] + 0xA4u) - 0xA00u;
        r->d[4] = 0u;
        r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, r->a[5] - 0x5CF0u);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] + 0x2Cu);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] << 8); /* 0x061438 asl.w #8,d4 */
        r->d[4] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4]; /* 0x06143A ext.l */
        r->d[4] += 0x20000u;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x00C0u;    /* 0x061442 move.w #$c0,d5 */
        r->a[0] = r->a[4] + 0x08u;                      /* 0x061446 lea $8(a4),a0 */
        return -1;                                      /* 0x06144E jsr 0x0424AE: not translated */
    case 0x0046:
        /* 0x06145E */
        wr16(m, a2 + 0x0Eu, 0u);
        r->d[0] = rd32(m, r->a[4] + 0xA0u) - rd32(m, r->a[5] - 0x2968u);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);    /* 0x06146A asr.l #8 */
        if ((r->d[0] & 0x8000u) == 0u) {                /* 0x06146C tst.w d0 ; bpl */
            /* fall through */
        } else {
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[0]); /* 0x061470 neg.w */
        }
        if ((int16_t)(uint16_t)r->d[0] <= 0x6C) {        /* 0x061472 cmpi.w #$6c,d0 ; ble */
            r->a[7] = sp + 4u;                          /* 0x061478 rts */
            return 0;
        }
        r->d[0] = rd32(m, r->a[4] + 0xA0u) + 0x100u;
        r->d[1] = rd32(m, r->a[4] + 0xA4u) - 0x800u;
        r->d[2] = 0u;
        r->d[4] = 0u;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x003Bu;    /* 0x061492 moveq #$3b,d3 */
        r->a[0] = r->a[4] + 0x08u;
        return -1;                                      /* 0x061498 jsr 0x03A3B8: not translated */
    case 0x0096:
        /* 0x0614AE */
        wr16(m, a2 + 0x0Eu, 0u);
        r->d[0] = rd32(m, r->a[4] + 0xA0u) + 0x100u;
        r->d[1] = rd32(m, r->a[4] + 0xA4u) - 0x800u;
        r->d[2] = 0u;
        r->d[4] = 1u;                                   /* 0x0614C8 moveq #1,d4 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x003Bu;    /* 0x0614CA moveq #$3b,d3 */
        r->a[0] = r->a[4] + 0x08u;
        return -1;                                      /* 0x0614D0 jsr 0x03A3B8: not translated */
    default:
        return -1;
    }
}
