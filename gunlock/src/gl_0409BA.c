/* ROM 0x0409BA: movement tick for the "roaming" object state -- 0x030798 for
 * the collision-layer damage, then the frame/animation choice (0x040974's
 * sprite set when A4+0x8A is set, 0x040994's when A4+0x76 is set, else the
 * 0xC0EDA table indexed by (A4+0x38+8)>>4 from A4+0x62) and the shared 0x040A0C
 * tail: project, optional 0x02B310 sprite update, 0x03058A, on-screen test. */
#include "gl_auto.h"

int Gl_0409BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x0409C0u);                                    /* 0x0409BA jsr 0x030798 */
    if (Gl_030798(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x0409C0 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) != 0u) {                               /* 0x0409C2 beq */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);    /* 0x0409C4 sub.w */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) return -1;                              /* 0x0409C8 -> 0x040D74 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {                     /* 0x0409CC/0x0409D0 */
            wr16(m, a4 + 0x3Au, 1u);                                /* 0x0409D2 */
        }
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x0409D8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au);        /* 0x0409DC */
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                        /* 0x0409E0 bmi */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((r->d[0] & 0xFFFFu) - 1u);             /* 0x0409E2 subq.w */
        wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);                     /* 0x0409E4 */
        if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                    /* 0x0409E8 bmi */
            r->d[3] = 2u;                                           /* 0x0409EA moveq #2 */
        }
    }
    if (rd8(m, a4 + 0x8Au) != 0u) {                                 /* 0x0409EC/0x0409F0 */
        /* 0x040974: frame set A */
        if (rd8(m, a4 + 0xD2u) != 0u) {                             /* 0x040974 */
            r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x62u);/* 0x040988 */
            r->a[0] = 0x000C0F3Au;                                  /* 0x04098C */
        } else {
            r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x62u);/* 0x04097A */
            r->a[0] = 0x000C0E5Cu;                                  /* 0x04097E */
        }
        goto tail_a0c;
    }
    if (rd16(m, a4 + 0x76u) != 0u) {                                /* 0x0409F4/0x0409F8 */
        /* 0x040994: frame set B */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x76u);    /* 0x040994 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 7u); /* 0x040998 */
        if ((r->d[5] & 0xFFFFu) >= 4u) {                            /* 0x04099C/0x0409A0 */
            r->d[5] = 4u;                                           /* 0x0409A2 */
        }
        if (rd8(m, a4 + 0xD2u) != 0u) {                             /* 0x0409A4/0x0409A8 */
            r->a[0] = 0x000C0F64u;                                  /* 0x0409B2 */
        } else {
            r->a[0] = 0x000C0E86u;                                  /* 0x0409AA */
        }
        goto tail_a0c;
    }
    r->a[0] = 0x000C0EDAu;                                          /* 0x0409FC lea */
    r->d[5] = 0u;                                                   /* 0x040A02 moveq #0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd8(m, a4 + 0x38u);         /* 0x040A04 move.b */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)(((r->d[5] & 0xFFu) + 8u) & 0xFFu);         /* 0x040A08 addq.b */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)(((r->d[5] & 0xFFu) >> 4) & 0xFFu);         /* 0x040A0A lsr.b #4 */

tail_a0c:
    /* ---- shared tail: ROM 0x040A0C ---- */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040A0C */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040A10 */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x040A14 */
    push_long(m, r, 0x040A1Eu);                                    /* 0x040A18 jsr 0x029BD8 */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                        /* 0x040A1E */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                        /* 0x040A22 */
    if (rd32(m, a4 + 0x10u) <= 0x7F00u) {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);     /* 0x040A30 move.b */
        push_long(m, r, r->d[1]);                                  /* 0x040A32 movem.l d0-d1,-(a7) */
        push_long(m, r, r->d[0]);
        r->d[0] = rd32(m, a4 + 0x08u);                             /* 0x040A36 */
        r->d[1] = rd32(m, a4 + 0x0Cu);                             /* 0x040A3A */
        r->d[2] = rd32(m, a4 + 0x10u);                             /* 0x040A3E */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x040A42 */
        push_long(m, r, 0x040A4Cu);                                /* 0x040A46 jsr 0x02B310 */
        if (Gl_02B310(m, r) < 0) return -1;
        r->d[0] = rd32(m, r->a[7] + 0u);                           /* 0x040A4C movem.l (a7)+ */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu);     /* 0x040A50 move.b d7,d4 */
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0u;                        /* 0x040A52 move.w #0,d2 */
    push_long(m, r, 0x040A5Cu);                                    /* 0x040A56 jsr 0x03058A */
    if (Gl_03058A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu);                                 /* 0x040A5C */
    r->d[0] = r->d[0] & 0xFF00FF00u;                               /* 0x040A60 andi.l */
    wr8(m, a4 + 0xD0u, (r->d[0] == 0u) ? 0x00u : 0xFFu);           /* 0x040A66 sne.b */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);       /* 0x040A6A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);       /* 0x040A6E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((r->d[1] & 0xFFFFu) + 0x100u);            /* 0x040A72 addi.w */
    if ((r->d[1] & 0xFFFFu) > 0x200u) return -1;                   /* 0x040A76/7A -> 0x040D6A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + 0xD8u);             /* 0x040A7E addi.w */
    if ((r->d[0] & 0xFFFFu) > 0x1B0u) return -1;                   /* 0x040A82/86 -> 0x040D6A */
    r->a[7] += 4u;                                                 /* 0x040A8A rts */
    return 0;
}
