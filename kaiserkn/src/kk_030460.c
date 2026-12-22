/* ROM 0x030460: check active opponent projectile via Kk_02ACB4 and fighter state (D6, A3+0x34/0x58, A2+0x11E, D2.w) to pick defensive/evasive action D1 (D0=0 on match, -1 otherwise). */
#include "kk_auto.h"

int Kk_030460(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d6 = r->d[6];
    uint16_t d0w;
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);

    push_long(m, r, r->d[1]);                                      /* 0x030460 movem.l d1, -(a7) */
    push_long(m, r, 0x0003046Au);                                  /* 0x030464 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x03046A movem.l (a7)+, d1 */
    r->a[7] += 4u;

    d0w = (uint16_t)(r->d[0] & 0xFFFFu);                           /* 0x03046E..0x030476 tst.w d0 ; bmi.b $30480 ; cmpi.w #$a0, d0 ; bgt.w $30480 */
    if ((int16_t)d0w >= 0 && (int16_t)d0w <= 0x00A0) {
        r->d[1] = 0xFFFFFFFFu;                                     /* 0x03047A moveq #$ff, d1 */
        r->d[0] = 0u;                                              /* 0x03047C moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03047E rts */
        return 0;
    }

    if ((d6 & (1u << 26)) == 0u && (int32_t)d6 < 0) {              /* 0x030480..0x030488 btst #$1a, d6 ; bne.b $304ac ; tst.l d6 ; bpl.b $304ac */
        if (rd32(m, a3 + 0x34u) != 0u && rd16(m, a3 + 0x58u) != 6u) { /* 0x03048A..0x030496 */
            if (d2w <= 0x00B0u) {                                  /* 0x030498..0x03049C cmpi.w #$b0, d2 ; bls.b $304a6 */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x0304A6 moveq #$fd, d1 */
                r->d[0] = 0u;                                      /* 0x0304A8 moveq #$0, d0 */
                r->a[7] += 4u;                                     /* 0x0304AA rts */
                return 0;
            }
            goto L_0304AC;                                         /* 0x03049E bra.b $304ac */
        } else {
            if (d2w <= 0x0058u) {                                  /* 0x0304A0..0x0304A4 cmpi.w #$58, d2 ; bhi.b $304ac */
                r->d[1] = 0xFFFFFFFDu;                             /* 0x0304A6 moveq #$fd, d1 */
                r->d[0] = 0u;                                      /* 0x0304A8 moveq #$0, d0 */
                r->a[7] += 4u;                                     /* 0x0304AA rts */
                return 0;
            }
        }
    }

L_0304AC:
    if (rd16(m, a2 + 0x11Eu) == 0u &&                              /* 0x0304AC..0x0304B0 tst.w $11e(a2) ; bne.w $304c6 */
        (int16_t)d2w >= 0 && d2w <= 0x0048u) {                     /* 0x0304B4..0x0304BC tst.w d2 ; bmi ; cmpi.w #$48, d2 ; bhi */
        r->d[1] = set_word(r->d[1], 0xFFF4u);                      /* 0x0304BE move.w #$fff4, d1 */
        r->d[0] = 0u;                                              /* 0x0304C2 moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0304C4 rts */
        return 0;
    }

    r->d[0] = 0xFFFFFFFFu;                                         /* 0x0304C6 moveq #$ff, d0 */
    r->a[7] += 4u;                                                 /* 0x0304C8 rts */
    return 0;
}
