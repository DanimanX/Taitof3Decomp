/* ROM 0x000E26: task body resumed after a yield. D0 < 0 goes back to
 * 0x000DF6 (outside this entry, not captured); otherwise the round counter
 * A5-0x3274 is bumped, the stage byte A5-0x326B set to 3, the state snapshot
 * 0x0015FC copied, and task 0xB64A created through Line-A 0xA011; then the
 * body yields with Line-A 0xA010 (argument 1). The capture's post state is
 * taken at that yield. */
#include "bb_auto.h"

/* ROM 0x0EA2BC -> Bb_0E9812: Line-A 0xA011 task create (same model as
 * bb_000790.c). The 68020 exception frame is SR, PC, 0x0028, then the pushed
 * arguments from A6+0xC; the dispatcher saves D0/A0 in A6-8/A6-4. */
static int h_a011(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame, sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0E9812(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_000E26(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[7] += 2u;                             /* 0x000E26 addq.l #$2,a7 */
    if ((int32_t)r->d[0] < 0)                  /* 0x000E28 tst.l d0 ; 0x000E2A bmi.w 0x000DF6 */
        return -1;                             /* leaves the routine (0x000DF6), no capture */
    wr16(m, a5 - 0x3274u, (uint16_t)(rd16(m, a5 - 0x3274u) + 1u)); /* 0x000E2E */
    wr8(m, a5 - 0x326Bu, 3u);                  /* 0x000E32 move.b #$3,-$326b(a5) */
    push_long(m, r, 0x000E3Eu);                /* 0x000E38 bsr 0x0015FC */
    Bb_0015FC(m, r);
    push_word(m, r, 4u);                       /* 0x000E3C move.w #$4,-(a7) */
    push_word(m, r, 1u);                       /* 0x000E40 move.w #$1,-(a7) */
    push_long(m, r, 0x0000B64Au);              /* 0x000E44 pea $b64a */
    if (h_a011(m, r, 0x000E4Cu) < 0)           /* 0x000E4A dc.w $a011 */
        return -1;
    r->a[7] += 8u;                             /* 0x000E4E addq.l #$8,a7 */
    push_word(m, r, 1u);                       /* 0x000E50 move.w #$1,-(a7) */
    /* 0x000E54 dc.w $a010 -> task yield; the capture's post state is here. */
    return 0;
}
