/* ROM 0x026A70: update max lock-on count A4+0x8E from weapon level A4+0x9A */
#include "gl_auto.h"

int Gl_026A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tbl;
    uint16_t d0w;

    /* 0x026A70 lea.l $26a98(pc),a0 */
    tbl = 0x026A98u;
    /* 0x026A74 cmpi.b #$3,-$34f0(a5) ; bne.b $26a80 */
    if (rd8(m, r->a[5] - 0x34F0u) == 3u) {
        /* 0x026A7C lea.l $26aa0(pc),a0 */
        tbl = 0x026AA0u;
    }
    r->a[0] = tbl;
    /* 0x026A80 move.w $9a(a4),d0 ; cmpi.w #$3,d0 ; bls.b $26a90 */
    d0w = rd16(m, r->a[4] + 0x9Au);
    if (d0w > 3u) {
        /* 0x026A8A moveq #$3,d0 ; move.w d0,$9a(a4) */
        r->d[0] = 3u;
        d0w = 3u;
        wr16(m, r->a[4] + 0x9Au, 3u);
    } else {
        r->d[0] = set_word(r->d[0], d0w);
    }
    /* 0x026A90 move.w (a0,d0.w*2),$8e(a4) */
    wr16(m, r->a[4] + 0x8Eu, rd16(m, tbl + (uint32_t)d0w * 2u));
    /* 0x026A96 rts */
    r->a[7] += 4u;
    return 0;
}
