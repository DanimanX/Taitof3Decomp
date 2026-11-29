/* ROM 0x0C95F4: one-shot intro cue. When the latch word A5+0x1C5A is clear and
 * the scroll A5+0x1BAC is past 0x870, it sets the latch byte and runs the
 * packed tile-plane blitter 0x0C66BC (ROM source 0x6B032 -> gfx RAM 0x610000,
 * 6/0xFFD5 tile steps, XOR mask 0x74). */
#include "ea_auto.h"

/* ROM 0x0C66BC: packed tile blitter. Five args: long src, long dst, word d0
 * (starting tile index), word d1 (row), long d6 (XOR mask, bits 16-25). The
 * source starts with a word row count and a long with two equal words; each of
 * those words is the per-row tile count. The destination offset is built from
 * d1 << 8 | d0 << 2 and each source long is XORed with d6 before the store.
 * Every register is saved and restored by its movem. */
static void s_c66bc(const f3mem_t *m, uint32_t src, uint32_t dst,
                    uint16_t d0arg, uint16_t d1arg, uint32_t d6arg)
{
    uint32_t a0 = src, a1 = dst;
    uint32_t d2, d4, d5;
    uint16_t d0, d1, d3, w;
    uint32_t d6 = d6arg & 0x03FF0000u;

    d3 = rd16(m, a0);                                /* 0x0C66D6 move.w (a0)+,d3 */
    a0 += 2u;
    w = rd16(m, a0);                                 /* 0x0C66D8 long (a0) */
    d2 = ((uint32_t)w << 16) | w;                    /* 0x0C66DA move.w (a0)+,d2 */
    a0 += 2u;
    d2 -= 0x00010001u;                               /* 0x0C66DC subi.l */
    d3 = (uint16_t)(d3 - 1u);                        /* 0x0C66E2 subq.w #1,d3 */
    d1 = d1arg;                                      /* 0x0C66C8 move.w $32(a7),d1 */
    d4 = 0u;                                         /* 0x0C66E8 moveq #0,d4 */

    for (;;) {
        d0 = d0arg;                                  /* 0x0C66E4 move.w $30(a7),d0 */
        d4 = (d4 & ~0x00001F00u) | ((uint32_t)(d1 & 0x1Fu) << 8); /* 0x0C66EA bfins{d1,19:5} */
        for (;;) {
            d4 = (d4 & ~0x000000FCu) | ((uint32_t)(d0 & 0x3Fu) << 2); /* 0x0C66EE bfins{d0,24:6} */
            d5 = rd32(m, a0);                        /* 0x0C66F2 move.l (a0)+,d5 */
            a0 += 4u;
            d5 ^= d6;                                /* 0x0C66F4 eor.l */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4, d5); /* 0x0C66F6 */
            d0 = (uint16_t)(d0 + 1u);                /* 0x0C66FA addq.w #1,d0 */
            if ((uint16_t)d2 == 0u) {                /* 0x0C66FC dbra d2 */
                d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;
                break;
            }
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
        }
        /* 0x0C6700 move.l d2,d0 ; swap d0 ; move.w d0,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 >> 16);
        d1 = (uint16_t)(d1 + 1u);                    /* 0x0C6706 addq.w #1,d1 */
        if ((uint16_t)d3 == 0u)                      /* 0x0C6708 dbra d3 */
            break;
        d3 = (uint16_t)(d3 - 1u);
    }
    /* 0x0C670C movem.l (a7)+,d0-d6/a0-a1: every register comes back */
}

int Ea_0C95F4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp0 = r->a[7];

    /* 0x0C95F4 tst.w $1c5a(a5) ; 0x0C95F8 bne.b $c9626 */
    if (rd16(m, a5 + 0x1C5Au) == 0u) {
        /* 0x0C95FA cmpi.w #$870,$1bac(a5) ; 0x0C9600 ble.b $c9626 */
        if ((int16_t)rd16(m, a5 + 0x1BACu) > 0x0870) {
            wr8(m, a5 + 0x1C5Au, 0xFFu);             /* 0x0C9602 st.b */

            /* 0x0C9606..0x0C9618: 2+2+2+4+4 bytes of arguments */
            push_word(m, r, 0x0074u);
            push_word(m, r, 0xFFD5u);
            push_word(m, r, 0x0006u);
            push_long(m, r, 0x00610000u);
            push_long(m, r, 0x0006B032u);
            push_long(m, r, 0x000C9622u);            /* 0x0C961E bsr 0x0C66BC */
            s_c66bc(m, 0x0006B032u, 0x00610000u, 0x0006u, 0xFFD5u, 0x0074u << 16);
            r->a[7] += 0x0Eu;                        /* 0x0C9622 lea $e(a7),a7 */
        }
    }
    r->a[7] = sp0 + 4u;                              /* 0x0C9626 rts */
    return 0;
}
