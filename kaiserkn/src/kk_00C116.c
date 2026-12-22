/* ROM 0x00C116: recompute EEPROM checksum at A5+0x316A, write 16 words from A5+0x314C to EEPROM, and display progress hex digits. */
#include "kk_auto.h"

/* ROM 0x00C4B6: touch watchdog (0x4A0000) and spin briefly. */
static void sKk_00C4B6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x00C4B6 move.l d0,-(a7) */
    f3_eeprom_advance(m->eeprom, 1000u);
    /* 0x00C4B8 move.w d0,$4a0000.l */
    /* 0x00C4BE..0x00C4C0 moveq #1,d0 ; dbra d0,$c4c0 */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00C4C4 move.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x00C4C6 rts */
}

/* ROM 0x00C45A: clock one bit (D0.w != 0) out on EEPROM DI/CLK (0x4A0013 via A5+0x3148) and sample DO (0x4A0001) into D0. */
static void sKk_00C45A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t ctrl = rd8(m, a5 + 0x3148u);

    push_long(m, r, r->d[1]);                                      /* 0x00C45A movem.l d1,-(a7) */
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x00C45E tst.w d0 ; bne.b $c472 */
        ctrl &= (uint8_t)~0x04u;                                   /* 0x00C462 bclr.b #$2,$3148(a5) ; 0x00C470 bra.b $c480 */
    } else {
        ctrl |= 0x04u;                                             /* 0x00C472 bset.b #$2,$3148(a5) */
    }
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C468/0x00C478 move.b $3148(a5),$4a0013.l */

    ctrl |= 0x08u;                                                 /* 0x00C480 nop ; 0x00C482 bset.b #$3,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C488 move.b $3148(a5),$4a0013.l */
    push_long(m, r, 0x0000C492u);                                  /* 0x00C490 bsr.b $c4b6 */
    sKk_00C4B6(m, r);

    r->d[0] = (rd8(m, 0x004A0001u) & 0x01u) ? 1u : 0u;             /* 0x00C492..0x00C49E btst.b #0,$4a0001.l */

    ctrl &= (uint8_t)~0x08u;                                       /* 0x00C4A0 bclr.b #$3,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C4A6 move.b $3148(a5),$4a0013.l */
    push_long(m, r, 0x0000C4B0u);                                  /* 0x00C4AE bsr.b $c4b6 */
    sKk_00C4B6(m, r);

    r->d[1] = rd32(m, r->a[7]);                                    /* 0x00C4B0 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x00C4B4 rts */
}

/* ROM 0x00C3EE: wait for EEPROM ready after erase/write and record failure flag at A5+0x3149. */
static void sKk_00C3EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t ctrl;
    uint16_t d1w;

    if (r->pc == 0x00C432u) goto L_00C432;                         /* entered after the last poll (D0 = 0: the EEPROM never got ready) */

    r->a[7] -= 8u;                                                 /* 0x00C3EE movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a5 + 0x3149u, 0u);                                      /* 0x00C3F2 sf.b $3149(a5) */
    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) & ~0x10u);               /* 0x00C3F6 bclr.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C3FC move.b $3148(a5),$4a0013.l */

    r->d[0] = 0u;                                                  /* 0x00C404..0x00C406 */
    push_long(m, r, 0x0000C40Au); sKk_00C45A(m, r);
    r->d[0] = 0u;                                                  /* 0x00C40A..0x00C40C */
    push_long(m, r, 0x0000C410u); sKk_00C45A(m, r);

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) | 0x10u);                /* 0x00C410 bset.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C416 move.b $3148(a5),$4a0013.l */

    d1w = 0x0EA6u;                                                 /* 0x00C41E move.w #$ea6,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    for (;;) {
        r->d[0] = 0u;                                              /* 0x00C422 moveq #$0,d0 */
        push_long(m, r, 0x0000C428u);                              /* 0x00C424 jsr $c45a(pc) */
        sKk_00C45A(m, r);
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00C428 dbra d1,$c422 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 0u;                                                  /* 0x00C42C..0x00C42E */
    push_long(m, r, 0x0000C432u); sKk_00C45A(m, r);
