/* ROM 0x023F48: companion launch/drop segment: copies facing and X from A3 to A2, offsets X by +/-0x10 based on
 * facing bit, and calls 0x024688 (after clearing vertical accel/velocity and setting anim A4=0x024A18 when Y<=0x10). */
#include "kk_auto.h"

int Kk_023F48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    int16_t d0w;

    if (r->pc == 0x023F72u) goto L_023F66;                           /* 0x023F72 bra.b $23f66: 0x024688 returned */
    if (r->pc == 0x023F88u) goto L_023F84;                           /* 0x023F88 bra.b $23f84: 0x024688 returned */
    if (r->pc != 0x023F48u) return -1;

    wr16(m, a2 + 0x0Cu, rd16(m, a3 + 0x0Cu));                         /* 0x023F48 move.w $c(a3),$c(a2) */
    wr16(m, a2 + 0x04u, rd16(m, a3 + 0x04u));                         /* 0x023F4E move.w $4(a3),$4(a2) */
    d0w = 0x0010;                                                    /* 0x023F54 move.w #$10,d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                        /* 0x023F58 btst.b #$0,$c(a2) ; 0x023F5E bne.b $23f62 */
        d0w = (int16_t)(-d0w);                                       /* 0x023F60 neg.w d0 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0w;
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)d0w)); /* 0x023F62 add.w d0,$4(a2) */
L_023F66:
    if ((int16_t)rd16(m, a2 + 0x08u) > 0x0010) {                     /* 0x023F66 cmpi.w #$10,$8(a2) ; 0x023F6C ble.b $23f74 */
        push_long(m, r, 0x00023F72u);                                /* 0x023F6E jsr $24688(pc); it returns to 0x023F72 bra.b $23f66 */
        r->pc = 0x00024688u;
        return 0;
    }
    r->a[4] = 0x00024A18u;                                           /* 0x023F74 lea.l $24a18(pc),a4 */
    wr32(m, a2 + 0x3Cu, 0u);                                         /* 0x023F78 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                         /* 0x023F7C clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                         /* 0x023F80 clr.w $62(a2) */
L_023F84:
    push_long(m, r, 0x00023F88u);                                    /* 0x023F84 jsr $24688(pc); it returns to 0x023F88 bra.b $23f84 */
    r->pc = 0x00024688u;
    return 0;
}
