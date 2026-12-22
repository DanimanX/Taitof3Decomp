/* ROM 0x037314: roll PRNG and dispatch through weighted 4x4 difficulty table at 0x03723C; exit to 0x0367D6 when D6 >= 0 (and D2.w > 0x40 on fallback). */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_037314(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0003723Cu;                                     /* 0x03731C lea.l $3723c(pc),a0 */
    uint16_t d0w, d1w, d4w, w;

    push_long(m, r, 0x00037318u);                                  /* 0x037314 jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x037318 andi.w #$ff,d0 */

    d1w = (uint16_t)(((int16_t)rd16(m, a5 + 0x13BEu) >> 3) & 3);   /* 0x037320..0x037326 */
    d4w = rd16(m, a5 + 0x13BCu);                                   /* 0x03732A move.w $13bc(a5),d4 */
    d4w = (uint16_t)(d4w * 4u);                                    /* 0x03732E..0x037330 */
    d1w = (uint16_t)((d1w + d4w) * 2u);                            /* 0x037332..0x037334 */

    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w);         /* 0x037336 sub.w (a0,d1.w),d0 */
        if (d0w < w) {                                             /* 0x03733A bcs.b $37342 */
            d0w = (uint16_t)(d0w - w);
            break;
        }
        d0w = (uint16_t)(d0w - w);
        a0 += 0x24u;                                               /* 0x03733C lea.l $24(a0),a0 ; 0x037340 bra.b $37336 (loop back) */
    }

    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a0 + 0x20u);                                      /* 0x037342 movea.l $20(a0),a0 */
    r->a[0] = a0;

    switch (a0) {                                                  /* 0x037346 jmp (a0) */
    case 0x00037348u:                                              /* 0x037348 tst.l d6 ; bpl.w $367d6 */
    case 0x00037360u:                                              /* 0x037360 tst.l d6 ; bpl.w $367d6 */
    case 0x0003740Cu:                                              /* 0x03740C tst.l d6 ; bpl.w $367d6 */
    case 0x00037484u:                                              /* 0x037484 tst.l d6 ; bpl.w $367d6 */
        if ((int32_t)r->d[6] >= 0) {
            return 0;                                              /* exits to 0x0367D6 (stack untouched) */
        }
        return -1;                                                 /* 0x03734E/0x037366/0x037412/0x03748A (no capture reaches it yet, not counted) */
    case 0x000374FCu:                                              /* 0x0374FC tst.l d6 ; bpl.w $37534 */
        if ((int32_t)r->d[6] >= 0 && (uint16_t)r->d[2] > 0x0040u) { /* 0x037534..0x037538 cmpi.w #$40,d2 ; bhi.w $367d6 */
            return 0;                                              /* exits to 0x0367D6 (stack untouched) */
        }
        return -1;                                                 /* 0x037502/0x03753C (no capture reaches it yet, not counted) */
    default:                                                       /* 0x037378 (no capture reaches it yet, not counted) -> 0x02AA50 -> 0x000A86 */
        return -1;
    }
}
