/* ROM 0x0009C4: NOT an instruction boundary. The CPU decodes from 2 bytes
 * into the `btst.b #7,-$7906(a5)` of Bb_00099A (its bytes at 0x0009C2 are
 * 08 2D 00 07 86 FA), so from 0x0009C4 the instruction stream is
 *   0009C4  ori.b #$FA,d7
 *   0009C8  beq.b 0x0009CE      (never taken: 0xFA is never zero)
 *   0009CA  st.b -$3293(a5)     (sets the "start latched" flag to 0xFF)
 *   0009CE  rts
 * i.e. the same flag byte Bb_00099A sets at its 0x0009CA, reached without the
 * two cmpi/btst guards. The capture pokes D7=0 and 0x404D6D=00 so every pair
 * does visible work. (functions.tsv lists 8 bytes; the rts is Bb_00099A's.) */
#include "bb_auto.h"

int Bb_0009C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[7] = (r->d[7] & 0xFFFFFF00u) | 0xFAu;     /* 0x0009C4 ori.b #$fa,d7 */
    /* 0x0009C8 beq.b 0x9CE: Z = 0 (0xFA), so fall through */
    wr8(m, a5 - 0x3293u, 0xFFu);                   /* 0x0009CA st.b -$3293(a5) */
    r->a[7] += 4u;                                 /* 0x0009CE rts */
    return 0;
}
