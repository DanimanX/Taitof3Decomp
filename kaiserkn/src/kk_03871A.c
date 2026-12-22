/* ROM 0x03871A: roll PRNG and dispatch through weighted 4x4 difficulty table at 0x038642; exit to 0x037B98 when D6 >= 0 (and D2.w > 0x3E on fallback). */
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

int Kk_03871A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00038642u;                                     /* 0x038722 lea.l $38642(pc),a0 */
    uint16_t d0w, d1w, d4w, w;

    push_long(m, r, 0x0003871Eu);                                  /* 0x03871A jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x03871E andi.w #$ff,d0 */

    d1w = (uint16_t)(((int16_t)rd16(m, a5 + 0x13BEu) >> 3) & 3);   /* 0x038726..0x03872C */
    d4w = rd16(m, a5 + 0x13BCu);                                   /* 0x038730 move.w $13bc(a5),d4 */
    d4w = (uint16_t)(d4w * 4u);                                    /* 0x038734..0x038736 */
    d1w = (uint16_t)((d1w + d4w) * 2u);                            /* 0x038738..0x03873A */

    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w);         /* 0x03873C sub.w (a0,d1.w),d0 */
        if (d0w < w) {                                             /* 0x038740 bcs.b $38748 */
            d0w = (uint16_t)(d0w - w);
            break;
        }
        d0w = (uint16_t)(d0w - w);
        a0 += 0x24u;                                               /* 0x038742 lea.l $24(a0),a0 ; 0x038746 bra.b $3873c (loop back) */
    }

    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a0 + 0x20u);                                      /* 0x038748 movea.l $20(a0),a0 */
    r->a[0] = a0;

    switch (a0) {                                                  /* 0x03874C jmp (a0) */
    case 0x0003874Eu:                                              /* 0x03874E tst.l d6 ; bpl.w $37b98 */
    case 0x00038766u:                                              /* 0x038766 tst.l d6 ; bpl.w $37b98 */
    case 0x00038812u:                                              /* 0x038812 tst.l d6 ; bpl.w $37b98 */
    case 0x0003888Au:                                              /* 0x03888A tst.l d6 ; bpl.w $37b98 */
        if ((int32_t)r->d[6] >= 0) {
            return 0;                                              /* exits to 0x037B98 (stack untouched) */
        }
        return -1;                                                 /* 0x038754/0x03876C/0x038818/0x038890 (no capture reaches it yet, not counted) */
    case 0x00038902u:                                              /* 0x038902 tst.l d6 ; bpl.w $38934 */
        if ((int32_t)r->d[6] >= 0 && (uint16_t)r->d[2] > 0x003Eu) { /* 0x038934..0x038938 cmpi.w #$3e,d2 ; bhi.w $37b98 */
            return 0;                                              /* exits to 0x037B98 (stack untouched) */
        }
        return -1;                                                 /* 0x038908/0x03893C (no capture reaches it yet, not counted) */
    default:                                                       /* 0x03877E (no capture reaches it yet, not counted) -> 0x02AA50 -> 0x000A86 */
        return -1;
    }
}
