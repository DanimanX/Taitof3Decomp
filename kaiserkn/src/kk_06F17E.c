/* ROM 0x06F17E: poll P1 (D0.b==0) or P2 (D0.b!=0) joystick auto-repeat via Kk_06F1F6, updating state word A5+0x6A6C/0x6A6E and returning 1 (idle), 0 (held), or 0xFF (edge/repeat trigger) in D0.b. */
#include "kk_auto.h"

int Kk_06F17E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x138Au;                                    /* 0x06F17E lea.l $138a(a5), a0 */
    uint32_t a1 = a5 + 0x6A6Cu;                                    /* 0x06F182 lea.l $6a6c(a5), a1 */
    uint8_t d0b, d1b;

    if ((uint8_t)r->d[0] != 0u) {                                  /* 0x06F186..0x06F188 tst.b d0 ; beq.b $6f192 */
        a0 = a5 + 0x138Cu;                                         /* 0x06F18A lea.l $138c(a5), a0 */
        a1 = a5 + 0x6A6Eu;                                         /* 0x06F18E lea.l $6a6e(a5), a1 */
    }
    r->a[0] = a0;
    r->a[1] = a1;

    d0b = (uint8_t)(~rd8(m, a0 + 1u) & 0x0Fu);                     /* 0x06F192..0x06F198 move.b $1(a0),d0 ; not.b d0 ; andi.b #$f,d0 */
    if (d0b == 0u) {                                               /* 0x06F19C beq.b $6f1e2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 1u;                    /* 0x06F1E2 move.b #$1, d0 ; 0x06F1E6 bra.b $6f1f4 */
        r->a[7] += 4u;                                             /* 0x06F1F4 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);                /* 0x06F19E move.b (a0), d0 */
    push_long(m, r, 0x0006F1A4u);                                  /* 0x06F1A0 jsr $6f1f6(pc) */
    if (Kk_06F1F6(m, r) < 0) {
        return -1;
    }
    d1b = (uint8_t)r->d[0];                                        /* 0x06F1A4 move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 1u);           /* 0x06F1A6 move.b $1(a0), d0 */
    push_long(m, r, 0x0006F1AEu);                                  /* 0x06F1AA jsr $6f1f6(pc) */
    if (Kk_06F1F6(m, r) < 0) {
        return -1;
    }

    if (d1b != (uint8_t)r->d[0]) {                                 /* 0x06F1AE..0x06F1B0 cmp.b d0, d1 ; bne.b $6f1e8 */
        wr16(m, a1, 0u);                                           /* 0x06F1E8 move.w #$0, (a1) */
        wr8(m, a1 + 1u, 0u);                                       /* 0x06F1EC clr.b $1(a1) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                 /* 0x06F1F0 move.b #$ff, d0 */
        r->a[7] += 4u;                                             /* 0x06F1F4 rts */
        return 0;
    }

    d0b = (uint8_t)(~rd8(m, a0) & 0x0Fu);                          /* 0x06F1B2..0x06F1B6 move.b (a0),d0 ; not.b d0 ; andi.b #$f,d0 */
    if (d0b == 0u) {                                               /* 0x06F1BA beq.b $6f1e8 */
        wr16(m, a1, 0u);                                           /* 0x06F1E8 move.w #$0, (a1) */
        wr8(m, a1 + 1u, 0u);                                       /* 0x06F1EC clr.b $1(a1) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                 /* 0x06F1F0 move.b #$ff, d0 */
        r->a[7] += 4u;                                             /* 0x06F1F4 rts */
        return 0;
    }

    if (rd8(m, a1) != 0x2Au) {                                     /* 0x06F1BC..0x06F1C0 cmpi.b #$2a, (a1) ; beq.b $6f1c6 */
        wr16(m, a1, (uint16_t)(rd16(m, a1) + 0x0100u));            /* 0x06F1C2 addi.w #$100, (a1) */
    }
    wr16(m, a1, (uint16_t)(rd16(m, a1) + 1u));                     /* 0x06F1C6 addq.w #$1, (a1) */

    d0b = ((int8_t)rd8(m, a1) > 0x20) ? 0x08u : 0x20u;             /* 0x06F1C8..0x06F1D2 */
    if (rd8(m, a1 + 1u) == d0b) {                                  /* 0x06F1D6..0x06F1DA cmp.b $1(a1), d0 ; beq.b $6f1ec */
        wr8(m, a1 + 1u, 0u);                                       /* 0x06F1EC clr.b $1(a1) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                 /* 0x06F1F0 move.b #$ff, d0 */
    } else {
        r->d[0] = (r->d[0] & 0xFFFFFF00u);                         /* 0x06F1DC move.b #$0, d0 ; 0x06F1E0 bra.b $6f1f4 */
    }

    r->a[7] += 4u;                                                 /* 0x06F1F4 rts */
    return 0;
}
