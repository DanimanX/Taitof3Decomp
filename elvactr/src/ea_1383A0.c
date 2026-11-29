/* ROM 0x1383A0: two per-frame countdown steps on the A4 object.
 *
 * While the mode byte at A5-0x6105 has bit 0 set and the signed word at
 * A5-0x842 is negative, decrement the timer at A4+0x38; when it expires, run
 * Ea_13840E (ROM 0x13840E) with D0 = A4+0x34 and D1 = word at A5-0x7F4, then
 * bump A4+0x34, store its D1/D2 results into A4+0x36/+0x38 and add D3 to
 * A4+0x32.  With bit 1 of the same byte and a negative word at A5+0x9A the
 * identical sequence runs on A4+0x3E/+0x40/+0x42/+0x3C seeded from A5+0xE8.
 * No stack frame: the single bsr is balanced, so the rts only pops the PC. */
#include "ea_auto.h"

int Ea_1383A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp0 = r->a[7];
    uint16_t v;

    /* 0x1383A0 btst.b #0,-$6105(a5) ; 0x1383A6 beq ; 0x1383AA tst.w -$842(a5)
     * ; 0x1383AE bge */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u &&
        (int16_t)rd16(m, a5 - 0x0842u) < 0) {
        /* 0x1383B2 subq.w #1,$38(a4) ; 0x1383B6 bgt */
        v = (uint16_t)(rd16(m, a4 + 0x0038u) - 1u);
        wr16(m, a4 + 0x0038u, v);
        if ((int16_t)v <= 0) {
            /* 0x1383BA move.w -$7f4(a5),d1 ; 0x1383BE move.w $34(a4),d0 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x07F4u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0034u);

            /* 0x1383C2 bsr.w $13840e */
            push_long(m, r, 0x1383C6u);
            (void)Ea_13840E(m, r);

            a4 = r->a[4];
            a5 = r->a[5];

            /* 0x1383C6 addq.w #1,$34(a4) */
            wr16(m, a4 + 0x0034u, (uint16_t)(rd16(m, a4 + 0x0034u) + 1u));
            /* 0x1383CA move.w d1,$36(a4) */
            wr16(m, a4 + 0x0036u, (uint16_t)(r->d[1] & 0xFFFFu));
            /* 0x1383CE move.w d2,$38(a4) */
            wr16(m, a4 + 0x0038u, (uint16_t)(r->d[2] & 0xFFFFu));
            /* 0x1383D2 add.w d3,$32(a4) */
            wr16(m, a4 + 0x0032u,
                 (uint16_t)(rd16(m, a4 + 0x0032u) + (uint16_t)(r->d[3] & 0xFFFFu)));
        }
    }

    /* 0x1383D6 btst.b #1,-$6105(a5) ; 0x1383DC beq ; 0x1383E0 tst.w $9a(a5)
     * ; 0x1383E4 bge */
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u &&
        (int16_t)rd16(m, a5 + 0x009Au) < 0) {
        /* 0x1383E8 subq.w #1,$42(a4) ; 0x1383EC bgt */
        v = (uint16_t)(rd16(m, a4 + 0x0042u) - 1u);
        wr16(m, a4 + 0x0042u, v);
        if ((int16_t)v <= 0) {
            /* 0x1383F0 move.w $e8(a5),d1 ; 0x1383F4 move.w $3e(a4),d0 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 + 0x00E8u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x003Eu);

            /* 0x1383F8 bsr.w $13840e */
            push_long(m, r, 0x1383FCu);
            (void)Ea_13840E(m, r);

            a4 = r->a[4];
            a5 = r->a[5];

            /* 0x1383FC addq.w #1,$3e(a4) */
            wr16(m, a4 + 0x003Eu, (uint16_t)(rd16(m, a4 + 0x003Eu) + 1u));
            /* 0x138400 move.w d1,$40(a4) */
            wr16(m, a4 + 0x0040u, (uint16_t)(r->d[1] & 0xFFFFu));
            /* 0x138404 move.w d2,$42(a4) */
            wr16(m, a4 + 0x0042u, (uint16_t)(r->d[2] & 0xFFFFu));
            /* 0x138408 add.w d3,$3c(a4) */
            wr16(m, a4 + 0x003Cu,
                 (uint16_t)(rd16(m, a4 + 0x003Cu) + (uint16_t)(r->d[3] & 0xFFFFu)));
        }
    }

    /* 0x13840C rts */
    r->a[7] = sp0 + 4u;
    return 0;
}
