/* ROM 0x068D1E: perspective-project this slot (0xC36EC table, D5 = A4+0x66
 * angle byte) and cache D0/D1 at A4+0x24 and D4 at A4+0x44; clear the type
 * word if the projected point leaves the 0xF0 x 0x150 screen window. */
#include "gl_auto.h"

int Gl_068D1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w;

    r->a[0] = 0x000C36ECu;                             /* 0x068D1E lea.l $c36ec.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                     /* 0x068D24 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x068D2A move.w $46(a4),d3 */
    r->d[5] = rd8(m, a4 + 0x66u);                      /* 0x068D2E moveq #0,d5 ; 0x068D30 move.b $66(a4),d5 */

    push_long(m, r, 0x00068D3Au);                      /* 0x068D34 jsr $29b76.l */
    Gl_029B76(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);            /* 0x068D3A move.w d0,$24(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[1]);            /* 0x068D3E move.w d1,$24(a4) */
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);            /* 0x068D42 move.w d4,$44(a4) */

    d0w = (uint16_t)((uint16_t)r->d[0] + 0x0078u);     /* 0x068D46 addi.w #$78,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w > 0x00F0u) {                               /* 0x068D4A cmpi.w #$f0,d0 ; 0x068D4E bhi */
        wr16(m, a4, 0u);                               /* 0x068D5A (no capture reaches it yet, not counted) */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x00A8u); /* 0x068D50 */
        if ((uint16_t)r->d[1] > 0x0150u) {             /* 0x068D54 cmpi.w #$150,d1 ; 0x068D58 bls */
            wr16(m, a4, 0u);                           /* 0x068D5A (no capture reaches it yet, not counted) */
        }
    }
    r->a[7] += 4u;                                     /* 0x068D5C rts */
    return 0;
}
