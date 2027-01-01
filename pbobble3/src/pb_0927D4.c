/* ROM 0x0927D4: animate sprite task state (A4), draw sprite via Pb_002A70, spawn 0x092896 at frame 0x1F via Pb_08A49C, and loop or transition (A6). */
#include "pb_auto.h"

int Pb_0927D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4 + 0u);                  /* 0x0927D4 movem.l (a4), d0-d4/a0-a1 */
    uint32_t d1 = rd32(m, a4 + 4u);
    uint32_t d2 = rd32(m, a4 + 8u);
    uint32_t d3 = rd32(m, a4 + 12u);
    uint32_t d4 = rd32(m, a4 + 16u);
    uint32_t a0 = rd32(m, a4 + 20u);
    uint32_t a1 = rd32(m, a4 + 24u);
    uint16_t d4w, d5w, d7w;
    uint32_t d5, d6, d7;
    int rc;

    d4w = (uint16_t)((uint16_t)d4 + 1u);            /* 0x0927D8 addq.w #$1, d4 */
    d4 = set_word(d4, d4w);
    d5w = d4w;                                      /* 0x0927DA move.w d4, d5 */
    d5w >>= 2;                                      /* 0x0927DC lsr.w #$2, d5 */
    d7w = d5w;                                      /* 0x0927DE move.w d5, d7 */
    d7 = set_word(r->d[7], d7w);
    d5 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d5w * 4)); /* 0x0927E0 move.l (a0, d5.w * 4), d5 */
    if ((int32_t)d5 < 0) {                          /* 0x0927E4 bpl.w $927f0 */
        d4 = 0u;                                    /* 0x0927E8 moveq #$0, d4 */
        d5 = rd32(m, a0 + 0x24u);                   /* 0x0927EA move.l $24(a0), d5 */
        d7 = 9u;                                    /* 0x0927EE moveq #$9, d7 */
    }

    d6 = 0u;                                        /* 0x0927F0 moveq #$0, d6 */
    if ((int32_t)d2 >= 0) {                         /* 0x0927F2..0x0927F4 tst.l d2 ; bmi.w $927fa */
        d6 = 1u;                                    /* 0x0927F8 moveq #$1, d6 */
    }

    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x0927FA swap d0 */
    d1 = (d1 << 16) | (d1 >> 16);                   /* 0x0927FC swap d1 */
    push_long(m, r, d0);                            /* 0x0927FE movem.l d0, -(a7) */
    if ((int32_t)d2 < 0) {                          /* 0x092802..0x092804 tst.l d2 ; bpl.w $9280c */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2)))); /* 0x092808 add.w (a1, d7.w * 2), d0 */
    }

    push_word(m, r, (uint16_t)d6);                  /* 0x09280C move.w d6, -(a7) */
    push_word(m, r, 0x01ADu);                       /* 0x09280E move.w #$1ad, -(a7) */
    push_word(m, r, (uint16_t)d1);                  /* 0x092812 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)d0);                  /* 0x092814 move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x092816 move.w #$0, -(a7) */
    push_long(m, r, d5);                            /* 0x09281A move.l d5, -(a7) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00092822u);                   /* 0x09281C jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x0Eu;                               /* 0x092822 lea.l $e(a7), a7 */

    d0 = rd32(m, r->a[7]);                          /* 0x092826 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    d1 = (r->d[1] << 16) | (r->d[1] >> 16);         /* 0x09282A swap d1 */
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x09282C swap d0 */
    r->d[0] = d0;
    r->d[1] = d1;

    if (rd8(m, a5 + 0x3026u) != 0u) {               /* 0x09282E..0x092832 tst.b $3026(a5) ; bne.w $927a2 */
        wr32(m, a6, 0u);                            /* tail at 927a2: clr.l (a6) */
        r->a[7] += 4u;                              /* tail at 927a4: rts */
        return 0;
    }

    if ((uint16_t)r->d[4] == 0x001Fu) {             /* 0x092836..0x09283A cmpi.w #$1f, d4 ; bne.w $9284c */
        push_long(m, r, 0x00092896u);               /* 0x09283E move.l #$92896, -(a7) */
        push_long(m, r, 0x0009284Au);               /* 0x092844 jsr $8a49c.l */
        if ((rc = Pb_08A49C(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x09284A addq.w #$4, a7 */
    }

    if ((uint16_t)r->d[4] != 0u) {                  /* 0x09284C..0x09284E tst.w d4 ; bne.w $927c8 */
        wr32(m, a4 + 0u, r->d[0]);                  /* tail at 927c8: movem.l d0-d4/a0-a1, (a4) */
        wr32(m, a4 + 4u, r->d[1]);
        wr32(m, a4 + 8u, r->d[2]);
        wr32(m, a4 + 12u, r->d[3]);
        wr32(m, a4 + 16u, r->d[4]);
        wr32(m, a4 + 20u, r->a[0]);
        wr32(m, a4 + 24u, r->a[1]);
        wr32(m, a6, 0x000927D4u);                   /* tail at 927cc: move.l #$927d4, (a6) */
        r->a[7] += 4u;                              /* tail at 927d2: rts */
        return 0;
    }

    /* 0x092852 bra.w $9270e */
    r->d[4] = 0u;
    r->a[0] = 0x000927A6u;
    wr32(m, a4 + 0u, r->d[0]);
    wr32(m, a4 + 4u, r->d[1]);
    wr32(m, a4 + 8u, r->d[2]);
    wr32(m, a4 + 12u, r->d[3]);
    wr32(m, a4 + 16u, r->d[4]);
    wr32(m, a4 + 20u, r->a[0]);
    wr32(m, a6, 0x00092720u);
    r->a[7] += 4u;
    return 0;
}
