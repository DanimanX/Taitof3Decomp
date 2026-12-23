/* ROM 0x00C260: send 11-bit EEPROM ERAL (erase all) command via 0x00C45A and wait via 0x00C3EE. */
#include "kk_auto.h"

/* ROM 0x00C4B6: touch watchdog (0x4A0000) and spin briefly. */
static void sKk_00C4B6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x00C4B6 move.l d0,-(a7) */
    f3_eeprom_advance(m->eeprom, 1000u);
    /* 0x00C4B8 move.w d0,$4a0000.l (watchdog poke, unmapped in harness) */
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
        ctrl &= (uint8_t)~0x04u;                                   /* 0x00C462 bclr.b #$2,$3148(a5) */
    } else {
        ctrl |= 0x04u;                                             /* 0x00C472 bset.b #$2,$3148(a5) */
    }
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C468/0x00C478 move.b $3148(a5),$4a0013.l */

    ctrl |= 0x08u;                                                 /* 0x00C482 bset.b #$3,$3148(a5) */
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
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x00C432..0x00C434 */
        /* 0x00C436 (not run in this copy, not counted here: validated in another file) */
        wr8(m, a5 + 0x3149u, 0xFFu);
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

int Kk_00C260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d7w = 0x4800u;
    uint16_t d1w = 0x000Au;
    uint8_t ctrl;

    r->a[7] = sp - 12u;                                            /* 0x00C260 movem.l d0-d1/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) | 0x10u);                /* 0x00C264 bset.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C26A move.b $3148(a5),$4a0013.l */

    r->d[7] = set_word(r->d[7], d7w);                              /* 0x00C272 move.w #$4800,d7 */
    r->d[1] = d1w;                                                 /* 0x00C276 moveq #$a,d1 */
    for (;;) {
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));                /* 0x00C278 rol.w #$1,d7 */
        r->d[7] = set_word(r->d[7], d7w);
        r->d[0] = set_word(r->d[0], (uint16_t)(d7w & 1u));         /* 0x00C27A..0x00C27C move.w d7,d0 ; andi.w #$1,d0 */
        push_long(m, r, 0x0000C284u);                              /* 0x00C280 jsr $c45a(pc) */
        sKk_00C45A(m, r);
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00C284 dbra d1,$c278 */
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    push_long(m, r, 0x0000C28Cu);                                  /* 0x00C288 jsr $c3ee(pc) */
    sKk_00C3EE(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x00C28C movem.l (a7)+,d0-d1/d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x00C290 rts */
    return 0;
}
