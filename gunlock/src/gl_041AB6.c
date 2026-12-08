/* ROM 0x041AB6: run the effect updater 0x041878, queue this object for
 * rendering (0x41BE8 descriptor via 0x2947A), and if all ten effect slots are
 * idle clear the object's mode word (A4). */
#include "gl_auto.h"

/* 0x009E4E: word table at 0x9EF6 indexed by the byte in D0, sign-extended */
static int h_9E4E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9EF6u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->a[7] += 4u;                                      /* 0x009E5C rts */
    return 0;
}

/* 0x009E5E: word table at 0x9F76 indexed by the byte in D0, sign-extended */
static int h_9E5E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9F76u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

/* ROM 0x041AE0: place effect slot A2 at A4+8/0xC +/- cos/sin of $38(A4). */
static int sGl_041AE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a2 = r->a[2];
    uint32_t sp = r->a[7];

    r->a[7] = sp - 20u;                                 /* 0x041AE0 movem.l d0-d1/d6-d7/a0 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    r->d[6] = (r->d[6] & 0xFFFF0000u) | 3u;             /* 0x041AE4 */
    if (rd8(m, a4 + 0x42u) == 1u) {                     /* 0x041AE8 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 1u;         /* 0x041B32 */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);
        push_long(m, r, 0x041B44u);                     /* 0x041B3E jsr 9E5E */
        h_9E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[6] & 63u));
        r->d[1] = r->d[0];
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[7] & 63u));
        r->d[0] += r->d[1];
        r->d[0] += rd32(m, a4 + 0x08u);
        wr32(m, a2 + 0x04u, r->d[0]);

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);
        push_long(m, r, 0x041B62u);                     /* 0x041B5C jsr 9E4E */
        h_9E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[6] & 63u));
        r->d[1] = r->d[0];
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[7] & 63u));
        r->d[0] += r->d[1];
        r->d[0] += rd32(m, a4 + 0x0Cu);
        wr32(m, a2 + 0x08u, r->d[0]);
    } else {
        if (rd8(m, a4 + 0x42u) == 2u)                   /* 0x041AF0 */
            r->d[6] = (r->d[6] & 0xFFFF0000u) | 2u;     /* 0x041AF8 */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);
        push_long(m, r, 0x041B0Au);                     /* 0x041B04 jsr 9E5E */
        h_9E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[6] & 63u));
        r->d[0] += rd32(m, a4 + 0x08u);
        wr32(m, a2 + 0x04u, r->d[0]);

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);
        push_long(m, r, 0x041B22u);                     /* 0x041B1C jsr 9E4E */
        h_9E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[6] & 63u));
        r->d[0] += rd32(m, a4 + 0x0Cu);
        wr32(m, a2 + 0x08u, r->d[0]);
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x041B72 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                  /* 0x041B76 rts */
    return 0;
}

