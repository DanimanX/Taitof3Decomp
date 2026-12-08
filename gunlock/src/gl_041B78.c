/* ROM 0x041B78: pick the player target slot nearest to this object (A5-0x34EC
 * or A5-0x33EC), store it in $64(a4), then compute the angle/distance from
 * $8(a4) to the target's $8(a1) into $68(a4).b / $6a(a4).w. */
#include "gl_auto.h"

/* 0x03A8EA: choose target slot A1 = A5-0x34EC or A5-0x33EC based on the
 * player-flag byte A5-0x34EE and on D0=8(A4)/D1=0xC(A4) distance. */
static int h_3A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint8_t d4;

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x03A8EA movem.l 8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    d4 = rd8(m, a5 - 0x34EEu);                          /* 0x03A8F0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;

    if ((r->d[0] & 0x2u) == 0u) {                       /* 0x03A8F4/0x03A8F6 btst #1,d0 */
        r->a[1] = a5 - 0x34ECu;                         /* 0x03A92A */
        r->a[7] += 4u;                                  /* 0x03A92E rts */
        return 0;
    }
    if ((d4 & 0x1u) == 0u) {                            /* 0x03A8FC btst #0,d4 */
        r->a[1] = a5 - 0x33ECu;                         /* 0x03A930 */
        r->a[7] += 4u;                                  /* 0x03A934 rts */
        return 0;
    }

    /* 0x03A902: compare the two distances and take the nearer slot */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);                     /* 0x03A902 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 4u, r->d[1]);
    r->d[2] = rd32(m, a5 - 0x34E4u);                    /* 0x03A906 movem.l -$34e4(a5),d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x03A912u);                         /* 0x03A90C jsr B7B6 */
    Gl_00B7B6(m, r);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x03A912 move.w d1,d4 */
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x03A914 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);                    /* 0x03A918 movem.l -$33e4(a5),d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x03A924u);                         /* 0x03A91E jsr B7B6 */
    Gl_00B7B6(m, r);
    if ((r->d[1] & 0xFFFFu) <= (r->d[4] & 0xFFFFu)) {   /* 0x03A924 cmp.w d4,d1 ; bls */
        r->a[1] = a5 - 0x33ECu;                         /* 0x03A930 */
        r->a[7] += 4u;                                  /* 0x03A934 rts */
        return 0;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[4] & 0xFFFFu); /* 0x03A928 move.w d4,d1 */
    r->a[1] = a5 - 0x34ECu;                             /* 0x03A92A */
    r->a[7] += 4u;                                      /* 0x03A92E rts */
    return 0;
}

int Gl_041B78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint8_t d0b;

    r->a[7] = sp - 20u;                                 /* 0x041B78 movem.l d0-d3/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 0x03u);     /* 0x041B7C..0x041B80 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    if (d0b != 3u) {                                    /* 0x041B84 cmpi.b #3,d0 */
        r->a[1] = a5 - 0x33ECu;                         /* 0x041B8A lea -$33ec(a5),a1 */
        if (rd8(m, r->a[1] + 0x29u) != 0u) {            /* 0x041B8E tst.b 0x29(a1) */
            r->a[1] = a5 - 0x34ECu;                     /* 0x041B94 lea -$34ec(a5),a1 */
            (void)rd8(m, r->a[1] + 0x29u);              /* 0x041B98 tst.b 0x29(a1) */
        }
    } else {
        push_long(m, r, 0x041BA4u);                     /* 0x041B9E jsr 3A8EA */
        h_3A8EA(m, r);
    }

    wr32(m, a4 + 0x64u, r->a[1]);                       /* 0x041BA4 move.l a1,$64(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x041BA8 movem.l 8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, r->a[1] + 0x08u);                 /* 0x041BAE movem.l 8(a1),d2-d3 */
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);
    push_long(m, r, 0x041BBAu);                         /* 0x041BB4 jsr A6C2 */
    Gl_00A6C2(m, r);

    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);               /* 0x041BBA move.b d0,$68(a4) */
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]);             /* 0x041BBE move.w d1,$6a(a4) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x041BC2 movem.l (a7)+,d0-d3/a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                  /* 0x041BC6 rts */
    return 0;
}
