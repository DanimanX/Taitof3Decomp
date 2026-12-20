/* ROM 0x02FC26: AI action segment; advance PRNG via Kk_001FFA and mask low 2 bits: 0 runs 0x02ED28 (set A2+0x58=0x40, D1=7, yield via 0x02A8A2); 3 runs Kk_02A96A with D0=0x1A; 1/2 run Kk_02A96A with D0=0x1C+(D0&1). All paths yield at 0x000A86. */
#include "kk_auto.h"

int Kk_02FC26(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    switch (r->pc) {
    case 0x0002FC26u:
        goto L_02FC26;
    default:
        return -1;
    }

L_02FC26:
    push_long(m, r, 0x0002FC2Au);                                  /* 0x02FC26 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x02FC2A andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w == 0u) {                                               /* 0x02FC2E beq.b $2fc48 */
        /* 0x02FC48 jsr $2ed28(pc) */
        push_long(m, r, 0x0002FC4Cu);
        /* 0x02ED28 movem.l (a7)+, a4 */
        r->a[4] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr16(m, r->a[2] + 0x58u, 0x0040u);                         /* 0x02ED2C move.w #$40, $58(a2) */
        r->d[1] = 7u;                                              /* 0x02ED32..0x02ED36 moveq #$8, d1 ; subq.w #$1, d1 */
        push_long(m, r, 0x0002ED3Eu);                              /* 0x02ED38 jsr $2a8a2.l */
        /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w */
        push_word(m, r, 0x0001u);
        push_long(m, r, 0x0002A8AAu);
        r->pc = 0x00000A86u;
        return 0;
    }

    if (d0w == 3u) {                                               /* 0x02FC30..0x02FC34 cmpi.w #$3, d0 ; beq.b $2fc50 */
        r->d[0] = set_word(r->d[0], 0x001Au);                      /* 0x02FC50 move.w #$1a, d0 */
        push_long(m, r, 0x0002FC5Au);                              /* 0x02FC54 jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
    }

    d0w = (uint16_t)((d0w & 0x0001u) + 0x001Cu);                   /* 0x02FC36..0x02FC3A andi.w #$1, d0 ; addi.w #$1c, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0002FC44u);                                  /* 0x02FC3E jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