static int sGl_041878(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2;
    uint16_t d0;
    uint8_t db;
    int i, found;

    if ((int8_t)rd8(m, a4 + 0x7Cu) < 0 || rd8(m, a4 + 0x7Cu) == 0u) { /* 0x041878/0x04187C/0x04187E */
        goto L418F2;
    }
    wr16(m, a4 + 0x7Cu, 0u);                            /* 0x041880 clr.w $7c(a4) */

    a2 = a4 + 0xA0u;                                    /* 0x041884 lea $a0(a4),a2 */
    d0 = 9u;                                            /* 0x041888 move.w #9,d0 */
    found = 0;
    for (i = 0; i < 10; i++) {                          /* 0x04188C..0x041894 dbra */
        if (rd16(m, a2) == 0u) { found = 1; break; }
        a2 += 0x14u;
        d0 = (uint16_t)(d0 - 1u);
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (found) {
        wr16(m, a2 + 0x02u, 6u);                        /* 0x04189A */
        wr16(m, a2 + 0x00u, 1u);                        /* 0x0418A0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x0418A4 move.b $38(a4),d0 */
        db = (uint8_t)((r->d[0] & 0xFFu) - rd8(m, a4 + 0x68u)); /* 0x0418A8 sub.b $68(a4),d0 */
        if ((int8_t)db < 0) db = (uint8_t)(-(int8_t)db); /* 0x0418AC/0x0418AE neg.b */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | db;
        if ((int8_t)db <= 2)                             /* 0x0418B0 cmpi.b #2 ; bgt */
            wr16(m, a4 + 0x78u, 0xFFFFu);               /* 0x0418B6 */
        if ((int16_t)rd16(m, a4 + 0x78u) < 0) {         /* 0x0418BC tst.w ; bpl */
            wr16(m, a2 + 0x02u, 0x000Au);               /* 0x0418C2 */
            wr16(m, a2 + 0x00u, 2u);                    /* 0x0418C8 */
        }
        r->a[2] = a2;
        push_long(m, r, 0x0418D0u);                     /* 0x0418CC jsr $41ae0(pc) */
        sGl_041AE0(m, r);
        r->d[0] = rd32(m, a4 + 0x18u);                  /* 0x0418D0 */
        r->d[1] = rd32(m, a4 + 0x1Cu);                  /* 0x0418D4 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);    /* 0x0418D8 asr.l #2 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 2);    /* 0x0418DA */
        if ((int16_t)rd16(m, a4 + 0x7Au) < 0) {         /* 0x0418DC tst.w $7a(a4) ; bpl */
            r->d[0] = (uint32_t)((int32_t)r->d[0] << 2); /* 0x0418E2 asl.l #2 */
            r->d[1] = (uint32_t)((int32_t)r->d[1] << 2); /* 0x0418E4 */
        }
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);        /* 0x0418E6 neg.l d0 */
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);        /* 0x0418E8 neg.l d1 */
        wr32(m, a2 + 0x0Cu, r->d[0]);                   /* 0x0418EA move.l d0,$c(a2) */
        wr32(m, a2 + 0x10u, r->d[1]);                   /* 0x0418EE */
    }

L418F2:
    a2 = a4 + 0xA0u;                                    /* 0x0418F2 */
    d0 = 9u;                                            /* 0x0418F6 move.w #9,d0 */
    for (i = 0; i < 10; i++) {                          /* 0x0418FA..0x041916 */
        if (rd16(m, a2) != 0u) {                        /* 0x0418FA tst.w (a2) ; beq */
            r->d[1] = rd32(m, a2 + 0x0Cu);              /* 0x0418FE */
            wr32(m, a2 + 0x04u, rd32(m, a2 + 0x04u) + r->d[1]); /* 0x041902 */
            r->d[1] = rd32(m, a2 + 0x10u);              /* 0x041906 */
            wr32(m, a2 + 0x08u, rd32(m, a2 + 0x08u) + r->d[1]); /* 0x04190A */
            {
                uint16_t t = (uint16_t)(rd16(m, a2 + 0x02u) - 1u); /* 0x04190E */
                wr16(m, a2 + 0x02u, t);
                if ((int16_t)t < 0)                 /* 0x041912 bpl */
                    wr16(m, a2 + 0x00u, 0u);        /* 0x041914 clr.w (a2) */
            }
        }
        a2 += 0x14u;                                    /* 0x041916 adda.w #$14,a2 */
        d0 = (uint16_t)(d0 - 1u);                       /* 0x04191A dbra */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    if ((int16_t)rd16(m, a4 + 0x7Cu) >= 0)              /* 0x04191E tst.w $7c(a4) ; bmi */
        wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) + 0x80u)); /* 0x041924 */
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x04192A rts */
    return 0;
}

int Gl_041AB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2;
    uint16_t d1 = 0u;
    int i;

    push_long(m, r, 0x041ABAu);                         /* 0x041AB6 jsr $41878(pc) */
    sGl_041878(m, r);

    r->a[0] = 0x00041BE8u;                              /* 0x041ABA lea $41be8(pc),a0 */
    push_long(m, r, 0x041AC4u);                         /* 0x041ABE jsr $2947a */
    Gl_02947A(m, r);

    a2 = a4 + 0xA0u;                                    /* 0x041AC4 lea $a0(a4),a2 */
    for (i = 0; i < 10; i++) {                          /* 0x041AC8..0x041AD4 dbra */
        d1 = (uint16_t)(d1 + rd16(m, a2));              /* 0x041ACE add.w (a2),d1 */
        a2 += 0x14u;                                    /* 0x041AD0 adda.w #$14,a2 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;        /* dbra d0 ends at -1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[2] = a2;
    if (d1 == 0u)                                       /* 0x041AD8 tst.w d1 ; bne */
        wr16(m, a4, 0u);                                /* 0x041ADC clr.w (a4) */
    r->a[7] += 4u;                                      /* 0x041ADE rts */
    return 0;
}
