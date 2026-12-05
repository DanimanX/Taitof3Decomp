/* ROM 0x0008B6: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0008B6: pivot/text layer re-init, gated by the build-flag word at ROM
 * 0x000308 (`tst.w $308.l`). When that word is non-zero: set D0 = 0x1F,
 * D1 = 0xFF, and for each of the 32 iterations store the long 0x000000FF to
 * eight consecutive pivot-RAM quadwords from 0x630000 (0x20 bytes per
 * iteration, 0x400 in all), then store 0x1D00 to text-RAM word 0 and word
 * 0x80 of the row and step the row pointer 0x100 (0x61C000..0x61DFFF).
 * Ends D0.w = 0xFFFF (dbra; high word kept), D1 = 0x000000FF, A0 = 0x00630400,
 * A1 = 0x0061E000. In the shipped ROM the word at 0x000308 is 0x0000, so the
 * beq at 0x0008BC is always taken (same test as the caller's 0x0008A2/0x0008A8)
 * and the body is dead: a capture entered at 0x0008B6 never reaches 0x0008C0
 * (0x0008C0..0x0008F6: no capture reaches it yet, not counted). The same body
 * bytes were captured from entry 0x0008C0 (fn_0008C0, strong) and are
 * bit-exact there. */
#include "bb_auto.h"

int Bb_0008B6(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x00000308u) != 0u) {              /* 0x0008B6 tst.w $308.l */
        uint32_t a0 = 0x00630000u;                 /* 0x0008C0 lea.l $630000.l,a0 */
        uint32_t a1 = 0x0061C000u;                 /* 0x0008C6 lea.l $61C000.l,a1 */
        int i;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x1Fu; /* 0x0008CC move.w #$1f,d0 */
        r->d[1] = 0x000000FFu;                     /* 0x0008D0 move.l #$ff,d1 */
        for (i = 0x1F; i >= 0; i--) {              /* 0x0008F4 dbra d0,0x0008D6 */
            wr32(m, a0 + 0x00u, r->d[1]); a0 += 4u; /* 0x0008D6 move.l d1,(a0)+ */
            wr32(m, a0 + 0x00u, r->d[1]); a0 += 4u; /* 0x0008D8 move.l d1,(a0)+ */
            wr32(m, a0 + 0x00u, r->d[1]); a0 += 4u; /* 0x0008DA move.l d1,(a0)+ */
            wr32(m, a0 + 0x00u, r->d[1]); a0 += 4u; /* 0x0008DC move.l d1,(a0)+ */
            wr32(m, a0 + 0x00u, r->d[1]); a0 += 4u; /* 0x0008DE move.l d1,(a0)+ */
            wr32(m, a0 + 0x00u, r->d[1]); a0 += 4u; /* 0x0008E0 move.l d1,(a0)+ */
            wr32(m, a0 + 0x00u, r->d[1]); a0 += 4u; /* 0x0008E2 move.l d1,(a0)+ */
            wr32(m, a0 + 0x00u, r->d[1]); a0 += 4u; /* 0x0008E4 move.l d1,(a0)+ */
            wr16(m, a1, 0x1D00u);                  /* 0x0008E6 move.w #$1d00,(a1) */
            wr16(m, a1 + 0x80u, 0x1D00u);          /* 0x0008EA move.w #$1d00,$80(a1) */
            a1 += 0x100u;                          /* 0x0008F0 adda.w #$100,a1 */
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu; /* 0x0008F4 dbra: d0.w = $ffff */
        r->a[0] = a0;                              /* 0x0008C0 lea.l (a0 runs on to 0x630400) */
        r->a[1] = a1;                              /* 0x0008C6 lea.l (a1: 32 x adda.w #$100) */
    }
    /* 0x0008BC beq.w 0x0008F8: with the ROM word 0x000308 = 0 the body above is skipped */
    r->a[7] += 4u;                                 /* 0x0008F8 rts */
    return 0;
}
