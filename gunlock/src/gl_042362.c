/* ROM 0x042362: per-frame body of the "spawned in place" state -- wait for
 * the 0x40231C gate, step the per-frame increment at A4+0x44 from the table at
 * ROM 0x42400 while A4+0x70 is the index, apply A4+0x1C to the Y position,
 * test the extended hitbox against the players (0x025930) and 0x042434, draw
 * through 0x02D804, store the projected pair at A4+0x24/0x26, and drop the
 * object (clr.w (a4)) once it leaves the screen. */
#include "gl_auto.h"

int Gl_042362(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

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
