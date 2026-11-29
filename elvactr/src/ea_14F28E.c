/* ROM 0x14F28E: camera/layer sync tick -- D1 = word(A5+0x1BC6) - word(A5+0x3774);
 * shift it into the 3-word ring at A5+0x376C; if the long at A5+0x1BC4 changed,
 * set bit 0 of the A5+0x376A flags word and latch that long into A5+0x3772; shift
 * the flags word left by one, request A5+0x4DBA/0x4DBC refreshes and count
 * A5+0x3786 down while positive. A0 = A5+0x376C on return.
 *
 *   14F28E  move.w $1bc6(a5),d1 ; sub.w $3774(a5),d1
 *   14F296  move.l $1bc4(a5),d0 ; cmp.l $3772(a5),d0 ; beq.w 14F2AC
 *   14F2A2  ori.w #$1,$376a(a5) ; move.l d0,$3772(a5)
 *   14F2AC  lsl.w $376a(a5)
 *   14F2B0  lea $376c(a5),a0
 *   14F2B4  move.w $2(a0),$4(a0) ; move.w (a0),$2(a0) ; move.w d1,(a0)
 *   14F2C0  move.w #$1,$4dba(a5) ; move.w #$1,$4dbc(a5) ; move.w #$1,$4dba(a5)
 *   14F2D2  tst.w $3786(a5) ; ble.w 14F2DE ; subq.w #$1,$3786(a5)
 *   14F2DE  rts
 *
 * No callees, no movem. D0/D1/A0 are left as computed; every other register is
 * untouched. A5+0x376C is the newest-first ring slot; the ROM really stores 1 to
 * A5+0x4DBA twice around the A5+0x4DBC store.
 *
 * Sole caller: "jsr $14f28e.l" at 0x003844 in the top-level loop at 0x003834
 * (after jsr 14F1F0, before the "move.l -$60e6(a5),d0" task walk). In gameplay
 * the call does happen every frame (P_play5000 captures 10 natural pairs) but
 * the whole block it reads is zero there -- 0x1BC4/0x1BC6, 0x376A, the 0x376C
 * ring, 0x3772/0x3774 and 0x3786 -- so the ROM leaves D0=D1=0, copies zero
 * through the ring and only re-writes 1 over the 1 already at 0x4DBA/0x4DBC.
 * Capture recipe 14F28E therefore injects the call at hook 0105B8 and seeds the
 * block with F3_POKE32/F3_POKE16, in three runs: changed long + bit0 clear +
 * positive count (takes the ori.w, shifts 0x4->0xA, counts 5->4); equal long +
 * zero count (beq.w taken, no ori, no countdown); changed long + bit0 already
 * set + negative count 0x8000 (ori.w is a no-op, the signed ble keeps 0x8000). */
#include "ea_auto.h"

int Ea_14F28E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint32_t a0;

    /* 0x14F28E..0x14F292: D1.w = word(A5+0x1BC6) - word(A5+0x3774); high word kept */
    d1 = (uint16_t)(rd16(m, a5 + 0x1BC6u) - rd16(m, a5 + 0x3774u));
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    /* 0x14F296..0x14F29E: did the long at A5+0x1BC4 change since the latched copy? */
    d0 = rd32(m, a5 + 0x1BC4u);
    if (d0 != rd32(m, a5 + 0x3772u)) {
        wr16(m, a5 + 0x376Au, (uint16_t)(rd16(m, a5 + 0x376Au) | 0x0001u)); /* 0x14F2A2 ori.w #$1 */
        wr32(m, a5 + 0x3772u, d0);                                          /* 0x14F2A8 move.l */
    }

    /* 0x14F2AC: memory word shift left by one (no other operand) */
    wr16(m, a5 + 0x376Au, (uint16_t)(rd16(m, a5 + 0x376Au) << 1));

    /* 0x14F2B0..0x14F2BE: age the ring, then store D1.w as the newest entry */
    a0 = a5 + 0x376Cu;                                     /* 0x14F2B0 lea */
    wr16(m, a0 + 0x04u, rd16(m, a0 + 0x02u));              /* 0x14F2B4 */
    wr16(m, a0 + 0x02u, rd16(m, a0 + 0x00u));              /* 0x14F2BA */
    wr16(m, a0 + 0x00u, (uint16_t)d1);                     /* 0x14F2BE */

    /* 0x14F2C0..0x14F2CC: refresh requests; 0x4DBA is written twice in the ROM */
    wr16(m, a5 + 0x4DBAu, 1u);
    wr16(m, a5 + 0x4DBCu, 1u);
    wr16(m, a5 + 0x4DBAu, 1u);

    /* 0x14F2D2..0x14F2DA: signed countdown only while > 0 */
    if ((int16_t)rd16(m, a5 + 0x3786u) > 0)
        wr16(m, a5 + 0x3786u, (uint16_t)(rd16(m, a5 + 0x3786u) - 1u));

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                         /* 0x14F2DE rts pops the return PC */
    return 0;
}
