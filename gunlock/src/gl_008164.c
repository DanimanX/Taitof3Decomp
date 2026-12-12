/* ROM 0x008164: copy NUL-terminated byte strings from 0x7FA0 into 18 slots
 * walking A2/A0 down from 0x61C24A by 4 each pass: each string is stored one
 * byte per word (0x0200|b) at 0x80 stride by sub 0x1D72, with the word just
 * past the string cleared. All registers are saved/restored, so only the
 * addressed memory changes. */
#include "gl_auto.h"

/* 0x001D72: loop { b = (A1)+ ; D1 = (D1 & ~0xFF) | b ; if (b == 0) rts ;
 *            (W)D1 -> (A0) ; A0 += 0x80 }.  D1's high byte (0x02) survives
 * the byte move, so every stored word is 0x0200 | b. */
static void sub_001D72(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint8_t b = rd8(m, r->a[1]);                 /* 0x001D72 move.b (a1)+,d1 */
        r->a[1] += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint32_t)b;
        if (b == 0u) break;                          /* 0x001D74 beq.b $1d7e */
        wr16(m, r->a[0], (uint16_t)r->d[1]);         /* 0x001D76 move.w d1,(a0) */
        r->a[0] += 0x80u;                            /* 0x001D78 lea.l $80(a0),a0 */
    }
    r->a[7] += 4u;                                   /* 0x001D7E rts */
}

int Gl_008164(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t i;

    /* 0x008164 movem.l d0-d7/a0-a4,-(a7): 13 longs = 52 bytes.  The first
     * register of the list lands at the LOWEST address of the new frame
     * (capture: D0 at SP-52, the jsr return address lands at SP-56). */
    r->a[7] = sp - 52u;
    for (i = 0; i < 8u; i++) wr32(m, r->a[7] + 4u * i, r->d[i]);
    for (i = 0; i < 5u; i++) wr32(m, r->a[7] + 32u + 4u * i, r->a[i]);

    r->a[1] = 0x00007FA0u;                           /* 0x008168 lea.l $7fa0.l,a1 */
    r->d[7] = 0x00000011u;                           /* 0x00816E moveq #$11,d7 */
    r->a[0] = 0x0061C24Au;                           /* 0x008170 lea.l $61c24a.l,a0 */
    r->a[2] = r->a[0];                               /* 0x008176 lea.l (a0),a2 */
    r->d[1] = 0x00000200u;                           /* 0x008178 move.w #$200,d1 */

    for (;;) {
        uint8_t b;

        b = rd8(m, r->a[1]);                         /* 0x00817C tst.b (a1)+ */
        r->a[1] += 1u;
        if (b != 0u) {                               /* 0x00817E beq.b $8192 */
            r->a[1] -= 1u;                           /* 0x008180 subq.w #1,a1 */
            wr16(m, r->a[0], 0u);                    /* 0x008182 clr.w (a0) */
            r->a[0] += 0x80u;                        /* 0x008184 lea.l $80(a0),a0 */
            /* 0x008188 movea.l a1,a1 : no effect */
            push_long(m, r, 0x008190u);              /* 0x00818A jsr $1d72.l */
            sub_001D72(m, r);
            wr16(m, r->a[0], 0u);                    /* 0x008190 clr.w (a0) */
        }
        r->a[2] -= 4u;                               /* 0x008192 lea.l -$4(a2),a2 */
        r->a[0] = r->a[2];                           /* 0x008196 lea.l (a2),a0 */
        r->d[7] = r->d[7] - 1u;                      /* 0x008198 dbra d7,$817c */
        if (r->d[7] == 0xFFFFFFFFu) break;
    }

    /* 0x00819C movem.l (a7)+,d0-d7/a0-a4 */
    for (i = 0; i < 8u; i++) r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (i = 0; i < 5u; i++) r->a[i] = rd32(m, r->a[7] + 32u + 4u * i);
    r->a[7] = sp + 4u;                               /* 0x0081A0 rts */
    return 0;
}
