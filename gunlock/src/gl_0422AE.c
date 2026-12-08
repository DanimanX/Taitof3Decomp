/* ROM 0x0422AE: init for the "spawned in place" object state -- bail out
 * (clr.w (a4)) unless A5-0x34EF bit 0/1 is set or the object is outside the
 * 0x422AE screen box, then seed the placement block (A4+0x28/0x2C hitbox,
 * A4+0x36 timer, A4+0x46, A4+0x44, A4+0x70/0x72 counters, velocity from
 * A4+0x42, the ROM 0x42424 table entry into A4+0x6C), set A4+0x04 = 0x042362
 * and fall straight into the 0x042362 body (the ROM has no rts here). */
#include "gl_auto.h"

int Gl_0422AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, a5 - 0x34EFu) & 3u); /* 0x0422AE/0x0422B2 */
    if ((r->d[0] & 0xFFu) == 0u) goto l_clr;                        /* 0x0422B6 bne */
    r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x0422BC */
    r->d[0] = r->d[0] - rd32(m, a5 - 0x2968u);                      /* 0x0422C0 */
    r->d[0] = r->d[0] + 0x8000u;                                    /* 0x0422C4 */
    if (r->d[0] > 0x10000u) goto l_clr;                             /* 0x0422CA/0x0422D0 */
    r->d[0] = rd32(m, a4 + 0x0Cu);                                  /* 0x0422D2 */
    r->d[0] = r->d[0] + 0xA000u;                                    /* 0x0422D6 */
    if (r->d[0] > 0x14000u) goto l_clr;                             /* 0x0422DC/0x0422E2 */
    wr16(m, a4 + 0x46u, 0x000Cu);                                   /* 0x0422E4 */
    r->d[0] = 0x800u;                                               /* 0x0422EA */
    wr32(m, a4 + 0x28u, r->d[0]);                                   /* 0x0422F0 */
    wr32(m, a4 + 0x2Cu, r->d[0]);                                   /* 0x0422F4 */
    wr16(m, a4 + 0x36u, 0xFFFFu);                                   /* 0x0422F8 */
    wr32(m, a4 + 0x10u, 0u);                                        /* 0x0422FE */
    wr32(m, a4 + 0x18u, 0u);                                        /* 0x042302 */
    r->d[0] = 0u;                                                   /* 0x042306 moveq #0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);         /* 0x042308 move.b */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) << 4);                 /* 0x04230C lsl.w #4 */
    r->d[0] = 0u - r->d[0];                                         /* 0x04230E neg.l */
    wr32(m, a4 + 0x1Cu, r->d[0]);                                   /* 0x042310 */
    wr32(m, a4 + 0x20u, 0u);                                        /* 0x042314 */
    wr16(m, a4 + 0x44u, 0x00E0u);                                   /* 0x042318 */
    wr16(m, a4 + 0x70u, 0u);                                        /* 0x04231E */
    wr16(m, a4 + 0x72u, 0u);                                        /* 0x042322 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);         /* 0x042326 move.b */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 3u); /* 0x04232A andi.w */
    wr32(m, a4 + 0x6Cu,
         rd32(m, 0x042424u + 4u * (int16_t)(r->d[0] & 0xFFFFu)));   /* 0x04232E (d16,PC,D0.w*4) */
    if (rd8(m, a4 + 0x43u) == 0u) {                                 /* 0x042336/0x04233A */
        r->d[0] = rd32(m, a4 + 0x08u);                              /* 0x04233C */
        r->d[1] = rd32(m, a4 + 0x0Cu);                              /* 0x042340 */
        wr32(m, a4 + 0x64u, r->d[0]);                               /* 0x042344 */
        wr32(m, a4 + 0x68u, r->d[1]);                               /* 0x042348 */
        wr32(m, a4 + 0x60u, 0u);                                    /* 0x04234C */
    }
    wr8(m, a5 + 0x6214u, 0xFFu);                                    /* 0x042354 */
    wr32(m, a4 + 0x04u, 0x00042362u);                               /* 0x04235A */
    /* 0x042360: no rts -- falls through into the 0x042362 body */

    if (rd16(m, a5 - 0x5CE4u) != 0u) goto l_clr;                   /* 0x042362/0x042366 */
    if (rd16(m, a4 + 0x44u) != 0x8000u) {                          /* 0x04236A/0x042370 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x70u);   /* 0x042372 */
        r->a[0] = 0x00042400u;                                     /* 0x042376 lea */
        wr16(m, a4 + 0x44u,
             rd16(m, 0x042400u + 2u * (r->d[5] & 0xFFFFu)));       /* 0x04237C */
    }
    r->d[0] = rd32(m, a4 + 0x1Cu);                                 /* 0x042382 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);            /* 0x042386 */
    r->d[2] = rd32(m, a4 + 0x08u);                                 /* 0x04238A */
    r->d[4] = rd32(m, a4 + 0x0Cu);                                 /* 0x04238E */
    r->d[3] = r->d[2];                                             /* 0x042392 */
    r->d[5] = r->d[4];                                             /* 0x042394 */
    r->d[2] = r->d[2] - 0x700u;                                    /* 0x042396 */
    r->d[3] = r->d[3] + 0x700u;                                    /* 0x04239C */
    r->d[4] = r->d[4] - 0x1E00u;                                   /* 0x0423A2 */
    r->d[5] = r->d[5] - 0x100u;                                    /* 0x0423A8 */
    push_long(m, r, 0x0423B4u);                                    /* 0x0423AE jsr 0x025930 */
    if (Gl_025930(m, r) < 0) return -1;
    push_long(m, r, 0x0423B8u);                                    /* 0x0423B4 jsr 0x042434 */
    if (Gl_042434(m, r) < 0) return -1;
    r->a[0] = rd32(m, a4 + 0x6Cu);                                 /* 0x0423B8 movea.l */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x0423BC movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x0423C2 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u);       /* 0x0423C6 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x70u);       /* 0x0423CA */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 1u); /* 0x0423CE */
    push_long(m, r, 0x0423D8u);                                    /* 0x0423D2 jsr 0x02D804 */
    if (Gl_02D804(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                        /* 0x0423D8 movem.w */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + 0x78u);             /* 0x0423DE */
    if ((r->d[0] & 0xFFFFu) > 0xF0u) goto l_clr;                   /* 0x0423E2/0x0423E6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((r->d[1] & 0xFFFFu) + 0xB0u);             /* 0x0423EA */
    if ((r->d[1] & 0xFFFFu) > 0x160u) goto l_clr;                  /* 0x0423EE/0x0423F2 */
    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 1u));     /* 0x0423F6 */
    r->a[7] += 4u;                                                 /* 0x0423FA rts */
    return 0;

l_clr:
    wr16(m, a4, 0u);                                               /* 0x0423FC clr.w (a4) */
    r->a[7] += 4u;                                                 /* 0x0423FE rts */
    return 0;
}
