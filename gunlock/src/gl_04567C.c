/* ROM 0x04567C: sub-state of the first shadow handler; it counts the A4+0x282
 * timer down and, while it is still positive, runs the shared 0x045638 tail of
 * the parent handler (publish A4+0x28C/0x290 from A4+8/+0xC, -0x2800/+0xE00). */
#include "gl_auto.h"

/* ROM 0x0B562A: sound/flag probe (tst.b A5-0x5D1C / A5-0x5D50 / A5-0x5CF7);
 * it only sets condition codes, so nothing but the rts is modelled. */
static void sub_B562A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                    /* 0x0B563C rts */
}

int Gl_04567C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x0282u) - 1u);               /* 0x04567C subq.w #$1,$282(a4) */

    wr16(m, a4 + 0x0282u, w);
    if ((w & 0x8000u) == 0u) {                                        /* 0x045680 bpl.b $45638 */
        /* 0x045638 (the parent handler's tail, reached by the branch). */
        r->d[0] = rd32(m, a4 + 0x08u);                                /* 0x045638 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[0] -= 0x00002800u;                                       /* 0x04563E subi.l #$2800,d0 */
        r->d[1] += 0x00000E00u;                                       /* 0x045644 addi.l #$e00,d1 */
        wr32(m, a4 + 0x028Cu, r->d[0]);                               /* 0x04564A movem.l d0-d1,$28c(a4) */
        wr32(m, a4 + 0x0290u, r->d[1]);
        r->a[7] += 4u;                                                /* 0x045650 rts */
        return 0;
    }

    /* 0x045682: the timer expired (no capture reaches it yet). */
    wr32(m, a4 + 0x0288u, 0x0004569Au);
    wr16(m, a4 + 0x0282u, 0u);
    push_word(m, r, 0x0031u);                                         /* 0x04568E move.w #$31,-(a7) */
    push_long(m, r, 0x045698u);                                       /* 0x045692 jsr $b562a.l */
    sub_B562A(m, r);
    r->a[7] += 2u;                                                    /* 0x045698 addq.l #$2,a7 */
    return -1;                                                        /* falls into 0x04569A (no capture reaches it yet, not counted) */
}
