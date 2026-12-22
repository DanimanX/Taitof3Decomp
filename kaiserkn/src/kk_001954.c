/* ROM 0x001954, 0x00196A, 0x001980, 0x001996: lock-out coil of one coin slot (1 to 4): on while the credits (A2) are below 9. */
#include "kk_auto.h"

int Kk_001954(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00196Au: goto L_00196A;          /* slots 2 to 4 */
    case 0x001980u: goto L_001980;          /* slots 2 to 4 */
    case 0x001996u: goto L_001996;          /* slots 2 to 4 */
    default: break;
    }
    if (rd16(m, r->a[2]) < 9u) goto L_001962;                        /* 0x001954 cmpi.w #$9, (a2) ; 0x001958 bcs.b $1962 */
    wr8(m, r->a[5] - 0x1E7Au, rd8(m, r->a[5] - 0x1E7Au) & 0xFEu);    /* 0x00195A bclr.b #$0, -$1e7a(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001960 rts */
    r->a[7] += 4u;
    return 0;
L_001962:
    wr8(m, r->a[5] - 0x1E7Au, rd8(m, r->a[5] - 0x1E7Au) | 0x01u);    /* 0x001962 bset.b #$0, -$1e7a(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001968 rts */
    r->a[7] += 4u;
    return 0;
L_00196A:
    if (rd16(m, r->a[2]) < 9u) goto L_001978;                        /* 0x00196A cmpi.w #$9, (a2) ; 0x00196E bcs.b $1978 */
    wr8(m, r->a[5] - 0x1E7Au, rd8(m, r->a[5] - 0x1E7Au) & 0xFDu);    /* 0x001970 bclr.b #$1, -$1e7a(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001976 rts */
    r->a[7] += 4u;
    return 0;
L_001978:
    wr8(m, r->a[5] - 0x1E7Au, rd8(m, r->a[5] - 0x1E7Au) | 0x02u);    /* 0x001978 bset.b #$1, -$1e7a(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00197E rts */
    r->a[7] += 4u;
    return 0;
L_001980:
    if (rd16(m, r->a[2]) < 9u) goto L_00198E;                        /* 0x001980 cmpi.w #$9, (a2) ; 0x001984 bcs.b $198e */
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) & 0xFEu);    /* 0x001986 bclr.b #$0, -$1e79(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00198C rts */
    r->a[7] += 4u;
    return 0;
L_00198E:
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) | 0x01u);    /* 0x00198E bset.b #$0, -$1e79(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001994 rts */
    r->a[7] += 4u;
    return 0;
L_001996:
    if (rd16(m, r->a[2]) < 9u) goto L_0019A4;                        /* 0x001996 cmpi.w #$9, (a2) ; 0x00199A bcs.b $19a4 */
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) & 0xFDu);    /* 0x00199C bclr.b #$1, -$1e79(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0019A2 rts */
    r->a[7] += 4u;
    return 0;
L_0019A4:
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) | 0x02u);    /* 0x0019A4 bset.b #$1, -$1e79(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0019AA rts */
    r->a[7] += 4u;
    return 0;
}
