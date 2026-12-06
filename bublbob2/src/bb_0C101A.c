/* ROM 0x0C101A: bonus item swinging on its way down (object A6, state
 * handler slot A4): the angle byte +0x60 turns by 2 (direction +0x61), the
 * item moves by the velocity of (angle, 2*speed +0x62) from 0x0BDD3E, and a
 * wall (bits 2/3 of +1) mirrors the swing. At angle 0xC0 it drops: hit box
 * cleared, bit 6 of +2 cleared, next handler 0x0C10DE. d0-d1/a6 are saved and
 * restored. */
/* Fixed: D0 is now built by the moveq/move.b/move.w/lsl.w sequence so 0x0BDD3E's movem save matches. */
#include "bb_auto.h"

int Bb_0C101A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1];
    uint8_t a;

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sv1); wr32(m, sp - 4u, a6); /* 0x0C101A movem.l d0-d1/a6,-(a7) */
    r->a[7] = sp - 12u;
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0C101E */
    a = (uint8_t)(rd8(m, a6 + 0x60u) + (rd8(m, a6 + 0x61u) != 0u ? 2u : (uint8_t)-2)); /* 0x0C1024-0x0C1030 */
    wr8(m, a6 + 0x60u, a);
    if (a == 0xC0u) {                          /* 0x0C1034 */
        wr16(m, a6 + 0x16u, 0u);               /* 0x0C10C8 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x0C10CC */
        wr32(m, r->a[4], 0x000C10DEu);         /* 0x0C10D2 */
        goto out;
    }
    r->d[0] = 0u;                              /* 0x0C103E moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | a;     /* 0x0C1040 move.b $60(a6), d0 */
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]); /* 0x0C1044 move.w d0,-(a7) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x62u); /* 0x0C1046 move.w $62(a6), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) << 1); /* 0x0C104A lsl.w #1, d0 */
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]); /* 0x0C104C move.w d0,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0C104E */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0C1054 */
    push_long(m, r, 0x000C1060u);              /* 0x0C105A jsr 0x0BDD3E */
    Bb_0BDD3E(m, r);
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + rd32(m, r->a[7] + 4u)); /* 0x0C1060 / 0x0C106A */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + rd32(m, r->a[7])); /* 0x0C1064 / 0x0C106E */
    r->a[7] += 0x0Cu;                          /* 0x0C1066 lea $c(a7),a7 */
    a = rd8(m, a6 + 0x60u);
    if (!((uint8_t)(a - 0x40u) & 0x80u)) {     /* 0x0C1072-0x0C107A bmi */
        if (rd8(m, a6 + 1u) & 0x08u) {         /* 0x0C107C */
            wr8(m, a6 + 0x60u, (uint8_t)(a + ((a & 0x80u) ? 0x80u : (uint8_t)-0x40))); /* 0x0C1084-0x0C1092 */
            wr8(m, a6 + 0x61u, 0u);            /* 0x0C1098 */
        }
    } else if (rd8(m, a6 + 1u) & 0x04u) {      /* 0x0C10A0 */
        wr8(m, a6 + 0x60u, (uint8_t)(a + ((a & 0x80u) ? 0x80u : 0x40u))); /* 0x0C10A8-0x0C10B6 */
        wr8(m, a6 + 0x61u, 1u);                /* 0x0C10BC */
    }
out:
    r->d[0] = sv0; r->d[1] = sv1; r->a[6] = a6; /* movem.l (a7)+,d0-d1/a6 */
    r->a[7] = sp + 4u;                         /* rts */
    return 0;
}