L_00C432:
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x00C432..0x00C434 */
        wr8(m, a5 + 0x3149u, 0xFFu);                               /* 0x00C436 st.b $3149(a5) */
    }

    r->d[0] = 0u;                                                  /* 0x00C43A..0x00C43C */
    push_long(m, r, 0x0000C440u); sKk_00C45A(m, r);

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) & ~0x10u);               /* 0x00C440 bclr.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C446 move.b $3148(a5),$4a0013.l */

    r->d[0] = 0u;                                                  /* 0x00C44E..0x00C450 */
    push_long(m, r, 0x0000C454u); sKk_00C45A(m, r);

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00C454 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                 /* 0x00C458 rts */
}

/* ROM 0x00C2B2: send 11-bit EEPROM EWEN (write enable) command. */
static void sKk_00C2B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t ctrl;
    uint16_t d7w = 0x4C00u;
    uint16_t d1w = 0x000Au;

    r->a[7] -= 12u;                                                /* 0x00C2B2 movem.l d0-d1/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) | 0x10u);                /* 0x00C2B6 bset.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C2BC move.b $3148(a5),$4a0013.l */

    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;                       /* 0x00C2C4 move.w #$4c00,d7 */
    r->d[1] = d1w;                                                 /* 0x00C2C8 moveq #$a,d1 */
    for (;;) {
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));                /* 0x00C2CA rol.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d7w & 1u);            /* 0x00C2CC..0x00C2CE */
        push_long(m, r, 0x0000C2D6u);                              /* 0x00C2D2 jsr $c45a(pc) */
        sKk_00C45A(m, r);
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00C2D6 dbra d1,$c2ca */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) & ~0x10u);               /* 0x00C2DA bclr.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C2E0 move.b $3148(a5),$4a0013.l */

    r->d[0] = 0u;                                                  /* 0x00C2E8..0x00C2EA */
    push_long(m, r, 0x0000C2EEu);
    sKk_00C45A(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x00C2EE movem.l (a7)+,d0-d1/d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                                 /* 0x00C2F2 rts */
}

/* ROM 0x00C292: send 11-bit EEPROM ERASE command for address D0.w and wait via 0x00C3EE. */
static void sKk_00C292(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t ctrl;
    uint16_t d7w;
    uint16_t d1w = 0x000Au;

    r->a[7] -= 12u;                                                /* 0x00C292 movem.l d0-d1/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) | 0x10u);                /* 0x00C296 bset.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C29C move.b $3148(a5),$4a0013.l */

    d7w = (uint16_t)(r->d[0] & 0x003Fu);                           /* 0x00C2A4..0x00C2A6 */
    d7w = (uint16_t)((d7w << 6) | (d7w >> 10));                    /* 0x00C2AA rol.w #$6,d7 */
    d7w |= 0x7000u;                                                /* 0x00C2AC ori.w #$7000,d7 ; 0x00C2B0 bra.b $c276 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;

    r->d[1] = d1w;                                                 /* 0x00C276 moveq #$a,d1 */
    for (;;) {
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));                /* 0x00C278 rol.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d7w & 1u);            /* 0x00C27A..0x00C27C */
        push_long(m, r, 0x0000C284u);                              /* 0x00C280 jsr $c45a(pc) */
        sKk_00C45A(m, r);
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00C284 dbra d1,$c278 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    push_long(m, r, 0x0000C28Cu);                                  /* 0x00C288 jsr $c3ee(pc) */
    sKk_00C3EE(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x00C28C movem.l (a7)+,d0-d1/d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                                 /* 0x00C290 rts */
}

