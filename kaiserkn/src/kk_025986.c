/* ROM 0x025986: round timer task; initializes round timer from table 0x02597E, counts down digits D6:D7 per frame via Kk_025A2A (yielding to 0x000A86), and loops on KO/timeout. */
#include "kk_auto.h"

int Kk_025986(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;

    switch (r->pc) {
    case 0x025986u:
        goto L_025986;
    case 0x0259FAu:
        goto L_0259FA;
    default:
        return -1;
    }

L_025986:
    r->d[0] = 0x15800011u;                                         /* 0x025986 move.l #$15800011, d0 */
    push_long(m, r, 0x00025990u);                                  /* 0x02598C jsr $27b4.w */
    if (Kk_0027B4(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)(rd16(m, a5 + 0x3160u) & 0x0003u);             /* 0x025990..0x025994 move.w $3160(a5), d0 ; andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 + 0x13AAu,                                          /* 0x025998 move.w $2597e(pc, d0.w*2), $13aa(a5) */
         rd16(m, 0x0002597Eu + (uint32_t)d0w * 2u));
    wr8(m, a5 + 0x40C2u, 0u);                                      /* 0x02599E sf.b $40c2(a5) */
    r->d[6] = 9u;                                                  /* 0x0259A2 moveq #$9, d6 */
    r->d[7] = 9u;                                                  /* 0x0259A4 moveq #$9, d7 */
    r->d[1] = 0u;                                                  /* 0x0259A6 moveq #$0, d1 */
    r->a[4] = 0u;                                                  /* 0x0259A8 movea.l #$0, a4 */

L_0259FA:
    /* 0x0259AE: check round active flags and update countdown */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x0259AE lea.l $31cc(a5), a0 */
    if ((int16_t)rd16(m, r->a[0] + 0x60u) < 0) {                   /* 0x0259B2..0x0259B6 (no capture reaches it yet, not counted) */
        wr8(m, a5 + 0x40C2u, 0xFFu);                               /* 0x0259FC st.b $40c2(a5) */
        goto L_025A0C;                                             /* 0x025A00 bra.b $25a0c */
    }
    r->a[0] = a5 + 0x33CCu;                                        /* 0x0259B8 lea.l $33cc(a5), a0 */
    if ((int16_t)rd16(m, r->a[0] + 0x60u) < 0) {                   /* 0x0259BC..0x0259C0 (no capture reaches it yet, not counted) */
        wr8(m, a5 + 0x40C2u, 0xFFu);                               /* 0x0259FC st.b $40c2(a5) */
        goto L_025A0C;                                             /* 0x025A00 bra.b $25a0c */
    }
    if (rd8(m, a5 + 0x139Au) != 0u) {                              /* 0x0259C2..0x0259C6 (no capture reaches it yet, not counted) */
        goto L_025A0C;
    }

    if (rd8(m, a5 + 0x13A2u) != 0u) {                              /* 0x0259C8..0x0259CC tst.b $13a2(a5) ; beq.b $259e6 */
        d1w = (uint16_t)((uint16_t)r->d[1] + 1u);                  /* 0x0259CE addq.w #$1, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d1w < (int16_t)rd16(m, a5 + 0x13AAu)) {       /* 0x0259D0..0x0259D4 cmp.w $13aa(a5), d1 ; blt.b $259f6 */
            goto L_0259F6;
        }
        r->d[1] = 0u;                                              /* 0x0259D6 moveq #$0, d1 */
        {
            uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - 1u);     /* 0x0259D8 subq.w #$1, d7 */
            r->d[7] = set_word(r->d[7], d7w);
            if ((d7w & 0x8000u) != 0u) {                           /* 0x0259DA bpl.b $259e6 (no capture reaches it yet, not counted) */
                if ((uint16_t)r->d[6] == 0u) {                     /* 0x0259DC..0x0259DE tst.w d6 ; beq.b $25a02 */
                    r->d[6] = 0u;                                  /* 0x025A02 moveq #$0, d6 */
                    r->d[7] = 0u;                                  /* 0x025A04 moveq #$0, d7 */
                    wr8(m, a5 + 0x139Au, 1u);                      /* 0x025A06 move.b #$1, $139a(a5) */
                    goto L_025A0C;
                }
                r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 1u)); /* 0x0259E0 subq.w #$1, d6 */
                r->d[7] = 9u;                                      /* 0x0259E2 moveq #$9, d7 */
                goto L_0259F6;                                     /* 0x0259E4 bra.b $259f6 */
            }
        }
    }

    if ((uint16_t)r->d[6] == 0u) {                                 /* 0x0259E6..0x0259E8 (no capture reaches it yet, not counted) */
        /* 0x0259EA jsr $96d0a.l */
        return -1;
    }

L_0259F6:
    push_long(m, r, 0x000259FAu);                                  /* 0x0259F6 jsr $25a2a(pc) */
    r->pc = 0x025A2Au;
    return Kk_025A2A(m, r);                                        /* yields to 0x000A86 */

L_025A0C:
    /* 0x025A0C (no capture reaches it yet, not counted) */
    d0w = (uint16_t)r->d[6];                                       /* 0x025A0C move.w d6, d0 */
    d1w = (uint16_t)r->d[7];                                       /* 0x025A0E move.w d7, d1 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)d0w * 10);              /* 0x025A10 muls.w #$a, d0 */
    d1w = (uint16_t)(d1w + (uint16_t)r->d[0]);                     /* 0x025A14 add.w d0, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 + 0x13AAu, d1w);                                    /* 0x025A16 move.w d1, $13aa(a5) */
    r->d[0] = 0x1580001Fu;                                         /* 0x025A1A move.l #$1580001f, d0 */
    push_long(m, r, 0x00025A24u);                                  /* 0x025A20 jsr $27b4.w */
    if (Kk_0027B4(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00025A28u);                                  /* 0x025A24 jsr $25a2a(pc) */
    r->pc = 0x025A2Au;
    return Kk_025A2A(m, r);                                        /* yields to 0x000A86 */
}
