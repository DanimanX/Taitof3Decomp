/* ROM 0x143E84: stage-end ribbon/caption builder. When the A5+0x34FE word is
 * clear it first draws the 0x143F8B caption through the 0x12C348 text-sprite
 * dispatcher (args 1, 0, 0, 0, 0x1E, 0x50, 0xA0), then stacks up to three
 * 18-byte records on the descending ring at A5+0x1D00 while A5+0x1CF0 is
 * non-zero. Record layout (ascending): long type, 0, 0, y, x, field, 0, 0:
 *   type 0x021D8E, y 0x77, x 0x6F, field 0x34
 *   type 0x021E3A, y 0x2F, x 0x27, field 0x36
 *   type 0x021F3E, y 0xC7, x 0x7F, field 0x38
 * Then it falls through into 0x143F3E (the next block, a separate entry): it has
 * no rts, so the capture is an ABORT pair at 0x143F3E. */
#include "ea_auto.h"

/* push one 18-byte ring record below A0 (the ring grows downwards) and return
 * the new ring pointer: the clr.w/move.w/move.l -(a0) chain at 0x143EC4. */
static uint32_t push_rec(const f3mem_t *m, uint32_t a0, uint32_t type,
                         uint16_t y, uint16_t x, uint16_t w)
{
    wr16(m, a0 - 2u, 0u);                            /* 0x143EC4 clr.w -(a0) */
    wr16(m, a0 - 4u, 0u);                            /* 0x143EC6 */
    wr16(m, a0 - 6u, w);                             /* 0x143EC8 move.w #$34,-(a0) */
    wr16(m, a0 - 8u, x);                             /* 0x143ECC move.w #$6f,-(a0) */
    wr16(m, a0 - 10u, y);                            /* 0x143ED0 move.w #$77,-(a0) */
    wr16(m, a0 - 12u, 0u);                           /* 0x143ED4 */
    wr16(m, a0 - 14u, 0u);                           /* 0x143ED6 */
    wr32(m, a0 - 18u, type);                         /* 0x143ED8 move.l #..,-(a0) */
    return a0 - 18u;
}

int Ea_143E84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x143E84 tst.w $34fe(a5) ; 0x143E88 beq.w $143e8e */
    if (rd16(m, a5 + 0x34FEu) != 0u) {
        r->a[7] = sp + 4u;                           /* 0x143E8C rts */
        return 0;
    }

    /* 0x143E8E..0x143EB6: push 1, 0, 0, 0, 0x1E, 0x50, 0xA0, 0x143F8B ;
     * jsr $12c348 ; lea.l $12(a7),a7 */
    push_word(m, r, 0x0001u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x001Eu);
    push_word(m, r, 0x0050u);
    push_word(m, r, 0x00A0u);
    push_long(m, r, 0x00143F8Bu);
    push_long(m, r, 0x143EB6u);
    if (Ea_12C348(m, r) != 0) return -1;
    r->a[7] += 18u;

    /* 0x143EBA tst.w $1cf0(a5) ; 0x143EBE beq.b $143ee6 */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        r->a[0] = rd32(m, a5 + 0x1D00u);             /* 0x143EC0 movea.l $1d00(a5),a0 */
        r->a[0] = push_rec(m, r->a[0], 0x00021D8Eu, 0x0077u, 0x006Fu, 0x0034u);
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 0x143EDE */
        wr32(m, a5 + 0x1D00u, r->a[0]);              /* 0x143EE2 */
    }

    /* 0x143EE6 tst.w $1cf0(a5) ; 0x143EEA beq.b $143f12 */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        r->a[0] = rd32(m, a5 + 0x1D00u);             /* 0x143EEC */
        r->a[0] = push_rec(m, r->a[0], 0x00021E3Au, 0x002Fu, 0x0027u, 0x0036u);
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 0x143F0A */
        wr32(m, a5 + 0x1D00u, r->a[0]);              /* 0x143F0E */
    }

    /* 0x143F12 tst.w $1cf0(a5) ; 0x143F16 beq.b $143f3e */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        r->a[0] = rd32(m, a5 + 0x1D00u);             /* 0x143F18 */
        r->a[0] = push_rec(m, r->a[0], 0x00021F3Eu, 0x00C7u, 0x007Fu, 0x0038u);
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 0x143F36 */
        wr32(m, a5 + 0x1D00u, r->a[0]);              /* 0x143F3A */
    }

    /* 0x143F3E is the next block's entry (this routine has no rts): the capture
     * stops there with F3_EXIT=143F3E, and A7 is back at the entry value. */
    r->a[7] = sp;
    return 0;
}
