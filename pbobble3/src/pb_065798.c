/* ROM 0x065798: pause-mode spin-wait/toggle check using A5+0x1DF4 and input bitflags at A5-0x7F4C, A5-0x7F43, A5-0x7F4B. */
#include "pb_auto.h"

int Pb_065798(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x1DF4u) != 0u) {             /* 0x065798 tst.w $1df4(a5) ; 0x06579C bne.b $657ba */
        goto L_0657BA;
    }

    if ((rd8(m, a5 - 0x7F4Cu) & 0x02u) != 0u) {     /* 0x06579E btst.b #$1, -$7f4c(a5) ; 0x0657A4 bne.b $657dc */
        goto L_0657DC;
    }

    if ((rd8(m, a5 - 0x7F43u) & 0x80u) == 0u) {     /* 0x0657A6 btst.b #$7, -$7f43(a5) ; 0x0657AC beq.b $657dc */
        goto L_0657DC;
    }

    wr8(m, a5 - 0x7F43u, (uint8_t)(rd8(m, a5 - 0x7F43u) & ~0x80u)); /* 0x0657AE bclr.b #$7, -$7f43(a5) */
    wr16(m, a5 + 0x1DF4u, 1u);                      /* 0x0657B4 move.w #$1, $1df4(a5) */

L_0657BA:
    for (;;) {
        if ((rd8(m, a5 - 0x7F43u) & 0x80u) != 0u) { /* 0x0657BA btst.b #$7, -$7f43(a5) ; 0x0657C0 beq.b $657ca */
            wr8(m, a5 - 0x7F43u, (uint8_t)(rd8(m, a5 - 0x7F43u) & ~0x80u)); /* 0x0657C2 bclr.b #$7, -$7f43(a5) */
            break;                                  /* 0x0657C8 bra.b $657dc */
        }

        if ((rd8(m, a5 - 0x7F4Bu) & 0x02u) != 0u) { /* 0x0657CA btst.b #$1, -$7f4b(a5) ; 0x0657D0 beq.b $657ba */
            wr8(m, a5 - 0x7F4Bu, (uint8_t)(rd8(m, a5 - 0x7F4Bu) & ~0x02u)); /* 0x0657D2 bclr.b #$1, -$7f4b(a5) */
            wr16(m, a5 + 0x1DF4u, 0u);              /* 0x0657D8 clr.w $1df4(a5) */
            break;
        }
    }

L_0657DC:
    r->a[7] += 4u;                                  /* 0x0657DC rts */
    return 0;
}
