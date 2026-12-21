/* ROM 0x0008C0: sample the player input ports 0x4A0002/3/7/12/17 into the
 * (previous,current) byte pairs at A5+0x138A..0x1395; when the cabinet flag
 * A5+0x1398 is set, the extra pairs are forced to 0xFFFF (tail 0x0008B8).
 *
 * cap.py 0008C0 N=20 F3_PORTS=1 F3_NOIRQ=1 F3_POKE8=411398=0  (ports are MMIO)
 * ROM 0x00090C: Ghidra's separate entry for the straight-line block starting at the ori.b #$f8,d0 of the 0x4A0017 sample (0x00090C-0x0009CF) inside this routine (covered by this translation).
 */
#include "kk_auto.h"

static void setb(uint32_t *d, uint8_t v) { *d = (*d & 0xFFFFFF00u) | v; }

int Kk_0008C0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint8_t b0, b1;

    r->a[0] = a5 + 0x138Au;                                   /* 0x0008C0 lea $138a(a5),a0 */
    r->a[1] = a5 + 0x138Cu;                                   /* 0x0008C4 lea $138c(a5),a1 */
    r->a[2] = a5 + 0x138Eu;                                   /* 0x0008C8 lea $138e(a5),a2 */
    r->a[3] = a5 + 0x1390u;                                   /* 0x0008CC lea $1390(a5),a3 */

    wr8(m, r->a[0], rd8(m, r->a[0] + 1u));                    /* 0x0008D0 move.b 1(a0),(a0) */
    b0 = (uint8_t)(rd8(m, 0x4A0002u) & 0x10u);                /* 0x0008D4..0x0008DA */
    b1 = (uint8_t)(rd8(m, 0x4A0003u) & 0x07u);                /* 0x0008DE..0x0008E4 */
    b1 = (uint8_t)(b1 + b1);                                  /* 0x0008E8 add.b d1,d1 */
    b0 = (uint8_t)(b0 | b1);                                  /* 0x0008EA */
    b0 = (uint8_t)(b0 << 3);                                  /* 0x0008EC asl.b #3,d0 */
    b1 = (uint8_t)(rd8(m, 0x4A0007u) & 0x0Fu);                /* 0x0008EE..0x0008F4 */
    b0 = (uint8_t)(b0 | b1);                                  /* 0x0008F8 */
    wr8(m, r->a[0] + 1u, b0);                                 /* 0x0008FA */

    wr8(m, r->a[2], rd8(m, r->a[2] + 1u));                    /* 0x0008FE move.b 1(a2),(a2) */
    b0 = (uint8_t)((rd8(m, 0x4A0017u) & 0x07u) | 0xF8u);      /* 0x000902..0x00090C */
    wr8(m, r->a[2] + 1u, b0);                                 /* 0x000910 */
    setb(&r->d[0], b0);
    setb(&r->d[1], b1);

    if (rd8(m, a5 + 0x1398u) != 0u &&                         /* 0x000914 tst.b $1398(a5) ; beq */
        rd8(m, a5 - 0x7EF5u) != 0u)                           /* 0x00091A tst.b -$7ef5(a5) ; bne $8b8 */
        goto L_8B8;

    wr8(m, r->a[1], rd8(m, r->a[1] + 1u));                    /* 0x000920 move.b 1(a1),(a1) */
    b0 = (uint8_t)((rd8(m, 0x4A0002u) & 0x20u) << 2);         /* 0x000924..0x00092E */
    b1 = (uint8_t)(rd8(m, 0x4A0003u) & 0x70u);                /* 0x000930..0x000936 */
    b0 = (uint8_t)(b0 | b1);                                  /* 0x00093A */
    b1 = (uint8_t)((rd8(m, 0x4A0007u) & 0xF0u) >> 4);         /* 0x00093C..0x000946 */
    b0 = (uint8_t)(b0 | b1);                                  /* 0x000948 */
    wr8(m, r->a[1] + 1u, b0);                                 /* 0x00094A */

    wr8(m, r->a[3], rd8(m, r->a[3] + 1u));                    /* 0x00094E move.b 1(a3),(a3) */
    b0 = (uint8_t)((rd8(m, 0x4A0012u) & 0x07u) | 0xF8u);      /* 0x000952..0x00095C */
    wr8(m, r->a[3] + 1u, b0);                                 /* 0x000960 */
    setb(&r->d[0], b0);
    setb(&r->d[1], b1);

    r->a[1] = a5 + 0x1392u;                                   /* 0x000964 lea $1392(a5),a1 */
    r->a[3] = a5 + 0x1394u;                                   /* 0x000968 lea $1394(a5),a3 */
    if (rd8(m, a5 + 0x1398u) != 0u)                           /* 0x00096C tst.b ; bne.w $8b8 */
        goto L_8B8;

    wr8(m, r->a[1], rd8(m, r->a[1] + 1u));                    /* 0x000974 move.b 1(a1),(a1) */
    b0 = (uint8_t)(rd8(m, 0x4A0002u) & 0x40u);                /* 0x000978..0x00097E */
    b0 = (uint8_t)(b0 + b0);                                  /* 0x000982 add.b d0,d0 */
    b1 = (uint8_t)((rd8(m, 0x4A0012u) & 0x07u) << 4);         /* 0x000984..0x00098E */
    b0 = (uint8_t)(b0 | b1);                                  /* 0x000990 */
    b1 = (uint8_t)(rd8(m, 0x4A0017u) & 0x0Fu);                /* 0x000992..0x000998 */
    b0 = (uint8_t)(b0 | b1);                                  /* 0x00099C */
    wr8(m, r->a[1] + 1u, b0);                                 /* 0x00099E */

    wr8(m, r->a[3], rd8(m, r->a[3] + 1u));                    /* 0x0009A2 move.b 1(a3),(a3) */
    b0 = (uint8_t)(rd8(m, 0x4A0002u) & 0x80u);                /* 0x0009A6..0x0009AC */
    b1 = (uint8_t)(rd8(m, 0x4A0012u) & 0x70u);                /* 0x0009B0..0x0009B6 */
    b0 = (uint8_t)(b0 | b1);                                  /* 0x0009BA */
    b1 = (uint8_t)((rd8(m, 0x4A0017u) & 0xF0u) >> 4);         /* 0x0009BC..0x0009C6 */
    b0 = (uint8_t)(b0 | b1);                                  /* 0x0009C8 */
    wr8(m, r->a[3] + 1u, b0);                                 /* 0x0009CA */
    setb(&r->d[0], b0);
    setb(&r->d[1], b1);
    r->a[7] += 4u;                                            /* 0x0009CE rts */
    return 0;

L_8B8:
    /* 0x0008B8 (no capture reaches it yet, not counted): mark the unused
     * input pairs (A1),(A3) as 0xFFFF. Verified by the earlier unpoked
     * capture (1398=0xFF path, 20/20 bit-exact). */
    r->d[0] = 0xFFFFFFFFu;                                    /* 0x0008B8 moveq #-1,d0 */
    wr16(m, r->a[1], 0xFFFFu);                                /* 0x0008BA move.w d0,(a1) */
    wr16(m, r->a[3], 0xFFFFu);                                /* 0x0008BC move.w d0,(a3) */
    r->a[7] += 4u;                                            /* 0x0008BE rts */
    return 0;
}
