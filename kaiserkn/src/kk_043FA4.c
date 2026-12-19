/* ROM 0x043FA4: mirror-fill a sprite tile row: for each of D7 rows, compute a
 * signed offset D1 = D4 - D3 (clamped to [-1, D5]), then fill D6 cells between
 * D3 and D6-1 with a tile index from the table at A3 and a flag byte at +0x388. */
#include "kk_auto.h"

int Kk_043FA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3], a4 = r->a[4];
    uint32_t d1 = 0, d2 = 0, d3, d4, d5, d6;
    uint16_t d7;
    int16_t  d1s;
    uint32_t a0 = 0;

    /* 0x043FA4: loop entry */
loop_entry:
    d1 = r->d[1]; d3 = r->d[3]; d4 = r->d[4]; d5 = r->d[5];
    d6 = r->d[6]; d7 = (uint16_t)r->d[7];

    /* 0x043FA4  cmp.w d4, d1 */
    d1s = (int16_t)d1;
    if (d1s <= (int16_t)d4) {
        /* 0x043FB0  moveq #$ff, d1 */
        d1 = 0xFFFFFFFFu;
        goto clamp_done;
    } else {
        /* 0x043FA8  move.w #$e0, d1 */
        d1 = (uint32_t)(int32_t)(int16_t)0x00E0;
    }
clamp_done:
    /* 0x043FC8  cmp.w d3, d1 */
    d1s = (int16_t)d1;
    if (d1s == (int16_t)d3) {
        /* 0x04401E  subq.w #1, d6 */
        d6 = (d6 - 1u) & 0xFFFFFFFFu;
        /* 0x044020  addq.l #2, a4 */
        a4 += 2u;
        goto dbra_check;
    }
    if (d1s < (int16_t)d3) {
        /* ---- negative direction ---- */
        /* 0x043FF6  move.w (a4)+, d2 */
        d2 = (uint32_t)(int32_t)(int16_t)rd16(m, a4);
        a4 += 2u;
        /* 0x043FF8  move.w d6, d0 */
        /* 0x043FFA  sub.w d3, d0 */
        d2 = (d6 - d3) & 0xFFFFu;
        /* 0x043FFC  lea.l $2(a2, d3.w), a0  [scale 2] */
        a0 = a2 + 2u * d3 + 2u;

        /* 0x044000: inner loop (negative) */
        for (;;) {
            /* 0x044000  move.w d0, -(a0) */
            wr16(m, a0 - 2u, (uint16_t)d2);
            /* 0x044002  addq.w #1, d0 */
            d2 = (d2 + 1u) & 0xFFFFu;
            /* 0x044004  move.b d2, $388(a0) */
            wr8(m, a0 + 0x388u, (uint8_t)d2);
            /* 0x044008  move.w (a3, d2.w * 2), $1c4(a0) */
            wr16(m, a0 + 0x1C4u, rd16(m, a3 + 2u * d2));
            /* 0x04400E  subq.w #1, d3 */
            d3 = (d3 - 1u) & 0xFFFFu;
            /* 0x044010  cmp.w d1, d3 */
            if ((int16_t)d3 == (int16_t)d1) break;
            /* 0x044012  bne.b $44000 */
        }
        /* 0x044014  subq.w #1, d6 */
        d6 = (d6 - 1u) & 0xFFFFFFFFu;
        goto dbra_check;
    } else {
        /* ---- positive direction ---- */
        /* 0x043FCE  move.w (a4)+, d2 */
        d2 = (uint32_t)(int32_t)(int16_t)rd16(m, a4);
        a4 += 2u;
        /* 0x043FD0  move.w d6, d0 */
        /* 0x043FD2  sub.w d3, d0 */
        d2 = (d6 - d3) & 0xFFFFu;
        /* 0x043FD4  lea.l (a2, d3.w * 2), a0 */
        a0 = a2 + 2u * d3;

        /* 0x043FD8: inner loop (positive) */
        for (;;) {
            /* 0x043FD8  move.b d2, $388(a0) */
            wr8(m, a0 + 0x388u, (uint8_t)d2);
            /* 0x043FDC  move.w (a3, d2.w * 2), $1c4(a0) */
            wr16(m, a0 + 0x1C4u, rd16(m, a3 + 2u * d2));
            /* 0x043FE2  move.w d0, (a0)+ */
            wr16(m, a0, (uint16_t)d2);
            a0 += 2u;
            /* 0x043FE4  subq.w #1, d0 */
            d2 = (d2 - 1u) & 0xFFFFu;
            /* 0x043FE6  addq.w #1, d3 */
            d3 = (d3 + 1u) & 0xFFFFu;
            /* 0x043FE8  cmp.w d1, d3 */
            if ((int16_t)d3 == (int16_t)d1) break;
            /* 0x043FEA  bne.b $43FD8 */
        }
        /* 0x043FEC  subq.w #1, d6 */
        d6 = (d6 - 1u) & 0xFFFFFFFFu;
    }

dbra_check:
    /* 0x043FEE  dbra d7, $43FBA */
    d7 = (uint16_t)(d7 - 1u);
    if (d7 != 0xFFFFu) {
        /* 0x043FBA  move.l (a4)+, d1 */
        d1 = rd32(m, a4);
        a4 += 4u;
        /* 0x043FBC  sub.l a1, d1 */
        d1 = (d1 - r->a[1]) & 0xFFFFFFFFu;
        /* 0x043FBE  divs.w (a4)+, d1 */
        {
            int32_t dividend = (int32_t)d1;
            int16_t divisor  = (int16_t)rd16(m, a4);
            a4 += 2u;
            if (divisor == 0) {
                /* 0x043FC0  bvs.b $43FB6 -> 0x043FF2 bra.w $4402A */
                goto done;
            }
            {
                int32_t quotient  = dividend / divisor;
                int32_t remainder = dividend % divisor;
                if (quotient > 32767 || quotient < -32768) {
                    /* overflow: D1 unchanged, V set */
                    goto overflow;
                }
                d1 = ((uint32_t)(uint16_t)remainder << 16) | (uint32_t)(uint16_t)quotient;
            }
        }
        /* 0x043FC2  add.w d4, d1 */
        d1 = (d1 + d4) & 0xFFFFFFFFu;
        /* 0x043FC4  cmp.w d5, d1 */
        if ((int16_t)d1 >= (int16_t)d5) {
            goto loop_entry;
        }
        /* 0x043FC6  bcc.b $43FA4 — not taken, fall through */
    }
    /* 0x04402A  rts */
done:
    r->d[0] = d2;
    r->d[1] = d1;
    r->d[2] = 0x41;
    r->d[3] = d3;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = 0;
    r->a[2] = a2;
    r->a[4] = a4;
    r->a[7] = r->a[7] + 4u;
    return 0;

overflow:
    /* 0x043FC0  bvs.b $43FB6 -> 0x043FF2 bra.w $4402A */
    r->d[0] = d2;
    r->d[1] = d1;
    r->d[2] = 0x41;
    r->d[3] = d3;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = 0;
    r->a[2] = a2;
    r->a[4] = a4;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
