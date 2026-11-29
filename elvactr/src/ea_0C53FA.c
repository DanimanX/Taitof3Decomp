/* ROM 0x0C53FA: reset both "player" record blocks at A5-0x842 and A5+0x9A
 * (mode word A5-0x7F4 = 2, A5+0xE8 = 2) and clear the second one's fields:
 *
 *   0C53FA  move.w #$2,-$7f4(a5) ; 0C5400 move.w #$2,$e8(a5)
 *   0C5406  lea.l -$842(a5),a4 ; 0C540A bsr.w $c5446
 *   0C540E  lea.l $9a(a5),a4   ; 0C5412 bsr.w $c5446 ; 0C5416 rts
 *
 * 0x0C5446 clears the block header and its sprite/state fields, stores the
 * "is not the canonical block 0x4077BE" flag at +4 and the derived wait value
 * at +0x9A (0x40, or 0x42 for the other block), copies A5+0x4EB6 / A5+0x4EB4
 * into +0x106 / +0x50 and runs the 0x0C3904 table reset. A4 stays on the block
 * it was last given. */
#include "ea_auto.h"

/* ROM 0x0C272C: A4+0x50 = A5+0x4EB4. D0 is untouched. */
static void s_0c272c(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x0050u, rd16(m, r->a[5] + 0x4EB4u)); /* 0x0C272C */
    r->a[7] += 4u;                                           /* 0x0C2732 rts */
}

/* ROM 0x0C5446: clear and re-arm the record block at A4. */
static void s_0c5446(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];

    wr32(m, a4 + 0x0008u, 0u);                   /* 0x0C5446 clr.l $8(a4) */
    wr16(m, a4 + 0x0000u, 0u);                   /* 0x0C544A clr.w (a4) */
    wr16(m, a4 + 0x0002u, 0u);                   /* 0x0C544C clr.w $2(a4) */
    wr16(m, a4 + 0x0006u, 0u);                   /* 0x0C5450 clr.w $6(a4) */
    wr32(m, a4 + 0x005Eu, 0u);                   /* 0x0C5454 clr.l $5e(a4) */
    wr16(m, a4 + 0x006Au, 0u);                   /* 0x0C5458 clr.w $6a(a4) */
    wr16(m, a4 + 0x0084u, 0u);                   /* 0x0C545C clr.w $84(a4) */
    wr16(m, a4 + 0x003Cu, 0xABCDu);              /* 0x0C5460 move.w #$abcd,$3c(a4) */
    wr32(m, a4 + 0x0072u, 0u);                   /* 0x0C5466 clr.l $72(a4) */
    wr32(m, a4 + 0x0052u, 0u);                   /* 0x0C546A clr.l $52(a4) */
    wr32(m, a4 + 0x0056u, 0u);                   /* 0x0C546E clr.l $56(a4) */

    /* 0x0C5472 cmpa.l #$4077be,a4 ; 0x0C5478 sne.b d0 ; 0x0C547A andi.w #$1,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(a4 != 0x004077BEu ? 1u : 0u);
    wr16(m, a4 + 0x0004u, (uint16_t)d0);         /* 0x0C547E move.w d0,$4(a4) */

    push_long(m, r, 0x000C5488u);                /* 0x0C5482 jsr $c272c.l */
    s_0c272c(m, r);

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C5488 add.w d0,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0040u));      /* 0x0C548A ori.w #$40,d0 */
    r->d[0] = d0;
    wr16(m, a4 + 0x009Au, (uint16_t)d0);         /* 0x0C548E move.w d0,$9a(a4) */

    wr16(m, a4 + 0x0858u, 0u);                   /* 0x0C5492 clr.w $858(a4) */
    wr32(m, a4 + 0x009Cu, 0u);                   /* 0x0C5496 clr.l $9c(a4) */
    wr16(m, a4 + 0x00B2u, 0u);                   /* 0x0C549A clr.w $b2(a4) */
    wr16(m, a4 + 0x00B4u, 0u);                   /* 0x0C549E clr.w $b4(a4) */
    wr16(m, a4 + 0x00B6u, 0u);                   /* 0x0C54A2 clr.w $b6(a4) */
    wr16(m, a4 + 0x00B8u, 0u);                   /* 0x0C54A6 clr.w $b8(a4) */
    wr16(m, a4 + 0x0106u, rd16(m, a5 + 0x4EB6u)); /* 0x0C54AA move.w $4eb6(a5),$106(a4) */

    push_long(m, r, 0x000C54B6u);                /* 0x0C54B0 jsr $c3904.l */
    (void)Ea_0C3904(m, r);

    wr32(m, a4 + 0x084Cu, 0xFFFFFFFFu);          /* 0x0C54B6 move.l #$ffffffff,$84c(a4) */
    wr16(m, a4 + 0x0850u, 0xFFFFu);              /* 0x0C54BE move.w #$ffff,$850(a4) */
    wr16(m, a4 + 0x0852u, 0xFFFFu);              /* 0x0C54C4 move.w #$ffff,$852(a4) */
    wr16(m, a4 + 0x0854u, 0xFFFFu);              /* 0x0C54CA move.w #$ffff,$854(a4) */
    wr16(m, a4 + 0x0856u, 0xFFFFu);              /* 0x0C54D0 move.w #$ffff,$856(a4) */

    r->a[7] += 4u;                               /* 0x0C54D6 rts */
}

int Ea_0C53FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x07F4u, 0x0002u);              /* 0x0C53FA move.w #$2,-$7f4(a5) */
    wr16(m, a5 + 0x00E8u, 0x0002u);              /* 0x0C5400 move.w #$2,$e8(a5) */

    r->a[4] = a5 - 0x0842u;                      /* 0x0C5406 lea.l -$842(a5),a4 */
    push_long(m, r, 0x000C540Eu);                /* 0x0C540A bsr.w $c5446 */
    s_0c5446(m, r);

    r->a[4] = a5 + 0x009Au;                      /* 0x0C540E lea.l $9a(a5),a4 */
    push_long(m, r, 0x000C5416u);                /* 0x0C5412 bsr.w $c5446 */
    s_0c5446(m, r);

    r->a[7] += 4u;                               /* 0x0C5416 rts */
    return 0;
}
