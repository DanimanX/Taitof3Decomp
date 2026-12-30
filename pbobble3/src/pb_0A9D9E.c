/* ROM 0x0A9D9E: draw remaining characters of null-terminated ASCII string at A1 starting at index D0.w using font 1. */
#include "pb_auto.h"

int Pb_0A9D9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int rc;

    for (;;) {                                      /* 0x0A9D9E bra.b $a9d50 */
        uint8_t ch;

        push_long(m, r, r->a[1]);                   /* 0x0A9D50 movem.l a1, -(a7) */
        r->a[7] -= 12u;                             /* 0x0A9D54 movem.l d0-d2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x0A9D58 move.b (a1, d0.w), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9D5C beq.b $a9da0 */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9DA0 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);             /* 0x0A9DA4 movem.l (a7)+, a1 */
            r->a[7] = sp + 4u;                      /* 0x0A9DA8 rts */
            return 0;
        }

        if (ch == 0x20u) {                          /* 0x0A9D5E..0x0A9D62 cmpi.b #$20, d0 ; bne.b $a9d6a */
            /* 0x0A9D64 (no capture reaches it yet, not counted) */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9D64 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 1u; /* 0x0A9D6A move.b #$1, d1 */
            push_long(m, r, 0x000A9D72u);           /* 0x0A9D6E bsr.w $a9326 */
            if ((rc = Pb_0A9326(m, r)) < 0) {
                return rc;
            }

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9D72 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            push_word(m, r, 0x0000u);               /* 0x0A9D76 move.w #$0, -(a7) */
            push_word(m, r, 0x0126u);               /* 0x0A9D7A move.w #$126, -(a7) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0A9D7E move.w d2, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0A9D80 move.w d1, -(a7) */
            push_word(m, r, 0x0000u);               /* 0x0A9D82 move.w #$0, -(a7) */
            push_long(m, r, r->a[1]);               /* 0x0A9D86 move.l a1, -(a7) */
            push_long(m, r, 0x000A9D8Eu);           /* 0x0A9D88 jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 14u;                         /* 0x0A9D8E lea.l $e(a7), a7 */
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 0x10u)); /* 0x0A9D92 addi.w #$10, d1 */
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u));    /* 0x0A9D96 addi.w #$1, d0 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9D9A movem.l (a7)+, a1 */
        r->a[7] += 4u;
    }
}
