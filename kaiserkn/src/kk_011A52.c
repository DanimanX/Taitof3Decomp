/* ROM 0x011A52: update A2[0x1C] from A1[8] or A1[0xA] based on signed horizontal offset (A5[0x615E]+0xA0 - A2[4]) and facing bit 0 of A2[0xC]. */
#include "kk_auto.h"

int Kk_011A52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    int16_t d0w;

    d0w = (int16_t)rd16(m, a5 + 0x615Eu);                          /* 0x011A52 move.w $615e(a5),d0 */
    d0w = (int16_t)(d0w + 0x00A0);                                 /* 0x011A56 addi.w #$a0,d0 */
    d0w = (int16_t)(d0w - (int16_t)rd16(m, a2 + 4u));              /* 0x011A5A sub.w $4(a2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);

    if (d0w > 0x0040) {                                            /* 0x011A5E..0x011A62 cmpi.w #$40,d0 ; bgt.b $11a74 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x011A74..0x011A7A btst.b #$0,$c(a2) ; bne.b $11a84 */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x011A84 move.w $a(a1),$1c(a2) */
        } else {
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                 /* 0x011A7C move.w $8(a1),$1c(a2) */
        }
    } else if (d0w < (int16_t)0xFFC0) {                            /* 0x011A64..0x011A68 cmpi.w #$ffc0,d0 ; bge.b $11a8a */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x011A6A..0x011A70 btst.b #$0,$c(a2) ; bne.b $11a7c */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                 /* 0x011A7C move.w $8(a1),$1c(a2) */
        } else {
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x011A84 move.w $a(a1),$1c(a2) */
        }
    }
    r->a[7] += 4u;                                                 /* 0x011A82 / 0x011A8A rts */
    return 0;
}
