/* ROM 0x029DA8: fill 256-word line-control/alpha table at A0 with 32 opaque, 223 inverse-alpha, and 1 opaque entry, reversed when A5-0x7EFA is set. */
#include "kk_auto.h"

int Kk_029DA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint16_t d6w = (uint16_t)r->d[0];                             /* 0x029DAA move.w d0,d6 */
    uint16_t d1w = rd16(m, a0) & 0xFC00u;                          /* 0x029DAC..0x029DAE move.w (a0),d1 ; andi.w #$fc00,d1 */
    uint16_t d0w;
    uint16_t cnt;

    push_word(m, r, (uint16_t)r->d[6]);                            /* 0x029DA8 move.w d6,-(a7) */
    d1w = (d1w & 0xFF00u) | (uint8_t)d6w;                          /* 0x029DB2 move.b d0,d1 */
    d0w = d1w;                                                     /* 0x029DB4 move.w d1,d0 */

    if (rd8(m, a5 - 0x7EFAu) == 0u) {                              /* 0x029DB6..0x029DBA tst.b -$7efa(a5) ; bne.b $29dec */
        d0w |= 0x000Fu;                                            /* 0x029DBC ori.b #$f,d0 */
        cnt = 0x001Fu;                                             /* 0x029DC0 move.w #$1f,d1 */
        do {
            wr16(m, a0, d0w);                                      /* 0x029DC4 move.w d0,(a0)+ */
            a0 += 2u;
            cnt = (uint16_t)(cnt - 1u);                            /* 0x029DC6 dbra d1,$29dc4 */
        } while (cnt != 0xFFFFu);

        d1w = (uint16_t)((cnt & 0xFF00u) | (uint8_t)(~(uint8_t)d6w & 0x0Fu)); /* 0x029DCA..0x029DCE */
        d0w = (uint16_t)((d0w & 0xFF00u) | ((d0w & 0xF0u) | (d1w & 0xFFu)));  /* 0x029DD2..0x029DD6 */
        cnt = 0x00DEu;                                             /* 0x029DD8 move.w #$de,d1 */
        do {
            wr16(m, a0, d0w);                                      /* 0x029DDC move.w d0,(a0)+ */
            a0 += 2u;
            cnt = (uint16_t)(cnt - 1u);                            /* 0x029DDE dbra d1,$29ddc */
        } while (cnt != 0xFFFFu);

        d0w |= 0x000Fu;                                            /* 0x029DE2 ori.b #$f,d0 */
        wr16(m, a0, d0w);                                          /* 0x029DE6 move.w d0,(a0) */
    } else {
        a0 += 0x0200u;                                             /* 0x029DEC lea.l $200(a0),a0 */
        d0w |= 0x000Fu;                                            /* 0x029DF0 ori.b #$f,d0 */
        cnt = 0x001Fu;                                             /* 0x029DF4 move.w #$1f,d1 */
        do {
            a0 -= 2u;                                              /* 0x029DF8 move.w d0,-(a0) */
            wr16(m, a0, d0w);
            cnt = (uint16_t)(cnt - 1u);                            /* 0x029DFA dbra d1,$29df8 */
        } while (cnt != 0xFFFFu);

        d1w = (uint16_t)((cnt & 0xFF00u) | (uint8_t)(~(uint8_t)d6w & 0x0Fu)); /* 0x029DFE..0x029E02 */
        d0w = (uint16_t)((d0w & 0xFF00u) | ((d0w & 0xF0u) | (d1w & 0xFFu)));  /* 0x029E06..0x029E0A */
        cnt = 0x00DEu;                                             /* 0x029E0C move.w #$de,d1 */
        do {
            a0 -= 2u;                                              /* 0x029E10 move.w d0,-(a0) */
            wr16(m, a0, d0w);
            cnt = (uint16_t)(cnt - 1u);                            /* 0x029E12 dbra d1,$29e10 */
        } while (cnt != 0xFFFFu);

        d0w |= 0x000Fu;                                            /* 0x029E16 ori.b #$f,d0 */
        a0 -= 2u;                                                  /* 0x029E1A move.w d0,-(a0) */
        wr16(m, a0, d0w);
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], cnt);
    r->a[0] = a0;
    r->d[6] = set_word(r->d[6], rd16(m, r->a[7]));                 /* 0x029DE8/0x029E1C move.w (a7)+,d6 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                 /* 0x029DEA/0x029E1E rts */
    return 0;
}
