/* ROM 0x0404EA: ease the object's velocity-Y (A4+0x1C) toward the value at
 * A4+0x8C, integrate it into A4+0x18, then call the 0x040852 velocity clamp /
 * position integrator and fall into the shared tail at 0x040B5A. */
#include "gl_auto.h"

int Gl_0404EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    r->d[0] = rd32(m, a4 + 0x8Cu);                                /* 0x0404EA */
    r->d[0] = r->d[0] - rd32(m, a4 + 0x18u);                      /* 0x0404EE */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);                  /* 0x0404F2 asr.l #7 */
    r->d[1] = r->d[0];                                            /* 0x0404F4 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);                  /* 0x0404F6 asr.l #1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);           /* 0x0404F8 */
    r->d[2] = rd32(m, a4 + 0x64u);                                /* 0x0404FC */
    r->d[2] = 0u - r->d[2];                                       /* 0x040500 neg.l */
    push_long(m, r, 0x040506u);                                   /* 0x040502 jsr 0x040852 */
    if (Gl_040852(m, r) < 0) return -1;
    /* 0x040506 jmp 0x040B5A */

    /* ---- shared tail: ROM 0x040B5A (same object in A4) ---- */
    push_long(m, r, 0x040B60u);                                  /* 0x040B5A */
    if (Gl_030798(m, r) < 0) return -1;
    /* 0x040B60 tst.l d1 ; 0x040B62 sne.b $d0(a4) */
    wr8(m, a4 + 0xD0u, (r->d[1] == 0u) ? 0x00u : 0xFFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);      /* 0x040B66 */
    if ((r->d[1] & 0xFFFFu) != 0u) {                             /* 0x040B68 beq */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);  /* 0x040B6A */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) return -1;                            /* 0x040B6E -> 0x040DA2 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {                   /* 0x040B72/76 */
            wr16(m, a4 + 0x3Au, 1u);                              /* 0x040B78 */
        }
    }
    push_long(m, r, 0x040B84u);                                   /* 0x040B7E */
    if (Gl_025632(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);      /* 0x040B84 */
    if ((r->d[1] & 0xFFFFu) != 0u) {                              /* 0x040B86 beq */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x3FFFu); /* 0x040B88 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);   /* 0x040B8C */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) return -1;                             /* 0x040B90 -> 0x040D46 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {                    /* 0x040B94/98 */
            wr16(m, a4 + 0x3Au, 1u);                               /* 0x040B9A */
        }
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x040BA0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au);       /* 0x040BA4 */
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                       /* 0x040BA8 bmi */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) - 1u); /* 0x040BAA */
        wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);                    /* 0x040BAC */
        if ((int16_t)(r->d[0] & 0xFFFFu) < 0) goto tail_bb4;        /* 0x040BB0 bmi */
        r->d[3] = 2u;                                              /* 0x040BB2 moveq #2 */
    }
tail_bb4:
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[3] & 0xFFFFu);       /* 0x040BB4 */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040BB6 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040BBA */
    r->d[5] = 0u;                                                  /* 0x040BBE moveq #0 */
    if (rd8(m, a4 + 0x8Au) != 0u) {                                /* 0x040BC0/0x040BC4 */
        /* 0x040B32 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x62u);
        r->a[0] = 0x000C0E5Cu;                                     /* 0x040B36 lea */
        goto tail_bde;                                             /* 0x040B3C */
    }
    if (rd16(m, a4 + 0x76u) != 0u) {                               /* 0x040BC8/CC */
        /* 0x040B40 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x76u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 7u); /* 0x040B44 */
        if ((r->d[5] & 0xFFFFu) >= 4u) {                           /* 0x040B48 bmi */
            r->d[5] = 4u;                                          /* 0x040B4E */
        }
        r->a[0] = 0x000C0E86u;                                     /* 0x040B50 lea */
        goto tail_bde;                                             /* 0x040B56 */
    }
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd8(m, a4 + 0x38u);        /* 0x040BD0 move.b */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)(((r->d[5] & 0xFFu) + 8u) & 0xFFu);        /* 0x040BD4 addq.b */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)(((r->d[5] & 0xFFu) >> 4) & 0xFFu);        /* 0x040BD6 lsr.b #4 */
    r->a[0] = 0x000C0EDAu;                                         /* 0x040BD8 lea */

tail_bde:
    push_long(m, r, (uint32_t)r->d[7]);                            /* 0x040BDE move.l d7,-(a7) */
    push_long(m, r, 0x040BE6u);                                    /* 0x040BE0 */
    if (Gl_02DB44(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                        /* 0x040BE6 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                        /* 0x040BEA */
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x040BEE move.l (a7)+ */
    r->a[7] += 4u;
    r->d[2] = r->d[0];                                             /* 0x040BF0 */
    r->d[6] = r->d[1];                                             /* 0x040BF2 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint16_t)((r->d[6] & 0xFFFFu) + 0x100u);            /* 0x040BF4 addi.w */
    if ((r->d[6] & 0xFFFFu) > 0x200u) return -1;                   /* 0x040BF8/FC -> 0x040D6A */
    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              (uint16_t)((r->d[2] & 0xFFFFu) + 0xD8u);             /* 0x040C00 addi.w */
    if ((r->d[2] & 0xFFFFu) > 0x1B0u) return -1;                   /* 0x040C04/08 -> 0x040D6A */

    /* 0x040C0C movem.l d3-d7/a0,-(a7): D3 at the lowest address */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x040C16u);                                    /* 0x040C10 jsr 0x030738 */
    if (Gl_030738(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7] + 0u);                               /* 0x040C16 movem.l (a7)+ */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;

    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040C1A */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040C1E */
    r->d[2] = 0u;                                                  /* 0x040C22 moveq #0 */
    push_long(m, r, 0x040C2Au);                                    /* 0x040C24 jsr 0x02B310 */
    if (Gl_02B310(m, r) < 0) return -1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);    /* 0x040C2A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu);       /* 0x040C2E */
    if ((int16_t)(r->d[0] & 0xFFFFu) < 0) goto tail_rts;           /* 0x040C32 bmi */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] & 0xFFFFu) & 0x000Cu); /* 0x040C34 */
    if ((r->d[1] & 0xFFFFu) != 0u) return -1;                      /* 0x040C38 -> 0x040CCA */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x7F08u);    /* 0x040C3C */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] & 0xFFFFu) & 3u); /* 0x040C40 */
    if ((r->d[1] & 0xFFFFu) == 0u) return -1;                      /* 0x040C44 -> 0x040CCA */

tail_rts:
    /* 0x040C48 rts */
    r->a[7] += 4u;
    return 0;
}
