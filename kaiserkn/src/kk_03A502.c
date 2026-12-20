/* ROM 0x03A502: load attack parameters (D0=0x00220005, D1=0x00900030, D4=0x00880038), set A2+0x67=0xFF, and tail-jump to 0x02AAB8 (which enters 0x02AA22 -> 0x02A8A2 and yields via jsr $A86). */
#include "kk_auto.h"

int Kk_03A502(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d4;

    switch (r->pc) {
    case 0x0003A502u:
        goto L_03A502;
    default:
        return -1;
    }

L_03A502:
    d0 = set_word(r->d[0], 0x0005u);                          /* 0x03A502 move.w #$5, d0 */
    d1 = 0x00900030u;                                         /* 0x03A506 move.l #$900030, d1 */
    d4 = 0x00880038u;                                         /* 0x03A50C move.l #$880038, d4 */
                                                              /* 0x03A512 bra.b $3a536 */
    d0 = (d0 << 16) | (d0 >> 16);                             /* 0x03A536 swap d0 */
    d0 = set_word(d0, 0x0022u);                               /* 0x03A538 move.w #$22, d0 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                           /* 0x03A53C move.b #$ff, $67(a2) */
                                                              /* 0x03A542 jmp $2aab8.l */

    /* ROM 0x02AAB8: store attack params on stack and enter 0x02AA22 */
    push_word(m, r, (uint16_t)d0);                            /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, d1);                                      /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, d4);                                      /* 0x02AABC move.l d4, -(a7) */
    d0 = (d0 << 16) | (d0 >> 16);                             /* 0x02AABE swap d0 */
    push_long(m, r, 0x0002AAC4u);                             /* 0x02AAC0 jsr $2aa22(pc) */

    /* ROM 0x02AA22: store move id at A2+0x58, set D1=7, and enter 0x02A8A2 */
    wr16(m, r->a[2] + 0x58u, (uint16_t)d0);                   /* 0x02AA22 move.w d0, $58(a2) */
    d1 = 8u;                                                  /* 0x02AA26 moveq #$8, d1 */
    d1 = set_word(d1, (uint16_t)(d1 - 1u));                   /* 0x02AA28 subq.w #$1, d1 */
                                                              /* 0x02AA2A bmi.w $2a500 (not taken: d1=7) */
    push_long(m, r, 0x0002AA32u);                             /* 0x02AA2E jsr $2a8a2(pc) */

    /* ROM 0x02A8A2: yield one frame via jsr $A86 */
    push_word(m, r, 0x0001u);                                 /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                             /* 0x02A8A6 jsr $a86.w */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->pc = 0x00000A86u;
    return 0;
}
