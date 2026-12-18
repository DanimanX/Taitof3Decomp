/* ROM 0x02C74C: AI guard/anti-projectile check; returns D0=0 (D1=-1/-3) to trigger reaction or D0=-1 otherwise. */
#include "kk_auto.h"

int Kk_02C74C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d0w;
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);

    push_long(m, r, r->d[1]);                                      /* 0x02C74C movem.l d1,-(a7) */
    push_long(m, r, 0x0002C756u);                                  /* 0x02C750 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x02C756 movem.l (a7)+,d1 */
    r->a[7] += 4u;

    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    if ((int16_t)d0w >= 0 && (int16_t)d0w <= 0x00A0) {             /* 0x02C75A..0x02C762 tst.w d0 ; bmi ; cmpi.w #$a0,d0 ; bgt */
        /* 0x02C766 (no capture reaches it yet, not counted) */
        r->d[1] = 0xFFFFFFFFu;                                     /* 0x02C766 moveq #$ff,d1 */
        r->d[0] = 0u;                                              /* 0x02C768 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C76A rts */
        return 0;
    }

    if ((r->d[6] & (1u << 26)) == 0u && (int32_t)r->d[6] < 0) {    /* 0x02C76C..0x02C774 btst #$1a,d6 ; bne ; tst.l d6 ; bpl */
        /* 0x02C776 (no capture reaches it yet, not counted) */
        int match = 0;
        if (rd32(m, a3 + 0x34u) != 0u && rd16(m, a3 + 0x5Au) != 6u) { /* 0x02C776..0x02C782 */
            match = (d2w <= 0x0088u);                              /* 0x02C784 cmpi.w #$88,d2 ; bls.b $2c79a */
        } else if (rd16(m, a3 + 0x56u) == 0x0010u) {               /* 0x02C78C cmpi.w #$10,$56(a3) ; beq.b $2c7a0 */
            match = (d2w <= 0x00A8u);                              /* 0x02C7A0 cmpi.w #$a8,d2 ; bls.b $2c79a */
        } else {
            match = (d2w <= 0x0058u);                              /* 0x02C794 cmpi.w #$58,d2 ; bhi.b $2c7a6 */
        }
        if (match) {
            r->d[1] = 0xFFFFFFFDu;                                 /* 0x02C79A moveq #$fd,d1 */
            r->d[0] = 0u;                                          /* 0x02C79C moveq #$0,d0 */
            r->a[7] += 4u;                                         /* 0x02C79E rts */
            return 0;
        }
    }

    r->d[0] = 0xFFFFFFFFu;                                         /* 0x02C7A6 moveq #$ff,d0 */
    r->a[7] += 4u;                                                 /* 0x02C7A8 rts */
    return 0;
}
