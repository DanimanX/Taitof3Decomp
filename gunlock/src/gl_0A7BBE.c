/* ROM 0x0A7BBE: spawn scheduler - bumps the counter at 0x40F04C and, while the entry index at 0x40F04E is < 30 and the counter has reached the word threshold at 0xAA208(index), spawns the object pointed to by the long at 0xAA1CC(index*2) via 0x001638, then advances the index by 2. */
#include "gl_auto.h"

int Gl_0A7BBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp  = r->a[7];
    uint32_t d0, d1, d2, idx, thr;

    /* 0x0A7BBE  move.w $40f04c.l,d0  (move.w to Dn zero-extends the high word) */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, 0x0040F04Cu);
    /* 0x0A7BC4  addq.w #$1,d0        (only the low word changes) */
    d0 = (d0 & 0xFFFF0000u) | ((d0 + 1u) & 0xFFFFu);
    r->d[0] = d0;
    /* 0x0A7BC6  lea.l $aa208.l,a0    (word threshold table) */
    r->a[0] = 0x000AA208u;

    /* 0x0A7BCC  cmpi.w #$1e,$40f04e.l   0x0A7BD4 bcc.w $a7c04 (unsigned >=) */
    idx = rd16(m, 0x0040F04Eu);
    if (idx >= 0x1Eu)
        goto done;

    /* 0x0A7BD8  move.w $40f04e.l,d1 */
    d1 = idx;
    r->d[1] = d1;

    /* 0x0A7BDE  cmp.w (a0,d1.w),d0      0x0A7BE2 bcs.w $a7c04 (unsigned <) */
    thr = rd16(m, 0x000AA208u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1);
    if ((d0 & 0xFFFFu) < thr)
        goto done;

    /* 0x0A7BE6  lea.l $aa1cc.l,a0       (long pointer table) */
    r->a[0] = 0x000AA1CCu;
    /* 0x0A7BEC  move.l (a0,d1.w*2),d2   (scale 2: index steps by 2 -> stride 4) */
    d2 = rd32(m, 0x000AA1CCu + ((uint32_t)(int32_t)(int16_t)(uint16_t)d1) * 2u);
    r->d[2] = d2;

    /* 0x0A7BF0  move.l d2,-(a7) */
    push_long(m, r, d2);
    /* 0x0A7BF2  move.w #$1,-(a7) */
    push_word(m, r, 1u);
    /* 0x0A7BF6  jsr $1638.l             (callee pops its own return address) */
    push_long(m, r, 0x000A7BFCu);
    Gl_001638(m, r);

    /* 0x0A7BFC  addq.l #$6,a7           (drop the two argument slots) */
    r->a[7] += 6u;
    /* 0x0A7BFE  addq.w #$2,$40f04e.l    (advance the entry index) */
    wr16(m, 0x0040F04Eu, (uint16_t)(rd16(m, 0x0040F04Eu) + 2u));

done:
    /* 0x0A7C04  move.w d0,$40f04c.l     (D0 here is the callee's D0 on the call path) */
    wr16(m, 0x0040F04Cu, (uint16_t)r->d[0]);
    /* 0x0A7C0A  rts */
    r->a[7] = sp + 4u;
    return 0;
}
