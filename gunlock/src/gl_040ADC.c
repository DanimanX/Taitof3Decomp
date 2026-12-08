/* ROM 0x040ADC: place the object on screen and run its animation step --
 * 0x029BD8 projects A4+0x08/0x0C/0x10, the projected pair is stored at
 * A4+0x24/0x26, then 0x040DBC (inline: table 0x40DE4/0x40E04 -> 0x047E32)
 * advances the animation script with D3-D6/A0 preserved, the sprite is
 * refreshed with 0x02B310 and 0x03058A, and A4+0xD0/A4+0xD0 are set from
 * A4+0x3C. */
#include "gl_auto.h"

int Gl_040ADC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b;

    push_long(m, r, 0x040AE2u);                                    /* 0x040ADC jsr 0x029BD8 */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                        /* 0x040AE2 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                        /* 0x040AE6 */

    /* 0x040AEA movem.l d3-d6/a0,-(a7): D3 at the lowest address */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);

    /* 0x040AEE jsr 0x040DBC (inlined: it is not translated yet) */
    push_long(m, r, 0x040AF2u);
    b = (uint8_t)(rd8(m, a4 + 0x6Au) + 8u);                       /* 0x040DBC/0x040DC0 */
    b = (uint8_t)((int8_t)b >> 4);                                /* 0x040DC2 asr.b #4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x000Fu); /* 0x040DC4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              rd16(m, 0x040DE4u + 2u * (r->d[0] & 0xFFFFu));       /* 0x040DC8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              rd16(m, 0x040E04u + 2u * (r->d[0] & 0xFFFFu));       /* 0x040DCE */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu);     /* 0x040DD4 ext.l */
    r->d[0] = 0u;                                                  /* 0x040DD6 moveq #0 */
    r->a[3] = a4 + 0xE0u;                                          /* 0x040DD8 lea */
    push_long(m, r, 0x040DE2u);                                    /* 0x040DDC jsr 0x047E10 */
    r->d[0] = r->d[0] + rd32(m, a4 + 0x08u);                       /* 0x047E10 */
    r->d[1] = r->d[1] + rd32(m, a4 + 0x0Cu);                       /* 0x047E14 */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x047E18 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x047E1C */
    if (Gl_047E32(m, r) < 0) return -1;
    r->a[7] += 4u;                                                 /* 0x040DE2 rts of 0x040DBC */

    /* 0x040AF2 movem.l (a7)+,d3-d6/a0 */
    r->d[3] = rd32(m, r->a[7] + 0u);
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;

    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);         /* 0x040AF6 move.b d4,d7 */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040AF8 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040AFC */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x040B00 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x040B04 */
    push_long(m, r, 0x040B0Eu);                                    /* 0x040B08 jsr 0x02B310 */
    if (Gl_02B310(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);       /* 0x040B0E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);       /* 0x040B12 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu);         /* 0x040B16 move.b d7,d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 6u;                        /* 0x040B18 move.w #6,d2 */
    push_long(m, r, 0x040B22u);                                    /* 0x040B1C jsr 0x03058A */
    if (Gl_03058A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu);                                 /* 0x040B22 */
    r->d[0] = r->d[0] & 0xFF00FF00u;                               /* 0x040B26 andi.l */
    wr8(m, a4 + 0xD0u, (r->d[0] == 0u) ? 0x00u : 0xFFu);           /* 0x040B2C sne.b */
    r->a[7] += 4u;                                                 /* 0x040B30 rts */
    return 0;
}
