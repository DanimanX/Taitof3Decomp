/* ROM 0x03BBC8: decide AI action/response code in D1 (returns D0=0) based on fighter/target state, else tail-call 0x03BC44 */
#include "kk_auto.h"

int Kk_03BBC8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2_w;

    /* 0x03BBC8: tst.w $11e(a2) ; 0x03BBCC: bne.w $3bc44 */
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) {
        return Kk_03BC44(m, r);
    }

    /* 0x03BBD0: btst.l #$1d, d7 ; 0x03BBD4: bne.b $3bbe6 */
    if ((r->d[7] & 0x20000000u) == 0u) {
        /* 0x03BBD6: cmpi.w #$1, $5c(a3) ; 0x03BBDC: bne.w $3bbe6 */
        if (rd16(m, r->a[3] + 0x5Cu) == 1u) {
            /* 0x03BBE0: moveq #$0, d1 */
            r->d[1] = 0u;
            /* 0x03BBE2: moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x03BBE4: rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x03BBE6: tst.w d2 ; 0x03BBE8: bmi.b $3bbf8 */
    d2_w = (uint16_t)(r->d[2] & 0xFFFFu);
    if ((d2_w & 0x8000u) == 0u) {
        /* 0x03BBEA: cmpi.w #$44, d2 ; 0x03BBEE: bhi.b $3bbf8 */
        if (d2_w <= 0x0044u) {
            /* 0x03BBF0: move.w #$fff4, d1 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFF4u;
            /* 0x03BBF4: moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x03BBF6: rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x03BBF8: cmpi.w #$f, $5c(a3) ; 0x03BBFE: bne.b $3bc0e */
    if (rd16(m, r->a[3] + 0x5Cu) == 0x000Fu) {
        /* 0x03BC00: cmpi.w #$70, d2 ; 0x03BC04: bhi.b $3bc0e */
        if (d2_w <= 0x0070u) {
            /* 0x03BC06: move.w #$fff0, d1 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFF0u;
            /* 0x03BC0A: moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x03BC0C: rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x03BC0E: cmpi.w #$2, $5c(a3) ; 0x03BC14: bne.b $3bc22 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0x0002u) {
        /* 0x03BC16: cmpi.w #$a0, d2 ; 0x03BC1A: bhi.b $3bc22 */
        if (d2_w <= 0x00A0u) {
            /* 0x03BC1C: moveq #$fe, d1 */
            r->d[1] = 0xFFFFFFFEu;
            /* 0x03BC1E: moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x03BC20: rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x03BC22: cmpi.w #$5, $5c(a3) ; 0x03BC28: bne.b $3bc30 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0x0005u) {
        /* 0x03BC2A: moveq #$f9, d1 */
        r->d[1] = 0xFFFFFFF9u;
        /* 0x03BC2C: moveq #$0, d0 */
        r->d[0] = 0u;
        /* 0x03BC2E: rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x03BC30: cmpi.w #$1, $5a(a3) ; 0x03BC36: bne.b $3bc44 */
    if (rd16(m, r->a[3] + 0x5Au) == 0x0001u) {
        /* 0x03BC38: cmpi.w #$72, d2 ; 0x03BC3C: bhi.b $3bc44 */
        if (d2_w <= 0x0072u) {
            /* 0x03BC3E: moveq #$f8, d1 */
            r->d[1] = 0xFFFFFFF8u;
            /* 0x03BC40: moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x03BC42: rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x03BC44: fall through to Kk_03BC44 */
    return Kk_03BC44(m, r);
}
