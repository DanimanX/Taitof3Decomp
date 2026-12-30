/* ROM 0x0974DC: clamp scroll Y (A5+0x3068) to [-32, 328] clearing A5+0x306A on clamp, and clamp scroll X (A5+0x3064) to [A5+0x306C, A5+0x306E]. */
#include "pb_auto.h"

int Pb_0974DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;
    uint16_t min_x, max_x;

    /* 0x0974DC..0x0974FC clamp $3068(a5) to [-32, 0x148] */
    d0 = rd16(m, a5 + 0x3068u);
    if ((int16_t)d0 > 0x0148) {                 /* 0x0974E0..0x0974E4 cmpi.w #$148, d0 ; ble.b */
        d0 = 0x0148u;                           /* 0x0974E6 move.w #$148, d0 */
        wr16(m, a5 + 0x306Au, 0u);              /* 0x0974EA clr.w $306a(a5) */
    }
    if ((int16_t)d0 < (int16_t)0xFFE0u) {       /* 0x0974EE..0x0974F2 cmpi.w #$ffe0, d0 ; bge.b */
        d0 = 0xFFE0u;                           /* 0x0974F4 move.w #$ffe0, d0 */
        wr16(m, a5 + 0x306Au, 0u);              /* 0x0974F8 clr.w $306a(a5) */
    }
    wr16(m, a5 + 0x3068u, d0);                  /* 0x0974FC move.w d0, $3068(a5) */

    /* 0x097500..0x097518 clamp $3064(a5) to [$306c(a5), $306e(a5)] */
    d0 = rd16(m, a5 + 0x3064u);
    min_x = rd16(m, a5 + 0x306Cu);
    if ((int16_t)d0 < (int16_t)min_x) {         /* 0x097504..0x097508 cmp.w $306c(a5), d0 ; bge.b */
        d0 = min_x;                             /* 0x09750A move.w $306c(a5), d0 */
    }
    max_x = rd16(m, a5 + 0x306Eu);
    if ((int16_t)d0 > (int16_t)max_x) {         /* 0x09750E..0x097512 cmp.w $306e(a5), d0 ; ble.b */
        d0 = max_x;                             /* 0x097514 move.w $306e(a5), d0 */
    }
    wr16(m, a5 + 0x3064u, d0);                  /* 0x097518 move.w d0, $3064(a5) */

    /* 0x09751C rts */
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;
    return 0;
}
