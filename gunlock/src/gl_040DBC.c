/* ROM 0x040DBC: per-object animation step -- index the two byte tables at ROM
 * 0x40DE4 (frame number) and 0x40E04 (frame offset) with (A4+0x6A+8)>>4 & 0xF,
 * then hand the pair to the shared 0x047E32 "advance the animation script at
 * A4+0xE0 and draw" routine, which is entered at 0x047E10 after the position
 * offsets are added. */
#include "gl_auto.h"

int Gl_040DBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b;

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

    /* 0x040DDC jsr 0x047E10: position offsets, then 0x047E32 */
    push_long(m, r, 0x040DE2u);
    r->d[0] = r->d[0] + rd32(m, a4 + 0x08u);                       /* 0x047E10 */
    r->d[1] = r->d[1] + rd32(m, a4 + 0x0Cu);                       /* 0x047E14 */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x047E18 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x047E1C */
    if (Gl_047E32(m, r) < 0) return -1;

    r->a[7] += 4u;                                                 /* 0x040DE2 rts */
    return 0;
}
