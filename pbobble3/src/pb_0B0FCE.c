/* ROM 0x0B0FCE: spawn or clear the top bubble row from level table data via Pb_0A7BDC and RNG 0x000F1E. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped word in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;              /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

int Pb_0B0FCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a4 = r->a[4];
    uint32_t a1, a2;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;                              /* 0x0B0FCE movem.l a1-a2, -(a7) */
    wr32(m, save_sp + 0u, r->a[1]);
    wr32(m, save_sp + 4u, r->a[2]);

    d0 = (uint32_t)rd8(m, 0x0041F829u);             /* 0x0B0FD2..0x0B0FD4 moveq #$0, d0 ; move.b $41f829.l, d0 */
    d0w = (uint16_t)(d0 - 6u);                      /* 0x0B0FDA subi.w #$6, d0 */
    d0 = set_word(d0, d0w);

    if (d0w < rd16(m, 0x0041F7E0u)) {               /* 0x0B0FDE..0x0B0FE4 cmp.w $41f7e0.l, d0 ; bcc.w $b1050 */
        a2 = a4;                                    /* 0x0B0FE8 movea.l a4, a2 */
        d1 = (uint32_t)rd8(m, 0x0041F828u);         /* 0x0B0FEA..0x0B0FEC */
        push_long(m, r, d1);                        /* 0x0B0FF2 movem.l d1, -(a7) */
        d1w = (uint16_t)(d1 << 4);                  /* 0x0B0FF6 lsl.w #$4, d1 */
        d1 = set_word(d1, d1w);
        a2 += d1;                                   /* 0x0B0FF8 adda.l d1, a2 */
        d1 = rd32(m, r->a[7]);                      /* 0x0B0FFA movem.l (a7)+, d1 */
        r->a[7] += 4u;
        d1w = (uint16_t)(d1 - 1u);                  /* 0x0B0FFE subi.w #$1, d1 */
        for (;;) {
            wr8(m, a2 + 2u, 0u);                    /* 0x0B1002 move.b #$0, $2(a2) */
            wr8(m, a2, 0u);                         /* 0x0B1008 clr.b (a2) */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B100A clr.b $1(a2) */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B100E clr.b $6(a2) */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B1012 clr.b $7(a2) */
            a2 += 0x10u;                            /* 0x0B1016 adda.l #$10, a2 */
            if (d1w-- == 0u) break;                 /* 0x0B101C dbra d1, $b1002 */
        }

        a2 = a4;                                    /* 0x0B1020 movea.l a4, a2 */
        d1 = (uint32_t)rd8(m, 0x0041F828u);         /* 0x0B1022..0x0B1024 */
        d1w = (uint16_t)(d1 - 1u);                  /* 0x0B102A subi.w #$1, d1 */
        for (;;) {
            wr8(m, a2 + 2u, 0u);                    /* 0x0B102E move.b #$0, $2(a2) */
            wr8(m, a2, 0u);                         /* 0x0B1034 clr.b (a2) */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B1036 clr.b $1(a2) */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B103A clr.b $6(a2) */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B103E clr.b $7(a2) */
            a2 += 0x10u;                            /* 0x0B1042 adda.l #$10, a2 */
            if (d1w-- == 0u) break;                 /* 0x0B1048 dbra d1, $b102e */
        }
        d1 = set_word(d1, d1w);
    } else {
        r->d[0] = d0;
        push_long(m, r, 0x000B1056u);               /* 0x0B1050 jsr $a7bdc.l */
        if ((rc = Pb_0A7BDC(m, r)) < 0) return rc;
        a1 = r->a[1];

        d0w = rd16(m, 0x0041F77Eu);                 /* 0x0B1056 move.w $41f77e.l, d0 */
        a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0B105C movea.l (a1, d0.w * 4), a1 */
        d0w = rd16(m, 0x0041F780u);                 /* 0x0B1060 move.w $41f780.l, d0 */
        a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0B1066 movea.l (a1, d0.w * 4), a1 */
        a1 += 2u;                                   /* 0x0B106A adda.l #$2, a1 */
        d0w = rd16(m, 0x0041F7DEu);                 /* 0x0B1070 move.w $41f7de.l, d0 */
        a1 += (uint32_t)(int32_t)(int16_t)d0w;      /* 0x0B1076 adda.w d0, a1 */
        d0 = set_word(d0, d0w);

        a2 = a4;                                    /* 0x0B1078 movea.l a4, a2 */
        d1 = (uint32_t)rd8(m, 0x0041F828u);         /* 0x0B107A..0x0B107C */
        push_long(m, r, d1);                        /* 0x0B1082 movem.l d1, -(a7) */
        d1w = (uint16_t)(d1 << 4);                  /* 0x0B1086 lsl.w #$4, d1 */
        d1 = set_word(d1, d1w);
        a2 += d1;                                   /* 0x0B1088 adda.l d1, a2 */
        d1 = rd32(m, r->a[7]);                      /* 0x0B108A movem.l (a7)+, d1 */
        r->a[7] += 4u;
        d1w = (uint16_t)(d1 - 1u);                  /* 0x0B108E subi.w #$1, d1 */

        for (;;) {
            uint8_t d0b = rd8(m, a1);               /* 0x0B1092 move.b (a1)+, d0 */
            a1 += 1u;
            d0 = (d0 & 0xFFFFFF00u) | d0b;
            if (d0b == 0x10u) {                     /* 0x0B1094..0x0B1098 cmpi.b #$10, d0 ; bne.b $b10bc */
                r->d[0] = d0;
                push_long(m, r, 0x000B10A0u);       /* 0x0B109A jsr $f1e.l */
                if ((rc = sub_000F1E(m, r)) < 0) return rc;
                d0 = r->d[0];
                d0b = (uint8_t)((d0 & 0x07u) + 1u); /* 0x0B10A0..0x0B10A4 andi.b #$7, d0 ; addi.b #$1, d0 */
                if (rd16(m, 0x0041F76Cu) != 1u && d0b == 8u) { /* 0x0B10A8..0x0B10B6 */
                    d0b = 3u;                       /* 0x0B10B8 move.b #$3, d0 */
                }
                d0 = (d0 & 0xFFFFFF00u) | d0b;
            }
            wr8(m, a2 + 2u, d0b);                   /* 0x0B10BC move.b d0, $2(a2) */
            if (d0b == 0u || d0b == 0xFFu) {        /* 0x0B10C0..0x0B10CE */
                wr8(m, a2, 0u);                     /* 0x0B10D0 clr.b (a2) */
            } else {
                wr8(m, a2, 0x80u);                  /* 0x0B10D4 move.b #$80, (a2) */
            }
            wr8(m, a2 + 1u, 0u);                    /* 0x0B10D8 clr.b $1(a2) */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B10DC clr.b $6(a2) */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B10E0 clr.b $7(a2) */
            a2 += 0x10u;                            /* 0x0B10E4 adda.l #$10, a2 */
            if (d1w-- == 0u) break;                 /* 0x0B10EA dbra d1, $b1092 */
        }
        d1 = set_word(d1, d1w);

        d1 = (uint32_t)rd8(m, 0x0041F828u);         /* 0x0B10EE..0x0B10F0 */
        d0w = rd16(m, 0x0041F7DEu);                 /* 0x0B10F6 move.w $41f7de.l, d0 */
        d0w = (uint16_t)(d0w - (uint16_t)d1);       /* 0x0B10FC sub.w d1, d0 */
        wr16(m, 0x0041F7DEu, d0w);                  /* 0x0B10FE move.w d0, $41f7de.l */
    }

    wr16(m, 0x0041F7E0u, (uint16_t)(rd16(m, 0x0041F7E0u) + 1u)); /* 0x0B1104 addi.w #$1, $41f7e0.l */
    d0 = (uint32_t)rd8(m, 0x0041F829u);             /* 0x0B110C..0x0B110E */
    d0w = (uint16_t)(d0 - 6u);                      /* 0x0B1114 subi.w #$6, d0 */
    d0 = set_word(d0, d0w);

    if (d0w <= rd16(m, 0x0041F7E0u)) {              /* 0x0B1118..0x0B1122 cmp.w $41f7e0.l, d0 ; bcs.w $b1126 ; bne.w $b1152 */
        a2 = a4;                                    /* 0x0B1126 movea.l a4, a2 */
        d1 = (uint32_t)rd8(m, 0x0041F828u);         /* 0x0B1128..0x0B112A */
        d1w = (uint16_t)(d1 - 1u);                  /* 0x0B1130 subi.w #$1, d1 */
        for (;;) {
            wr8(m, a2 + 2u, 0u);                    /* 0x0B1134 move.b #$0, $2(a2) */
            wr8(m, a2, 0u);                         /* 0x0B113A clr.b (a2) */
            wr8(m, a2 + 1u, 0u);                    /* 0x0B113C clr.b $1(a2) */
            wr8(m, a2 + 6u, 0u);                    /* 0x0B1140 clr.b $6(a2) */
            wr8(m, a2 + 7u, 0u);                    /* 0x0B1144 clr.b $7(a2) */
            a2 += 0x10u;                            /* 0x0B1148 adda.l #$10, a2 */
            if (d1w-- == 0u) break;                 /* 0x0B114E dbra d1, $b1134 */
        }
        d1 = set_word(d1, d1w);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = rd32(m, save_sp + 0u);                /* 0x0B1152 movem.l (a7)+, a1-a2 */
    r->a[2] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x0B1156 rts */
    return 0;
}
