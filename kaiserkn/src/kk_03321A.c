/* ROM 0x03321A: AI distance check segment; exit to 0x030FBC if D2.w < 0x90, else pick move table entry via 0x001FF4 and enter 0x02AAB8 (which yields at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x001FF4: call Kk_001FFA, swap D0, and fall through into Kk_001FFA (returns to caller). */
static int helper_001FF4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x001FF4  jsr $1ffa(pc) */
    push_long(m, r, 0x00001FF8u);
    if (Kk_001FFA(m, r) != 0)
        return -1;
    /* 0x001FF8  swap d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
    /* fall through to 0x001FFA (pops caller's return address) */
    return Kk_001FFA(m, r);
}

/* ROM 0x02AAB8: save D0.w/D1.l/D4.l, swap D0, and enter 0x02AA22 -> 0x02A8A2 which yields 1 frame via jsr $A86. */
static int helper_02AAB8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x02AAB8  move.w d0, -(a7) */
    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
    /* 0x02AABA  move.l d1, -(a7) */
    push_long(m, r, r->d[1]);
    /* 0x02AABC  move.l d4, -(a7) */
    push_long(m, r, r->d[4]);
    /* 0x02AABE  swap d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
    /* 0x02AAC0  jsr $2aa22(pc) */
    push_long(m, r, 0x0002AAC4u);
    /* 0x02AA22  move.w d0, $58(a2) */
    wr16(m, r->a[2] + 0x58u, (uint16_t)(r->d[0] & 0xFFFFu));
    /* 0x02AA26  moveq #$8, d1 ; 0x02AA28  subq.w #$1, d1 ; 0x02AA2A  bmi.w $2a500 (never taken, d1=7) */
    r->d[1] = 7u;
    /* 0x02AA2E  jsr $2a8a2(pc) */
    push_long(m, r, 0x0002AA32u);
    /* 0x02A8A2  move.w #$1, -(a7) ; 0x02A8A6  jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_03321A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w;

    switch (r->pc) {
    case 0x0003321Au:
        goto L_03321A;
    default:
        return -1;
    }

L_03321A:
    /* 0x03321A  cmpi.w #$90, d2 ; 0x03321E  bcs.w $30fbc */
    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    if (d2w < 0x0090u) {
        r->pc = 0x00030FBCu;
        return 0;
    }
    /* 0x033222  jsr $1ff4.l */
    push_long(m, r, 0x00033228u);
    if (helper_001FF4(m, r) != 0)
        return -1;
    /* 0x033228  andi.w #$1, d0 */
    d0w = (uint16_t)(r->d[0] & 0x0001u);
    /* 0x03322C  lsl.w #$2, d0 */
    d0w = (uint16_t)(d0w << 2);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x03322E  movem.l $33282(pc, d0.w), a0  (ext=0x0050, PC=0x033232 -> table 0x033282) */
    r->a[0] = rd32(m, 0x00033282u + (uint32_t)(int32_t)(int16_t)d0w);
    /* 0x033234  lea.l $31df0.l, a1 */
    r->a[1] = 0x00031DF0u;
    /* 0x03323A  move.w (a1), d0 */
    d0w = rd16(m, r->a[1]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x03323C  swap d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
    /* 0x03323E  move.w (a0), d0 */
    d0w = rd16(m, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x033240  move.l #$900040, d1 */
    r->d[1] = 0x00900040u;
    /* 0x033246  move.l #$900050, d4 */
    r->d[4] = 0x00900050u;
    /* 0x03324C  jsr $2aab8.l */
    push_long(m, r, 0x00033252u);
    return helper_02AAB8(m, r);
}
