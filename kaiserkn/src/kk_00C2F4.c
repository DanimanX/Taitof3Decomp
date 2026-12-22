/* ROM 0x00C2F4: send 11-bit EEPROM EWDS (write disable) command via 0x00C45A. */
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

int Kk_00C2F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d7w = 0x4000u;
    uint16_t d1w = 0x000Au;
    uint8_t ctrl;

    r->a[7] = sp - 12u;                                            /* 0x00C2F4 movem.l d0-d1/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);

    ctrl = (uint8_t)(rd8(m, a5 + 0x3148u) | 0x10u);                /* 0x00C2F8 bset.b #$4,$3148(a5) */
    wr8(m, a5 + 0x3148u, ctrl);
    wr8(m, 0x004A0013u, ctrl);                                     /* 0x00C2FE move.b $3148(a5),$4a0013.l */

    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;                       /* 0x00C306 move.w #$4000,d7 ; 0x00C30A bra.b $c2c8 */
    r->d[1] = 0x0000000Au;                                         /* 0x00C2C8 moveq #$a,d1 */

    for (;;) {
        d7w = (uint16_t)((d7w << 1) | (d7w >> 15));                /* 0x00C2CA rol.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d7w & 1u);            /* 0x00C2CC..0x00C2CE move.w d7,d0 ; andi.w #$1,d0 */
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

    r->d[0] = 0u;                                                  /* 0x00C2E8 moveq #$0,d0 */
    push_long(m, r, 0x0000C2EEu);                                  /* 0x00C2EA jsr $c45a(pc) */
    sKk_00C45A(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x00C2EE movem.l (a7)+,d0-d1/d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x00C2F2 rts */
    return 0;
}
