/* ROM 0x00C0FE: read all 64 16-bit EEPROM words into A5+0x314C via 0x00C30C. */
#include "kk_auto.h"

/* ROM 0x00C4B6: touch watchdog (0x4A0000) and spin briefly. */
static int sKk_00C4B6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    push_long(m, r, r->d[0]);                                      /* 0x00C4B6 move.l d0,-(a7) */
    /* 0x00C4B8 move.w d0,$4a0000.l (watchdog poke, unmapped in harness) */
    /* 0x00C4BE..0x00C4C0 moveq #1,d0 ; dbra d0,$c4c0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x00C4C4 move.l (a7)+,d0 */
    r->a[7] += 4u;                                                 /* 0x00C4C6 rts */
    return 0;
}

/* ROM 0x00C45A: clock one bit (D0.w != 0) out on EEPROM DI/CLK (0x4A0013 via A5+0x3148) and sample DO (0x4A0001) into D0. */
static int sKk_00C45A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t ctrl = rd8(m, a5 + 0x3148u);

    push_long(m, r, r->d[1]);                                      /* 0x00C45A movem.l d1,-(a7) */
    if ((uint16_t)(r->d[0] & 0xFFFFu) == 0u) {                     /* 0x00C45E tst.w d0 ; 0x00C460 bne.b $c472 */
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

    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x00C4B0 movem.l (a7)+,d1 */
    r->a[7] += 4u;                                                 /* 0x00C4B4 rts */
    return 0;
}

/* ROM 0x00C30C: read 16-bit EEPROM word at address D0.w (0..63) and return it in D0.w. */
static int sKk_00C30C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w, d1w;
    uint8_t ctrl;

    push_long(m, r, r->d[7]);                                      /* 0x00C30C movem.l d1/d7,-(a7) */
    push_long(m, r, r->d[1]);

    d7w = (uint16_t)(r->d[0] & 0x003Fu);                           /* 0x00C310..0x00C312 move.w d0,d7 ; andi.w #$3f,d7 */
    d7w = (uint16_t)((d7w >> 6) | (d7w << 10));                    /* 0x00C316 ror.w #$6,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) | 0x10u);                /* 0x00C318 bset.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C31E move.b $3148(a5),$4a0013.l */

    r->d[0] = 0u;                                                  /* 0x00C326..0x00C328 */
    push_long(m, r, 0x0000C32Cu); sKk_00C45A(m, r);
    r->d[0] = 1u;                                                  /* 0x00C32C..0x00C32E start bit */
    push_long(m, r, 0x0000C332u); sKk_00C45A(m, r);
    r->d[0] = 1u;                                                  /* 0x00C332..0x00C334 READ opcode bit 1 */
    push_long(m, r, 0x0000C338u); sKk_00C45A(m, r);
    r->d[0] = 0u;                                                  /* 0x00C338..0x00C33A READ opcode bit 0 */
    push_long(m, r, 0x0000C33Cu); sKk_00C45A(m, r);

    d1w = 5u;                                                      /* 0x00C33E moveq #$5,d1 */
    r->d[1] = d1w;
    for (;;) {
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));                /* 0x00C340 rol.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d7w & 1u);            /* 0x00C342..0x00C344 move.w d7,d0 ; andi.w #$1,d0 */
        push_long(m, r, 0x0000C34Cu);                              /* 0x00C348 jsr $c45a(pc) */
        sKk_00C45A(m, r);
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00C34C dbra d1,$c340 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    d1w = 0x000Fu;                                                 /* 0x00C350 moveq #$f,d1 */
    r->d[1] = d1w;
    d7w = 0u;                                                      /* 0x00C352 moveq #$0,d7 */
    r->d[7] = 0u;
    for (;;) {
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));                /* 0x00C354 rol.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = 0u;                                              /* 0x00C356 moveq #$0,d0 */
        push_long(m, r, 0x0000C35Cu);                              /* 0x00C358 jsr $c45a(pc) */
        sKk_00C45A(m, r);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 1u);        /* 0x00C35C andi.w #$1,d0 */
        d7w |= (uint16_t)(r->d[0] & 0xFFFFu);                      /* 0x00C360 or.w d0,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00C362 dbra d1,$c354 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 0u;                                                  /* 0x00C366..0x00C368 */
    push_long(m, r, 0x0000C36Cu); sKk_00C45A(m, r);

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) & ~0x10u);               /* 0x00C36C bclr.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C372 move.b $3148(a5),$4a0013.l */

    r->d[0] = 0u;                                                  /* 0x00C37A..0x00C37C */
    push_long(m, r, 0x0000C380u); sKk_00C45A(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d7w;                       /* 0x00C380 move.w d7,d0 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x00C382 movem.l (a7)+,d1/d7 */
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x00C386 rts */
    return 0;
}

int Kk_00C0FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x314Cu;                               /* 0x00C100 lea.l $314c(a5),a0 */
    uint16_t d7w = 0u;                                             /* 0x00C0FE moveq #$0,d7 */

    r->d[7] = 0u;
    do {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d7w;                   /* 0x00C104 move.w d7,d0 */
        push_long(m, r, 0x0000C10Au);                              /* 0x00C106 jsr $c30c(pc) */
        sKk_00C30C(m, r);
        wr16(m, a0, (uint16_t)(r->d[0] & 0xFFFFu));                /* 0x00C10A move.w d0,(a0)+ */
        a0 += 2u;
        d7w = (uint16_t)(d7w + 1u);                                /* 0x00C10C addq.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    } while (d7w < 0x0040u);                                       /* 0x00C10E..0x00C112 cmpi.w #$40,d7 ; bcs.b $c104 */

    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x00C114 rts */
    return 0;
}
