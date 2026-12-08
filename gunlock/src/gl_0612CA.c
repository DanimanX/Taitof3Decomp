/* ROM 0x0612CA: draw one part slot at A2 (frame word from the part's own
 * frame table through A2+4, position from the two ROM tables at 0x061376 /
 * 0x061386) and run its per-part state machine 0x0613E0. Called from
 * 0x061174 with A2 = A4+0x160+0x20*slot and D3 = status word. */
#include "gl_auto.h"

/* ROM 0x0613E0: per-part switch, dispatched through the offset table at
 * 0x061418 (entries 0x00CC 0x0008 0x0046 0x0096). */
static int Gl_0613E0_(const f3mem_t *m, f3regs_t *r)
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

int Gl_0612CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];
    uint32_t a0;

    wr32(m, a4 + 0xA8u, r->d[3]);                       /* 0x0612CA move.l d3,$a8(a4) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 0x08u); /* 0x0612CE */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] << 3); /* 0x0612D2 asl.w #3 */
    r->d[2] = (r->d[2] & 0xFFFF0000u)
              | (uint16_t)((uint16_t)r->d[2] + rd16(m, a2 + 0x0Cu)); /* 0x0612D4 add.w */
    a0 = rd32(m, a2 + 0x04u);                           /* 0x0612D8 movea.l $4(a2),a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
              | rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 2u); /* 0x0612DC */
    wr16(m, a4 + 0xACu, (uint16_t)r->d[5]);             /* 0x0612E0 move.w d5,$ac(a4) */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a2);    /* 0x0612E4 move.w (a2),d6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | rd16(m, 0x061376u + (r->d[6] & 0xFFFFu) * 2u); /* 0x0612E6 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x0612EC ext.l */
    r->d[0] <<= 8;                                      /* 0x0612EE asl.l #8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | rd16(m, 0x061386u + (r->d[6] & 0xFFFFu) * 2u); /* 0x0612F0 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x0612F6 ext.l */
    r->d[1] <<= 8;                                      /* 0x0612F8 asl.l #8 */
    r->d[0] += rd32(m, a4 + 0x08u);                     /* 0x0612FA */
    r->d[1] += rd32(m, a4 + 0x0Cu);                     /* 0x0612FE */
    r->d[1] += rd32(m, a4 + 0xCCu);                     /* 0x061302 */
    wr32(m, a4 + 0xA0u, r->d[0]);                       /* 0x061306 */
    wr32(m, a4 + 0xA4u, r->d[1]);                       /* 0x06130A */
    r->a[0] = 0x000C2C6Eu;                              /* 0x06130E lea $c2c6e.l,a0 */

    if (rd8(m, a4 + 0x86u) != 0u && rd32(m, a4 + 0x10u) == 0u) { /* 0x061314..0x06131E */
        /* 0x061320 movem.l d7/a1-a2,-(a7) */
        r->a[7] = sp - 12u;
        wr32(m, r->a[7] + 0u, r->d[7]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        wr32(m, r->a[7] + 8u, r->a[2]);
        push_long(m, r, 0x06132Au);                     /* 0x061324 jsr 0x2DD84 */
        if (Gl_02DD84(m, r) < 0) {
            return -1;
        }
        r->d[7] = rd32(m, r->a[7] + 0u);                /* 0x06132A movem.l (a7)+ */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        push_long(m, r, 0x061332u);                     /* 0x06132E jsr 0x0613E0 */
        if (Gl_0613E0_(m, r) < 0) {
            return -1;
        }
    } else {
        r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;         /* 0x061334..0x061338 */
        r->a[7] = sp - 12u;                             /* 0x06133E movem.l d7/a1-a2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[7]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        wr32(m, r->a[7] + 8u, r->a[2]);
        push_long(m, r, 0x061348u);                     /* 0x061342 jsr 0x29B76 */
        if (Gl_029B76(m, r) < 0) {
            return -1;
        }
        r->d[7] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
    }
    /* 0x06134C */
    r->d[0] = rd32(m, a4 + 0xA0u);
    r->d[1] = rd32(m, a4 + 0xA4u);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = rd32(m, a4 + 0xA8u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0xACu);
    r->a[0] = 0x000C2C6Eu;
    r->a[7] = sp - 12u;                                 /* 0x061366 movem.l d7/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    push_long(m, r, 0x061370u);                         /* 0x06136A jsr 0x2BC2C */
    if (Gl_02BC2C(m, r) < 0) {
        return -1;
    }
    r->d[7] = rd32(m, r->a[7] + 0u);                    /* 0x061370 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x061374 rts */
    return 0;
}
