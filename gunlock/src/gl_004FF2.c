/* ROM 0x004FF2: draw the two-digit continue countdown (D7 high word) into the text layer at A0+0x82, clear A5-0x7F38, and yield via 0x0014F2. */
#include "gl_auto.h"

int Gl_004FF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                /* 0x004FF2 swap d7 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4000u;                /* 0x004FF4 move.w #$4000, d1 */
    r->a[0] += 0x82u;                                           /* 0x004FF8 lea.l $82(a0), a0 */

    if ((uint16_t)r->d[7] == 0x000Au) {                         /* 0x004FFC cmpi.w #$a, d7 ; 0x005000 beq.b $5014 */
        push_long(m, r, 0x0000501Au);                           /* 0x005014 jsr $24c2.l (inline "10") */
        if (Gl_0024C2(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x00005008u);                           /* 0x005002 jsr $24c2.l (inline "0") */
        if (Gl_0024C2(m, r) < 0)
            return -1;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[7];   /* 0x00500A move.b d7, d0 */
        push_long(m, r, 0x00005012u);                           /* 0x00500C jsr $24e6.l */
        if (Gl_0024E6(m, r) < 0)
            return -1;
    }

    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                /* 0x00501E swap d7 */
    wr16(m, a5 - 0x7F38u, 0u);                                  /* 0x005020 clr.w -$7f38(a5) */

    push_word(m, r, 1u);                                        /* 0x005024 move.w #$1, -(a7) */
    push_long(m, r, 0x0000502Eu);                               /* 0x005028 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x0000502Eu)
        return 0;

    /* 0x00502E..0x005376 (no capture reaches it yet, not counted) */
    return -1;
}
