/* ROM 0x04DA8A: dead loop task (unrelocated calls $12BC1E data and $002AE0 mid-entry) polling Pb_04DC94 across D7+1 frames. */
#include "pb_auto.h"

static void trap_frame_04DA8A(const f3mem_t *m, f3regs_t *r, uint16_t vec_off, uint32_t ret_pc, uint32_t handler_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, vec_off);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = handler_pc;
}

static int call_2ae0_04DA8A(const f3mem_t *m, f3regs_t *r, uint16_t w0, uint16_t w1,
                            uint16_t w2, uint16_t w3, uint16_t w4, uint32_t ptr, uint32_t ret_pc)
{
    push_word(m, r, w0);
    push_word(m, r, w1);
    push_word(m, r, w2);
    push_word(m, r, w3);
    push_word(m, r, w4);
    push_long(m, r, ptr);
    push_long(m, r, ret_pc);
    r->pc = 0x00002AE0u;
    return 0;
}

int Pb_04DA8A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;
    uint8_t d6b;

    switch (r->pc) {
    case 0x0004DA8Cu: goto L_04DA8C;
    case 0x0004DA92u: goto L_04DA92;
    case 0x0004DAC6u: goto L_04DAC6;
    case 0x0004DAEAu: goto L_04DAEA;
    case 0x0004DB0Eu: goto L_04DB0E;
    case 0x0004DB32u: goto L_04DB32;
    case 0x0004DB36u: goto L_04DB36;
    default: break;
    }

L_04DA8A:
    trap_frame_04DA8A(m, r, 0x0094u, 0x0004DA8Cu, 0x00001108u); /* 0x04DA8A trap #$5 */
    return 0;

L_04DA8C:
    push_long(m, r, 0x0004DA92u);                   /* 0x04DA8C jsr $12bc1e.l ($12bc1e holds ROM data) */
    r->pc = 0x0012BC1Eu;
    return 0;

L_04DA92:
    r->a[0] = 0x001687AAu;                          /* 0x04DA92 lea.l $1687aa.l, a0 */
    if (rd16(m, 0x001FFFFEu) == 1u) {               /* 0x04DA98..0x04DAA0 cmpi.w #$1, $1ffffe.l ; beq.w $4daaa (impossible: ROM 0x1FFFFE is 0x0003) */
        goto L_04DAAA;
    }
    r->a[0] = 0x00168980u;                          /* 0x04DAA4 lea.l $168980.l, a0 */
L_04DAAA:
    return call_2ae0_04DA8A(m, r, 0x0000u, 0x019Fu, 0x0010u, 0x0030u, 0x0000u, r->a[0], 0x0004DAC6u); /* 0x04DAAA..0x04DAC0 push args & jsr $2ae0.l */

L_04DAC6:
    r->a[7] += 0x0Eu;                               /* 0x04DAC6 lea.l $e(a7), a7 */
    return call_2ae0_04DA8A(m, r, 0x0000u, 0x01A0u, 0x0020u, 0x00B0u, 0x0000u, 0x001686E4u, 0x0004DAEAu); /* 0x04DACA..0x04DAE4 push args & jsr $2ae0.l */

L_04DAEA:
    r->a[7] += 0x0Eu;                               /* 0x04DAEA lea.l $e(a7), a7 */
    return call_2ae0_04DA8A(m, r, 0x0000u, 0x01A0u, 0x0020u, 0x0030u, 0x0000u, 0x001685E6u, 0x0004DB0Eu); /* 0x04DAEE..0x04DB08 push args & jsr $2ae0.l */

L_04DB0E:
    r->a[7] += 0x0Eu;                               /* 0x04DB0E lea.l $e(a7), a7 */
    return call_2ae0_04DA8A(m, r, 0x0000u, 0x01A1u, 0x00A8u, 0x0068u, 0x0000u, 0x0015F196u, 0x0004DB32u); /* 0x04DB12..0x04DB2C push args & jsr $2ae0.l */

L_04DB32:
    r->a[7] += 0x0Eu;                               /* 0x04DB32 lea.l $e(a7), a7 */
L_04DB36:
    d6b = (uint8_t)r->d[6];
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((d6b & 0x80u) ? 0x0008u : 0u) | (d6b == 0u ? 0x0004u : 0u));
    if (d6b == 0u) {                                /* 0x04DB36..0x04DB38 tst.b d6 ; bne.b $4db46 */
        push_long(m, r, r->d[7]);                   /* 0x04DB3A movem.l d6-d7, -(a7) */
        push_long(m, r, r->d[6]);
        push_long(m, r, 0x0004DB42u);               /* 0x04DB3E bsr.w $4dc94 */
        if (Pb_04DC94(m, r) < 0) {
            return -1;
        }
        r->d[6] = rd32(m, r->a[7]);                 /* 0x04DB42 movem.l (a7)+, d6-d7 */
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);       /* 0x04DB46 dbra d7, $4da8a */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_04DA8A;
    }
    r->pc = rd32(m, r->a[7]);                       /* 0x04DB4A rts */
    r->a[7] += 4u;
    return 0;
}