/* ROM 0x00C388: erase and write 16-bit word D1.w to EEPROM address D0.w. */
static void sKk_00C388(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t ctrl;
    uint16_t d7w, d6w, d1w;

    push_long(m, r, 0x0000C38Cu);                                  /* 0x00C388 jsr $c292(pc) */
    sKk_00C292(m, r);

    r->a[7] -= 16u;                                                /* 0x00C38C movem.l d0-d1/d6-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);

    d7w = (uint16_t)(r->d[0] & 0x003Fu);                           /* 0x00C390..0x00C392 */
    d7w = (uint16_t)((d7w >> 6) | (d7w << 10));                    /* 0x00C396 ror.w #$6,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    d6w = (uint16_t)r->d[1];                                       /* 0x00C398 move.w d1,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) | 0x10u);                /* 0x00C39A bset.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C3A0 move.b $3148(a5),$4a0013.l */

    r->d[0] = 0u; push_long(m, r, 0x0000C3AEu); sKk_00C45A(m, r);  /* 0x00C3A8..0x00C3AA */
    r->d[0] = 1u; push_long(m, r, 0x0000C3B4u); sKk_00C45A(m, r);  /* 0x00C3AE..0x00C3B0 start bit */
    r->d[0] = 0u; push_long(m, r, 0x0000C3BAu); sKk_00C45A(m, r);  /* 0x00C3B4..0x00C3B6 WRITE bit 1 */
    r->d[0] = 1u; push_long(m, r, 0x0000C3C0u); sKk_00C45A(m, r);  /* 0x00C3BA..0x00C3BC WRITE bit 0 */

    d1w = 5u;                                                      /* 0x00C3C0 moveq #$5,d1 */
    r->d[1] = d1w;
    for (;;) {
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));                /* 0x00C3C2 rol.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d7w & 1u);            /* 0x00C3C4..0x00C3C6 */
        push_long(m, r, 0x0000C3CEu);                              /* 0x00C3CA jsr $c45a(pc) */
        sKk_00C45A(m, r);
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00C3CE dbra d1,$c3c2 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    d1w = 0x000Fu;                                                 /* 0x00C3D2 moveq #$f,d1 */
    r->d[1] = d1w;
    for (;;) {
        d6w = (uint16_t)((d6w << 1) | (d6w >> 15));                /* 0x00C3D4 rol.w #$1,d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d6w & 1u);            /* 0x00C3D6..0x00C3D8 */
        push_long(m, r, 0x0000C3E0u);                              /* 0x00C3DC jsr $c45a(pc) */
        sKk_00C45A(m, r);
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00C3E0 dbra d1,$c3d4 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    push_long(m, r, 0x0000C3E8u);                                  /* 0x00C3E4 jsr $c3ee(pc) */
    sKk_00C3EE(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x00C3E8 movem.l (a7)+,d0-d1/d6-d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                                 /* 0x00C3EC rts */
}

/* ROM 0x002362: write 2 ASCII hex digits of D0.b (with high byte of D6.w) backwards to -(A0). */
static void sKk_002362(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d5w = 1u;
    uint32_t d4 = r->d[0];
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];

    r->a[7] -= 8u;                                                 /* 0x002362 movem.l d4-d5,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);

    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(((d4 & 0xFFFFu) << 8) | ((d4 & 0xFFFFu) >> 8)); /* 0x00236C rol.w #$8,d4 */
    for (;;) {
        uint16_t d4w = (uint16_t)d4;
        uint8_t ch;
        d4w = (uint16_t)((d4w << 4) | (d4w >> 12));                /* 0x00237A rol.w #$4,d4 */
        d4 = (d4 & 0xFFFF0000u) | d4w;
        ch = (uint8_t)((d4w & 0x0Fu) + 0x30u);                     /* 0x00237C..0x002382 */
        if (ch >= 0x3Au) {                                         /* 0x002386..0x00238C */
            ch = (uint8_t)(ch + 7u);
        }
        d6 = (d6 & 0xFFFFFF00u) | ch;
        a0 -= 2u;                                                  /* 0x00238E move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
        d5w = (uint16_t)(d5w - 1u);                                /* 0x002390 dbra d5,$237a */
        if (d5w == 0xFFFFu) {
            break;
        }
    }

    r->d[6] = d6;
    r->a[0] = a0;
    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002394 movem.l (a7)+,d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                 /* 0x002398 rts */
}

