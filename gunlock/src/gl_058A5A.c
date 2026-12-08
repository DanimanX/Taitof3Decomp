/* ROM 0x058A5A: per-frame hit/position update of the object A4; this draft
 * covers the state reached by the capture ($ec != 0): the $ee countdown and
 * the D3 = ($ee - 0x40) & 0x7F delay slot. */
#include "gl_auto.h"

int Gl_058A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v, nv;

    /* 0x058A5A  tst.b $2d2(a4) ; 0x058A5E bne.b $58a64 */
    if (rd8(m, a4 + 0x02D2u) == 0u) {
        /* 0x058A60  st.b $2d2(a4) */
        wr8(m, a4 + 0x02D2u, 0xFFu);
    }

    /* 0x058A64  tst.b $ec(a4) ; 0x058A68 bne.w $58c8e */
    if (rd8(m, a4 + 0x00ECu) == 0u) {
        /* 0x058A6C..0x058AE4: the draw/aim path (jump table 0x58AF6, plus
         * 0x3C830 / 0x3A3B8 which are not translated): no capture reaches
         * it, so it is not modelled -> 0x058A6C */
        return -1;
    }

    /* 0x058C8E  tst.b $ec(a4) ; 0x058C92 bne.b $58ca0 */
    if (rd8(m, a4 + 0x00ECu) == 0u) {
        /* 0x058C94  st.b $ec(a4) ; 0x058C98 move.w #$140,d0
         * 0x058C9C move.w d0,$ee(a4) */
        wr8(m, a4 + 0x00ECu, 0xFFu);
        wr16(m, a4 + 0x00EEu, 0x0140u);
    }

    /* 0x058CA0  subq.w #1,$ee(a4) ; 0x058CA4 bhi.b $58cb6 */
    v = rd16(m, a4 + 0x00EEu);
    nv = (uint16_t)(v - 1u);
    wr16(m, a4 + 0x00EEu, nv);
    if (v == 0u || nv == 0u) {
        /* 0x058CA6  sf.b $ec(a4) ; 0x058CAA move.w #$4f,-(a7)
         * 0x058CAE jsr $b57d2.l ; 0x058CB4 addq.l #$2,a7 */
        wr8(m, a4 + 0x00ECu, 0x00u);
        push_word(m, r, 0x004Fu);
        push_long(m, r, 0x00058CB4u);
        if (Gl_0B57D2(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }

    /* 0x058CB6  move.w $ee(a4),d3 ; 0x058CBA subi.w #$40,d3 */
    nv = rd16(m, a4 + 0x00EEu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(uint16_t)(nv - 0x0040u);
    /* 0x058CBE  bmi.b $58d34 */
    if ((int16_t)(uint16_t)r->d[3] < 0) {
        /* 0x058D34  rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x058CC0  andi.w #$7f,d3 ; 0x058CC4 cmpi.w #$40,d3 ; 0x058CC8 bpl.b $58d34 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[3] & 0x0000007Fu);
    if (!((uint16_t)((uint16_t)r->d[3] - 0x0040u) & 0x8000u)) {
        /* 0x058D34  rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x058CCA..0x058E9E: the hit-flash / spawn path (0x58D48 needs 0x29E7E
     * and 0xB562A): no capture reaches it -> 0x058CCA */
    return -1;
}
