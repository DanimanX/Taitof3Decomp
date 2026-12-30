/* ROM 0x095948: reset coin/credit flags if mode==2 and enqueue serial packets for active players. */
#include "pb_auto.h"

int Pb_095948(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x305Au) == 0x0002u) {         /* 0x095948-0x09594E cmpi.w #2,$305a(a5) ; bne.b $95956 */
        wr16(m, a5 + 0x302Cu, 0x0003u);             /* 0x095950 (no capture reaches it yet, not counted) */
    }
    if ((rd8(m, a5 + 0x302Du) & 0x01u) != 0u) {     /* 0x095956-0x09595C btst.b #0,$302d(a5) ; beq.b $9596e */
        push_word(m, r, 0x0000u);                   /* 0x09595E move.w #0,-(a7) */
        r->a[7] -= 2u;                              /* 0x095962 move.b #0,-(a7) */
        wr8(m, r->a[7], 0x00u);
        push_long(m, r, 0x0009596Cu);               /* 0x095966 jsr $2142.l */
        if (Pb_002142(m, r) < 0) return -1;
        r->a[7] += 4u;                              /* 0x09596C addq.l #4,a7 */
    }
    if ((rd8(m, a5 + 0x302Du) & 0x02u) != 0u) {     /* 0x09596E-0x095974 btst.b #1,$302d(a5) ; beq.b $95986 */
        push_word(m, r, 0x0000u);                   /* 0x095976 (no capture reaches it yet, not counted) */
        r->a[7] -= 2u;                              /* 0x09597A (no capture reaches it yet, not counted) */
        wr8(m, r->a[7], 0x01u);
        push_long(m, r, 0x00095984u);               /* 0x09597E (no capture reaches it yet, not counted) */
        if (Pb_002142(m, r) < 0) return -1;
        r->a[7] += 4u;                              /* 0x095984 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                  /* 0x095986 rts */
    return 0;
}