/* ROM 0x00C158: sum 16 words from A5+0x314C into D6.w. */
static void sKk_00C158(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x314Cu;                               /* 0x00C15C lea.l $314c(a5),a0 */
    uint16_t d6w = 0u;
    uint16_t d7w = 0x000Fu;

    for (;;) {
        d6w = (uint16_t)(d6w + rd16(m, a0));                       /* 0x00C160 add.w (a0)+,d6 */
        a0 += 2u;
        d7w = (uint16_t)(d7w - 1u);                                /* 0x00C162 dbra d7,$c160 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    r->d[6] = (uint32_t)d6w;
    r->d[7] = (uint32_t)d7w;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x00C166 rts */
}

/* ROM 0x00C168: compute negated 15-word checksum at A5+0x316A. */
static void sKk_00C168(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6w;

    push_long(m, r, 0x0000C16Cu);                                  /* 0x00C168 jsr $c158(pc) */
    sKk_00C158(m, r);
    r->a[0] -= 2u;                                                 /* 0x00C16C sub.w -(a0),d6 */
    d6w = (uint16_t)((uint16_t)r->d[6] - rd16(m, r->a[0]));
    d6w = (uint16_t)(-(int16_t)d6w);                               /* 0x00C16E neg.w d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    wr16(m, r->a[5] + 0x316Au, d6w);                               /* 0x00C170 move.w d6,$316a(a5) */
    r->a[7] += 4u;                                                 /* 0x00C174 rts */
}

/* ROM 0x00C130: write D6+1 words from (A0)+ to EEPROM starting at index D7.w and draw counter hex at 0x61C39A. */
static void sKk_00C130(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint16_t d7w = (uint16_t)r->d[7];
        uint16_t d1w = rd16(m, r->a[0]);
        uint16_t d6w;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d7w;                   /* 0x00C130 move.w d7,d0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(d7w + 1u);  /* 0x00C132 addq.w #$1,d7 */
        r->a[0] += 2u;                                             /* 0x00C134 move.w (a0)+,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

        push_long(m, r, 0x0000C13Au);                              /* 0x00C136 jsr $c388(pc) */
        sKk_00C388(m, r);

        r->a[7] -= 12u;                                            /* 0x00C13A movem.l d6/a0-a1,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[6]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        wr32(m, r->a[7] + 8u, r->a[1]);

        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[6];     /* 0x00C13E move.w d6,d0 */
        r->a[0] = 0x0061C39Au;                                     /* 0x00C140 lea.l $61c39a.l,a0 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8300u;               /* 0x00C146 move.w #$8300,d6 */
        push_long(m, r, 0x0000C14Eu);                              /* 0x00C14A jsr $2362.w */
        sKk_002362(m, r);

        r->d[6] = rd32(m, r->a[7] + 0u);                           /* 0x00C14E movem.l (a7)+,d6/a0-a1 */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;

        d6w = (uint16_t)((uint16_t)r->d[6] - 1u);                  /* 0x00C152 dbra d6,$c130 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
        if (d6w == 0xFFFFu) {
            break;
        }
    }
    r->a[7] += 4u;                                                 /* 0x00C156 rts */
}

int Kk_00C116(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00C432u) {                                      /* the end of 0x00C3EE alone (time-out case) */
        uint32_t back = rd32(m, r->a[7] + 8u);
        sKk_00C3EE(m, r);
        r->pc = back;
        return 0;
    }
    push_long(m, r, 0x0000C11Au);                                  /* 0x00C116 jsr $c168(pc) */
    sKk_00C168(m, r);

    push_long(m, r, 0x0000C11Eu);                                  /* 0x00C11A jsr $c2b2(pc) */
    sKk_00C2B2(m, r);

    r->a[0] = r->a[5] + 0x314Cu;                                   /* 0x00C11E lea.l $314c(a5),a0 */
    r->d[7] = 0u;                                                  /* 0x00C122 moveq #$0,d7 */
    r->d[6] = 0x0Fu;                                               /* 0x00C124 moveq #$f,d6 */
    push_long(m, r, 0x0000C12Au);                                  /* 0x00C126 jsr $c130(pc) */
    sKk_00C130(m, r);

    push_long(m, r, 0x0000C12Eu);                                  /* 0x00C12A jsr $c2f4(pc) */
    if (Kk_00C2F4(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x00C12E rts */
    return 0;
}
