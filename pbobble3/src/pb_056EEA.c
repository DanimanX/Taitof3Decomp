/* ROM 0x056EEA: look up player A5+0x3046 entry in 0x13883A/0x13891C/0x1388EC/0x13890C tables, push draw args, and call 12BD1E (dead code; game never reaches here). */
#include "pb_auto.h"

int Pb_056EEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2, a3, a4;
    uint32_t d0, d2;
    uint16_t d1w, d2w, d4w, d7w;

    if (r->pc == 0x00056F52u) {
        goto L_056F52;
    }

    r->a[7] = sp - 4u;                              /* 0x056EEA movem.l a4, -(a7) */
    wr32(m, sp - 4u, r->a[4]);

    a0 = 0x001388ECu;                               /* 0x056EEE lea.l $1388ec.l, a0 */
    a1 = 0x0013891Cu;                               /* 0x056EF4 lea.l $13891c.l, a1 */
    a2 = 0x0013883Au;                               /* 0x056EFA lea.l $13883a.l, a2 */
    a3 = 0x0013890Cu;                               /* 0x056F00 lea.l $13890c.l, a3 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;

    d7w = rd16(m, a5 + 0x3046u);                    /* 0x056F06 move.w $3046(a5), d7 */
    r->d[7] = set_word(r->d[7], d7w);

    a4 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d7w * 4)); /* 0x056F0A movea.l (a2, d7.w * 4), a4 */
    d0 = (uint32_t)rd8(m, a4);                      /* 0x056F0E..0x056F10 moveq #$0, d0 ; move.b (a4), d0 */
    r->d[0] = d0;
    a4 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x056F12 movea.l (a1, d0.w * 4), a4 */
    r->a[4] = a4;

    d1w = (uint16_t)(((uint16_t)d0 << 1) + d7w);    /* 0x056F16..0x056F1A move.w d0, d1 ; lsl.w #$1, d1 ; add.w d7, d1 */
    d1w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d1w * 2)); /* 0x056F1C move.w (a0, d1.w * 2), d1 */
    r->d[1] = set_word(r->d[1], d1w);

    d2 = (uint32_t)rd8(m, a4);                      /* 0x056F20..0x056F22 moveq #$0, d2 ; move.b (a4), d2 */
    d2w = (uint16_t)(((d2 & 0x00FFu) + 1u) << 4);   /* 0x056F24..0x056F2A andi.w #$ff, d2 ; addq.w #$1, d2 ; lsl.w #$4, d2 */
    d2w = (uint16_t)(0x00E0u - d2w);                /* 0x056F2C..0x056F2E neg.w d2 ; addi.w #$e0, d2 */
    r->d[2] = (uint32_t)d2w;

    d4w = rd16(m, a3 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)); /* 0x056F32 move.w (a3, d0.w * 2), d4 */
    d4w ^= d7w;                                     /* 0x056F36 eor.w d7, d4 */
    r->d[4] = set_word(r->d[4], d4w);

    push_word(m, r, 0x0004u);                       /* 0x056F38 move.w #$4, -(a7) */
    push_word(m, r, 0x01ACu);                       /* 0x056F3C move.w #$1ac, -(a7) */
    push_word(m, r, d4w);                           /* 0x056F40 move.w d4, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x056F42 move.w #$0, -(a7) */
    push_word(m, r, d2w);                           /* 0x056F46 move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x056F48 move.w d1, -(a7) */
    push_long(m, r, a4);                            /* 0x056F4A move.l a4, -(a7) */

    push_long(m, r, 0x00056F52u);                   /* 0x056F4C jsr $12bd1e.l */
    r->pc = 0x0012BD1Eu;                            /* 12BD1E holds ROM data table (0002 00f7 0280...) */
    return 0;

L_056F52:
    r->a[7] += 16u;                                 /* 0x056F52 lea.l $10(a7), a7 */
    r->a[4] = rd32(m, r->a[7]);                     /* 0x056F56 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                       /* 0x056F5A rts */
    r->a[7] += 4u;
    return 0;
}
