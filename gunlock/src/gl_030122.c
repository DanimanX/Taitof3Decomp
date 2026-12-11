/* ROM 0x030122: initialize player shot/option tables via 0x030074 and yield on frame loop via Gl_0014F2. */
#include "gl_auto.h"

/* ROM 0x030074: initialize 8x2 player weapon/option slots at A5+0x4600 and A5+0x5400. */
static int sGl_030074(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = 0u;                                     /* 0x030074 moveq #$0, d7 */
    uint32_t d0 = 0u;                                      /* 0x030076 moveq #$0, d0 */
    uint32_t d1 = 0x000309AAu;                             /* 0x030078 */
    uint32_t d2 = 0x00404B14u;                             /* 0x03007E */
    uint32_t d3 = 0x00404C14u;                             /* 0x030084 */
    uint32_t a0 = a5 + 0x4600u;                            /* 0x03008A lea.l $4600(a5), a0 */
    uint32_t a1 = r->a[1];

    do {
        wr32(m, a0, d1);                                   /* 0x03008E */
        wr32(m, a0 + 0x0E00u, d1);                         /* 0x030090 */
        wr32(m, a0 + 0x30u, d0);                           /* 0x030094 */
        wr32(m, a0 + 0x0E30u, d0);                         /* 0x030098 */
        wr32(m, a0 + 0x32u, d0);                           /* 0x03009C */
        wr32(m, a0 + 0x0E32u, d0);                         /* 0x0300A0 */
        wr32(m, a0 + 0x54u, d2);                           /* 0x0300A4 */
        wr32(m, a0 + 0x0E54u, d3);                         /* 0x0300A8 */
        wr16(m, a0 + 0x52u, d7w);                          /* 0x0300AC */
        wr16(m, a0 + 0x0E52u, d7w);                        /* 0x0300B0 */
        wr32(m, a0 + 0x44u, d0);                           /* 0x0300B4 */
        wr32(m, a0 + 0x0E44u, d0);                         /* 0x0300B8 */
        wr16(m, a0 + 0x50u, (uint16_t)d0);                 /* 0x0300BC */
        wr16(m, a0 + 0x0E50u, (uint16_t)d0);               /* 0x0300C0 */
        a1 = a0 + 0x80u;                                   /* 0x0300C4 */
        for (int i = 0; i < 4; ++i) {                      /* 0x0300C8..0x0300EC */
            wr32(m, a1, d0);
            wr32(m, a1 + 0x0E00u, d0);
            a1 += 0x18u;
        }
        a0 += 0x1C0u;                                      /* 0x0300F0 */
        d7w = (uint16_t)(d7w + 1u);                        /* 0x0300F4 */
    } while (d7w < 8u);                                    /* 0x0300F6..0x0300FA */

    wr16(m, a5 - 0x3460u, 0u);                             /* 0x0300FC */
    wr16(m, a5 - 0x345Eu, 4u);                             /* 0x030100 */
    wr8(m, a5 - 0x345Au, 0u);                              /* 0x030106 */
    wr8(m, a5 - 0x345Cu, 0u);                              /* 0x03010A */
    wr16(m, a5 - 0x3360u, 0u);                             /* 0x03010E */
    wr16(m, a5 - 0x335Eu, 4u);                             /* 0x030112 */
    wr8(m, a5 - 0x335Au, 0u);                              /* 0x030118 */
    wr8(m, a5 - 0x335Cu, 0u);                              /* 0x03011C */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[7] = (uint32_t)d7w;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                         /* 0x030120 rts */
    return 0;
}

int Gl_030122(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x00030126u);                          /* 0x030122 jsr $30074(pc) */
    sGl_030074(m, r);

    wr8(m, a5 + 0x45ECu, 0u);                              /* 0x030126 sf.b $45ec(a5) */
    r->d[0] = 0u;                                          /* 0x03012A moveq #$0, d0 */
    wr32(m, a5 + 0x45F0u, 0u);                             /* 0x03012C */
    wr32(m, a5 + 0x45F4u, 0u);                             /* 0x030130 */
    wr32(m, a5 + 0x45F8u, 0u);                             /* 0x030134 */
    wr32(m, a5 + 0x45FCu, 0u);                             /* 0x030138 */
    wr16(m, a5 - 0x473Cu, 0u);                             /* 0x03013C clr.w -$473c(a5) */

    push_word(m, r, 1u);                                   /* 0x030140 move.w #$1, -(a7) */
    push_long(m, r, 0x0003014Au);                          /* 0x030144 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x0003014Au)                              /* yielded to scheduler */
        return 0;

    /* 0x03014A..0x030206 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
