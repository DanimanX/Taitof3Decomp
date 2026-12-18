/* ROM 0x009952: debounce/repeat-gate input byte A5+0x138B into D3.b using A5+0x27DE and timer A5+0x27DF. */
#include "kk_auto.h"

int Kk_009952(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d3b = rd8(m, a5 + 0x138Bu);                            /* 0x009952 move.b $138b(a5),d3 */

    if (d3b != rd8(m, a5 + 0x27DEu)) {                             /* 0x009956..0x00995A cmp.b $27de(a5),d3 ; beq.b $9968 */
        wr8(m, a5 + 0x27DEu, d3b);                                 /* 0x00995C move.b d3,$27de(a5) */
        wr8(m, a5 + 0x27DFu, 0x0Fu);                               /* 0x009960 move.b #$f,$27df(a5) */
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
        r->a[7] += 4u;                                             /* 0x009966 rts */
        return 0;
    }

    if (rd8(m, a5 + 0x27DFu) != 0u) {                              /* 0x009968..0x00996C tst.b $27df(a5) ; beq.b $9976 */
        wr8(m, a5 + 0x27DFu, (uint8_t)(rd8(m, a5 + 0x27DFu) - 1u));/* 0x00996E subq.b #$1,$27df(a5) */
        d3b = 0xFFu;                                               /* 0x009972 move.b #$ff,d3 */
    }

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->a[7] += 4u;                                                 /* 0x009976 rts */
    return 0;
}
