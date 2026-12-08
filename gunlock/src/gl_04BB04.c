/* ROM 0x04BB04: tick the frame's $60(a4) word counter; when it goes negative, advance the
 * index at $62(a4) into the word table pointed to by $68(a4) (or clear $0(a4) when the
 * index runs past the table's count), reload D0-D2 from the frame, call 0x29EDC and
 * finally subtract the long at 0x4056AC from $0C(a4). */
#include "gl_auto.h"

int Gl_04BB04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t idx;
    uint16_t w;

    /* 0x04BB04  subq.w #$1,$60(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
    wr16(m, a4 + 0x60u, w);

    /* 0x04BB08  bpl.b $4bb22 : taken while the decremented counter is >= 0 (N clear) */
    if ((w & 0x8000u) == 0u)
        goto tick;

    /* 0x04BB0A  movea.l $68(a4),a0 : a0 = word table */
    r->a[0] = rd32(m, a4 + 0x68u);
    /* 0x04BB0E  move.w $62(a4),d0 : zero-extended word load */
    d0 = (uint32_t)rd16(m, a4 + 0x62u);
    /* 0x04BB12  addq.w #$1,d0 : only the low word changes (high word is zero) */
    d0 = (d0 + 1u) & 0xFFFFu;
    r->d[0] = d0;
    /* 0x04BB14  cmp.w (a0),d0 */
    /* 0x04BB16  bhi.b $4bb44 : unsigned d0 > table[0] -> index ran off the end */
    if (d0 > (uint32_t)rd16(m, r->a[0])) {
        wr16(m, a4 + 0x00u, 0u);            /* 0x04BB44  clr.w (a4) */
        r->a[7] = sp + 4u;                  /* 0x04BB46  rts */
        return 0;
    }
    wr16(m, a4 + 0x62u, (uint16_t)d0);      /* 0x04BB18  move.w d0,$62(a4) */
    /* 0x04BB1C  move.w (a0,d0.w*2),$60(a4) : .w index sign-extended, scale 2 */
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    wr16(m, a4 + 0x60u, rd16(m, r->a[0] + idx * 2u));

tick:
    /* 0x04BB22  movem.l $8(a4),d0-d2 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    /* 0x04BB28  moveq #$a,d3 */
    r->d[3] = 0x0000000Au;
    /* 0x04BB2A  move.w $62(a4),d5 */
    r->d[5] = (uint32_t)rd16(m, a4 + 0x62u);
    /* 0x04BB2E  subq.w #$1,d5 : word op, high word stays zero */
    r->d[5] = (uint32_t)(uint16_t)(r->d[5] - 1u);
    /* 0x04BB30  movea.l $64(a4),a0 */
    r->a[0] = rd32(m, a4 + 0x64u);
    /* 0x04BB34  jsr $29edc.l */
    push_long(m, r, 0x04BB3Au);
    Gl_029EDC(m, r);
    /* 0x04BB3A  move.l -$2954(a5),d0 : 0x408000 - 0x2954 = 0x4056AC */
    d0 = rd32(m, a5 - 0x2954u);
    r->d[0] = d0;
    /* 0x04BB3E  sub.l d0,$c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) - d0);
    /* 0x04BB42  rts */
    r->a[7] = sp + 4u;
    return 0;
}
