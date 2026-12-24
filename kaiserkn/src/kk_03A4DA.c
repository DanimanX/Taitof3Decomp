/* ROM 0x03A4DA: if (A2[1] & 3) != 0 return; else set D0=0x00060022, D1=0x00700030, D4=0x00680038, A2[0x67]=0xFF, and tail-call 0x02AAB8 (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_03A4DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t d0b;

    if (r->pc == 0x03A514u) goto L_03A514;
    d0b = rd8(m, a2 + 1u);                                         /* 0x03A4DA move.b $1(a2), d0 */
    d0b &= 0x03u;                                                  /* 0x03A4DE andi.b #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                               /* 0x03A4E2 beq.w $3a514 */
        r->pc = rd32(m, r->a[7]);                                  /* 0x03A4E6 rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x03A514 (inline continuation reached when (A2[1] & 3) == 0) */
L_03A514:
    r->d[0] = set_word(r->d[0], 0x0006u);                          /* 0x03A514 move.w #$6, d0 */
    r->d[1] = 0x00700030u;                                         /* 0x03A518 move.l #$700030, d1 */
    r->d[4] = 0x00680038u;                                         /* 0x03A51E move.l #$680038, d4 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x03A524 bra.b $3a536 ; 0x03A536 swap d0 */
    r->d[0] = set_word(r->d[0], 0x0022u);                          /* 0x03A538 move.w #$22, d0 */
    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x03A53C move.b #$ff, $67(a2) */

    /* 0x03A542 jmp $2aab8.l -> 0x02AAB8 */
    push_word(m, r, (uint16_t)r->d[0]);                            /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                      /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                      /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x02AABE swap d0 */
    push_long(m, r, 0x0002AAC4u);                                  /* 0x02AAC0 jsr $2aa22(pc) */

    /* 0x02AA22 move.w d0, $58(a2) */
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);
    /* 0x02AA26 moveq #$8, d1 ; 0x02AA28 subq.w #$1, d1 ; 0x02AA2A bmi.w $2a500 (never taken, d1=7) */
    r->d[1] = 7u;
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
