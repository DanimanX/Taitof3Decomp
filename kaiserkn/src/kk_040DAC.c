/* ROM 0x040DAC: 8-frame blend/fade task loop updating nibbles of A5+0x40DC and yielding D5 frames via 0x000A86 each iteration. */
#include "kk_auto.h"

int Kk_040DAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d6w, d7w;

    switch (r->pc) {
    case 0x040DACu: goto L_040DAC;
    case 0x040DD6u: goto L_040DD6;
    default: return -1;
    }

L_040DAC:
    r->d[7] = 7u;                                                  /* 0x040DAC moveq #$7, d7 */
    d7w = 7u;

L_040DAE:
    d6w = rd16(m, a5 + 0x40DCu);                                   /* 0x040DAE move.w $40dc(a5), d6 */
    d6w &= 0xF0F0u;                                                /* 0x040DB2 andi.w #$f0f0, d6 */
    d0w = (uint16_t)(0x000Fu - d7w);                               /* 0x040DB6..0x040DB8 moveq #$f, d0 ; sub.w d7, d0 */
    d0w = (uint16_t)(d0w << 8);                                    /* 0x040DBA lsl.w #$8, d0 */
    d0w &= 0x0F00u;                                                /* 0x040DBC andi.w #$f00, d0 */
    d6w |= d0w;                                                    /* 0x040DC0 or.w d0, d6 */
    d0w = (uint16_t)(0x0007u + d7w);                               /* 0x040DC2..0x040DC4 moveq #$7, d0 ; add.w d7, d0 */
    d0w &= 0x000Fu;                                                /* 0x040DC6 andi.w #$f, d0 */
    d6w |= d0w;                                                    /* 0x040DCA or.w d0, d6 */
    wr16(m, a5 + 0x40DCu, d6w);                                    /* 0x040DCC move.w d6, $40dc(a5) */

    r->d[0] = (uint32_t)d0w;                                       /* moveq zero-extends whole long */
    r->d[6] = set_word(r->d[6], d6w);

    push_word(m, r, (uint16_t)r->d[5]);                            /* 0x040DD0 move.w d5, -(a7) */
    push_long(m, r, 0x00040DD6u);                                  /* 0x040DD2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_040DD6:
    r->a[7] += 2u;                                                 /* 0x040DD6 addq.l #$2, a7 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                      /* 0x040DD8 dbra d7, $40dae */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_040DAE;
    }
    r->pc = rd32(m, r->a[7]);                                      /* 0x040DDC rts */
    r->a[7] += 4u;
    return 0;
}
