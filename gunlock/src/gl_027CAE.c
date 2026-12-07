/* ROM 0x027CAE: spawn a -0x2FBC(A5) slot object at A4+8..10 based on type byte A4+0x40 (1..3) */
#include "gl_auto.h"

int Gl_027CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d3b;
    uint16_t d4w;
    uint32_t a0;

    d3b = rd8(m, a4 + 0x40u);                      /* 0x027CAE move.b $40(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    if (d3b == 0u || d3b > 3u) {                   /* 0x027CB2..0x027CBA (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = rd32(m, a4 + 8u);                    /* 0x027CC4 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], (uint16_t)d3b);    /* 0x027CCA andi.w #$ff,d3 */

    d4w = 0x000Fu;                                 /* 0x027CD0 move.w #$f,d4 */
    a0 = a5 - 0x2FBCu;                             /* 0x027CD4 lea.l -$2fbc(a5),a0 */
    for (;;) {
        if ((int16_t)rd16(m, a0) < 0) {            /* 0x027CD8..0x027CDA tst.w (a0) ; bmi.b $27ce6 */
            break;
        }
        a0 += 0x40u;                               /* 0x027CDC lea.l $40(a0),a0 */
        d4w--;                                     /* 0x027CE0 dbra d4,$27cd8 */
        if (d4w == 0xFFFFu) {                      /* 0x027CE4 (no capture reaches it yet, not counted) */
            r->a[0] = a0;
            r->d[4] = set_word(r->d[4], d4w);
            r->a[7] += 4u;
            return 0;
        }
    }

    r->a[0] = a0;
    r->d[4] = set_word(r->d[4], d4w);

    wr32(m, a0, rd32(m, 0x00027C78u + (uint32_t)d3b * 4u)); /* 0x027CE6 move.l $27c78(pc,d3.w*4),(a0) */
    wr32(m, a0 + 4u, r->d[0]);                     /* 0x027CEA movem.l d0-d2,$4(a0) */
    wr32(m, a0 + 8u, r->d[1]);
    wr32(m, a0 + 0x0Cu, r->d[2]);
    wr16(m, a0 + 0x1Cu, 0u);                       /* 0x027CF0 clr.w $1c(a0) */

    r->a[7] += 4u;                                 /* 0x027CFA rts */
    return 0;
}
