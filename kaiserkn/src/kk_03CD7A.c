/* ROM 0x03CD7A: compute facing/side index (0..3) in D0.w from fighter A3/A6/A2 X positions and facing flags. */
#include "kk_auto.h"

int Kk_03CD7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a6 = r->a[6];
    uint16_t d0w;
    uint8_t b;

    if ((rd8(m, a3 + 1u) & 0x80u) != 0u) {                         /* 0x03CD7A..0x03CD80 btst.b #$7,$1(a3) ; bne $3cd92 */
        d0w = rd16(m, a6 + 4u);                                    /* 0x03CD92 move.w $4(a6),d0 */
    } else if ((r->d[7] & 0x0100u) != 0u) {                        /* 0x03CD82..0x03CD86 btst.b #$8,d7 ; bne $3cd98 */
        d0w = rd16(m, a3 + 4u);                                    /* 0x03CD98 move.w $4(a3),d0 */
    } else {
        /* 0x03CD88 (no capture reaches it yet, not counted) */
        b = rd8(m, a3 + 0x0Cu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        d0w = (uint16_t)((r->d[0] & 0xFFFFu) ^ 1u);
        r->d[0] = set_word(r->d[0], d0w);
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                      /* 0x03CD9C sub.w $4(a2),d0 */
    b = ((d0w & 0x8000u) != 0u) ? 0xFFu : 0x00u;                   /* 0x03CDA0 smi.b d0 */
    if (d0w == 0u) {                                               /* 0x03CDA2 bne.b $3cdac (tests Z from sub.w) */
        /* 0x03CDA4 (no capture reaches it yet, not counted) */
        b = ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) ? 0xFFu : 0x00u;
    }
    d0w = (uint16_t)((b & 1u) + 2u);                               /* 0x03CDAC..0x03CDB0 andi.w #1,d0 ; addq.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x03CDB2 rts */
    return 0;
}
