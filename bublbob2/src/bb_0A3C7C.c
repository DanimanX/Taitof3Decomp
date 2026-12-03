/* ROM 0x0A3C7C: trigger ending sound effects 0x80..0x84 when D7.w matches
 * frame milestones 0x122, 0xD2, 0x96, 0x1E, or 0x00 (respecting sound enable). */
#include "bb_auto.h"

int Bb_0A3C7C(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t d7;
        uint16_t snd;
        uint32_t ret;
    } cues[5] = {
        { 0x0122u, 0x0080u, 0x000A3CB4u },     /* 0x0A3C7C-0x0A3CB4 */
        { 0x00D2u, 0x0081u, 0x000A3CEEu },     /* 0x0A3CB6-0x0A3CEE */
        { 0x0096u, 0x0082u, 0x000A3D28u },     /* 0x0A3CF0-0x0A3D28 */
        { 0x001Eu, 0x0083u, 0x000A3D62u },     /* 0x0A3D2A-0x0A3D62 */
        { 0x0000u, 0x0084u, 0x000A3D9Cu },     /* 0x0A3D64-0x0A3D9C */
    };
    uint32_t a5 = r->a[5];
    uint16_t d7 = (uint16_t)r->d[7];
    int i;

    for (i = 0; i < 5; i++) {
        if (d7 != cues[i].d7)
            continue;
        if (rd8(m, a5 - 0x7E62u) != 0u ||      /* tst.b -$7e62(a5) */
            rd8(m, a5 + 0x021Cu) == 0u ||      /* tst.b $21c(a5) */
            rd8(m, a5 - 0x326Bu) == 2u) {      /* cmpi.b #2,-$326b(a5) */
            wr16(m, a5 - 0x32B4u, cues[i].snd); /* move.w #snd,-$32b4(a5) */
            push_word(m, r, cues[i].snd);      /* move.w #snd,-(a7) */
            push_long(m, r, cues[i].ret);      /* jsr $f42e6.l */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* addq.l #2,a7 */
        }
        /* else: cmpi.w #$8b,(a7) is always false for 0x80..0x84 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                             /* 0x0A3D9E rts */
    return 0;
}
