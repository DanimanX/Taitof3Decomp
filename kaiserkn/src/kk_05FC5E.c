/* ROM 0x05FC5E: check if a sprite tile has all 8 bits set in both its flag bytes */
#include "kk_auto.h"

int Kk_05FC5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a7 = r->a[7];
    uint32_t a0, a1;
    uint32_t d0, d7;

    /* 0x05FC5E: movem.l a0-a1,-(a7) */
    r->a[7] = a7 - 8u;
    wr32(m, r->a[7], r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    /* 0x05FC62: lea.l $138a(a5),a0 */
    a0 = a5 + 0x138Au;
    /* 0x05FC66: lea.l $138e(a5),a1 */
    a1 = a5 + 0x138Eu;

    /* 0x05FC6A: tst.b d7 */
    d7 = r->d[7];
    /* 0x05FC6C: beq.b $5fc76 */
    if ((d7 & 0xFFu) == 0u) {
        /* 0x05FC76: tst.b d0 */
        d0 = r->d[0];
        /* 0x05FC78: bne.b $5fc90 */
        if ((d0 & 0xFFu) != 0u) {
            goto check_bits;
        }
        /* 0x05FC7A: cmpi.b #$ff,(a1) */
        if (rd8(m, a1) != 0xFFu) {
            goto set_ff;
        }
        /* 0x05FC82: move.b (a0),d0 */
        d0 = rd8(m, a0);
        /* 0x05FC84: andi.b #$f0,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(d0 & 0xF0u);
        /* 0x05FC88: cmpi.b #$f0,d0 */
        if ((d0 & 0xFFu) != 0xF0u) {
            goto set_ff;
        }
        goto check_bits;
    } else {
        /* 0x05FC6E: lea.l $138c(a5),a0 */
        a0 = a5 + 0x138Cu;
        /* 0x05FC72: lea.l $1390(a5),a1 */
        a1 = a5 + 0x1390u;
        /* 0x05FC76: tst.b d0 */
        d0 = r->d[0];
        /* 0x05FC78: bne.b $5fc90 */
        if ((d0 & 0xFFu) != 0u) {
            goto check_bits;
        }
    }

    /* 0x05FC7A: cmpi.b #$ff,(a1) */
    if (rd8(m, a1) != 0xFFu) {
        goto set_ff;
    }
    /* 0x05FC82: move.b (a0),d0 */
    d0 = rd8(m, a0);
    /* 0x05FC84: andi.b #$f0,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(d0 & 0xF0u);
    /* 0x05FC88: cmpi.b #$f0,d0 */
    if ((d0 & 0xFFu) != 0xF0u) {
        goto set_ff;
    }

check_bits:
    /* 0x05FC90: btst.b #$0,$1(a1) ; 0x05FC96 beq.b $5fcde */
    if ((rd8(m, a1 + 1u) & 0x01u) == 0u) goto set_00;
    /* 0x05FC98: btst.b #$1,$1(a1) ; 0x05FC9E beq.b $5fcde */
    if ((rd8(m, a1 + 1u) & 0x02u) == 0u) goto set_00;
    /* 0x05FCA0: btst.b #$2,$1(a1) ; 0x05FCA6 beq.b $5fcde */
    if ((rd8(m, a1 + 1u) & 0x04u) == 0u) goto set_00;
    /* 0x05FCA8: btst.b #$3,$1(a1) ; 0x05FCAE beq.b $5fcde */
    if ((rd8(m, a1 + 1u) & 0x08u) == 0u) goto set_00;
    /* 0x05FCB0: btst.b #$4,$1(a0) ; 0x05FCB6 beq.b $5fcde */
    if ((rd8(m, a0 + 1u) & 0x10u) == 0u) goto set_00;
    /* 0x05FCB8: btst.b #$5,$1(a0) ; 0x05FCBE beq.b $5fcde */
    if ((rd8(m, a0 + 1u) & 0x20u) == 0u) goto set_00;
    /* 0x05FCC0: btst.b #$6,$1(a0) ; 0x05FCC6 beq.b $5fcde */
    if ((rd8(m, a0 + 1u) & 0x40u) == 0u) goto set_00;
    /* 0x05FCC8: btst.b #$7,$1(a0) ; 0x05FCCE beq.b $5fcde */
    if ((rd8(m, a0 + 1u) & 0x80u) == 0u) goto set_00;

    /* 0x05FCD0: bra.b $5fcd8 */
set_ff:
    /* 0x05FCD8: move.b #$ff,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;
    goto do_restore;                                               /* 0x05FCDC bra.b $5fcd2 */

set_00:
    /* 0x05FCDE: move.b #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u);                             /* 0x05FCE2 bra.b $5fcd2 */

do_restore:
    /* 0x05FCD2: movem.l (a7)+,a0-a1 */
    r->a[0] = rd32(m, r->a[7]);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = a7 + 4u;                                             /* 0x05FCD6 rts */
    return 0;
}
