/* ROM 0x03A93C: check flags at A5-0x34EE, conditionally call Gl_00B7D2 twice with different offsets, clamp D1, and return pointer to A5-0x34EC or A5-0x33EC */
#include "gl_auto.h"

int Gl_03A93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t a1 = r->a[1];

    /* 0x03A93C move.b -$34ee(a5), d4 */
    d4 = (d4 & 0xFFFFFF00u) | rd8(m, a5 - 0x34EEu);

    if (d4 == 0) goto L_03A976; /* 0x03A940 beq.b */

    /* 0x03A942 btst.b #$1, d4 */
    if (!((d4 >> 1) & 1)) goto L_03A976; /* 0x03A946 beq.b */

    /* 0x03A948 btst.b #$0, d4 */
    if (!((d4 >> 0) & 1)) goto L_03A97C; /* 0x03A94C beq.b */

    /* 0x03A94E movem.w d0-d1, -(a7) */
    sp -= 4u;
    wr16(m, sp, d0 & 0xFFFFu);
    wr16(m, sp + 2u, d1 & 0xFFFFu);
    r->a[7] = sp;

    /* 0x03A952 movem.w -$34c8(a5), d2-d3 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a5 - 0x34C8u);
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a5 - 0x34C8u + 2u);

    /* 0x03A958 jsr $b7d2.l */
    push_long(m, r, 0x03A95Eu);
    Gl_00B7D2(m, r);
    sp = r->a[7];
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3]; d4 = r->d[4];
    a1 = r->a[1];

    /* 0x03A95E move.w d1, d4 */
    d4 = (d4 & 0xFFFF0000u) | (d1 & 0xFFFFu);

    /* 0x03A960 movem.w (a7)+, d0-d1 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, sp);
    sp += 2u;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, sp);
    sp += 2u;
    r->a[7] = sp;

    /* 0x03A964 movem.w -$33c8(a5), d2-d3 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a5 - 0x33C8u);
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a5 - 0x33C8u + 2u);

    /* 0x03A96A jsr $b7d2.l */
    push_long(m, r, 0x03A970u);
    Gl_00B7D2(m, r);
    sp = r->a[7];
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3]; d4 = r->d[4];
    a1 = r->a[1];

    /* 0x03A970 cmp.w d4, d1 */
    /* 0x03A972 bls.b $3a97c */
    if ((uint16_t)d1 <= (uint16_t)d4) goto L_03A97C;

    /* 0x03A974 move.w d4, d1 */
    d1 = (d1 & 0xFFFF0000u) | (d4 & 0xFFFFu);

L_03A976:
    /* 0x03A976 lea.l -$34ec(a5), a1 */
    a1 = a5 - 0x34ECu;
    /* 0x03A97A rts */
    sp += 4u;
    goto L_return;

L_03A97C:
    /* 0x03A97C lea.l -$33ec(a5), a1 */
    a1 = a5 - 0x33ECu;
    /* 0x03A980 rts */
    sp += 4u;

L_return:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
    r->a[1] = a1;
    r->a[7] = sp;
    return 0;
}
