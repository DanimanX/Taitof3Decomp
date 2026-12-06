/* ROM 0x0D1D7A: advance the frame counter A5+0x6F1C and step through the
 * phase delay table at 0x0D1FAA indexed by A5+0x6F1E; when the delay expires,
 * load two sprite entries at 0x401448 via the region table at 0x0D1DC6 and
 * advance the phase; on a negative table entry, set A5+0x6F1F = 1.
 * Fix: the indirect jsr at 0x0D1DA8 pushes/pops its return address 0x0D1DAE the way the ROM does.
 * Fixed (stack compare): the indirect jsr ([$d1dc6,pc,d2.w*4]) at 0x0D1DA8 never pushed its return address 0x0D1DAE (push + a7+=4 around the dispatch)
 */
#include "bb_auto.h"

/* ROM 0x0D1E52: load sprite table fields into 0x401448 (+4/+0x24/+6/+0xA/+0x26/+0x2A). */
static void h_0D1E52(const f3mem_t *m, uint32_t a0, uint32_t d0)
{
    wr16(m, a0 + 0x04u, rd16(m, 0x000D1FD2u + d0 * 4u)); /* 0x0D1E52 */
    wr16(m, a0 + 0x24u, rd16(m, 0x000D1FD4u + d0 * 4u)); /* 0x0D1E5C */
    wr16(m, a0 + 0x06u, rd16(m, 0x000D201Au + d0 * 8u)); /* 0x0D1E66 */
    wr16(m, a0 + 0x0Au, rd16(m, 0x000D201Cu + d0 * 8u)); /* 0x0D1E70 */
    wr16(m, a0 + 0x26u, rd16(m, 0x000D201Eu + d0 * 8u)); /* 0x0D1E7A */
    wr16(m, a0 + 0x2Au, rd16(m, 0x000D2020u + d0 * 8u)); /* 0x0D1E84 */
}

int Bb_0D1D7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv2 = r->d[2], sv3 = r->d[3], sva0 = r->a[0];
    uint16_t cnt, d1, d2;
    uint32_t d0;

    wr32(m, sp - 20u, sv0); wr32(m, sp - 16u, sv1); wr32(m, sp - 12u, sv2); /* 0x0D1D7A movem.l d0-d3/a0,-(a7) */
    wr32(m, sp - 8u, sv3); wr32(m, sp - 4u, sva0);
    r->a[7] = sp - 20u;

    cnt = (uint16_t)(rd16(m, a5 + 0x6F1Cu) + 1u); /* 0x0D1D7E addq.w #1,$6f1c(a5) */
    wr16(m, a5 + 0x6F1Cu, cnt);
    d0 = rd8(m, a5 + 0x6F1Eu);                     /* 0x0D1D82-0x0D1D84 */
    d1 = rd16(m, 0x000D1FAAu + d0 * 2u);           /* 0x0D1D88 */
    if (d1 & 0x8000u) {                            /* 0x0D1D90-0x0D1D92 tst.w d1 ; bmi */
        /* 0x0D1DBA (no capture reaches it yet, not counted) */
        wr8(m, a5 + 0x6F1Fu, 1u);
    } else if ((int16_t)d1 <= (int16_t)cnt) {      /* 0x0D1D94-0x0D1D98 cmp.w $6f1c(a5),d1 ; bgt */
        uint32_t a0 = 0x00401448u;                 /* 0x0D1D9A lea $401448,a0 */

        d2 = rd16(m, 0x000FFFFEu);                 /* 0x0D1DA0-0x0D1DA2 */
        push_long(m, r, 0x000D1DAEu);              /* 0x0D1DA8 jsr ([$d1dc6,pc,d2.w*4]) return address */
        if (d2 == 1u) {
            /* 0x0D1DD6 (no capture reaches it yet, not counted) */
            wr16(m, a0 + 0x04u, rd16(m, 0x000D1FBAu + d0 * 4u));
            wr16(m, a0 + 0x24u, rd16(m, 0x000D1FBCu + d0 * 4u));
            wr16(m, a0 + 0x06u, rd16(m, 0x000D1FEAu + d0 * 8u));
            wr16(m, a0 + 0x0Au, rd16(m, 0x000D1FECu + d0 * 8u));
            wr16(m, a0 + 0x26u, rd16(m, 0x000D1FEEu + d0 * 8u));
            wr16(m, a0 + 0x2Au, rd16(m, 0x000D1FF0u + d0 * 8u));
        } else if (d2 == 0u || d2 == 2u || d2 == 3u) { /* 0x0D1E14 / 0x0D1E52 */
            h_0D1E52(m, a0, d0);
        } else {
            return -1;
        }
        r->a[7] += 4u;                             /* target rts pops the return address */
        wr16(m, a5 + 0x6F1Cu, 0u);                 /* 0x0D1DB0 */
        wr8(m, a5 + 0x6F1Eu, (uint8_t)(rd8(m, a5 + 0x6F1Eu) + 1u)); /* 0x0D1DB4 */
    }
    r->d[0] = sv0; r->d[1] = sv1; r->d[2] = sv2; r->d[3] = sv3; r->a[0] = sva0; /* 0x0D1DC0 movem.l (a7)+ */
    r->a[7] = sp + 4u;                             /* 0x0D1DC4 rts */
    return 0;
}
