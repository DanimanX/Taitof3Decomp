/* ROM 0x0A6866: queue up to 4 palette fade banks (0x4904, 0x4A04, 0x4A84, 0x4B04) from -$60(A2) via 0x002D74 when -$64(A2)==0 and biases < 0xDC. */
#include "gl_auto.h"

int Gl_0A6866(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t pal_bases[3] = { 0x4A04u, 0x4A84u, 0x4B04u };
    static const uint32_t bias_offs[3] = { 0x38u, 0x42u, 0x4Cu };
    static const uint32_t ret_pcs[3]   = { 0x000A6896u, 0x000A68AAu, 0x000A68BEu };
    uint32_t a2 = r->a[2];
    uint16_t d0w = rd16(m, a2 - 0x64u);                 /* 0x0A6866 move.w -$64(a2), d0 */

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                    /* 0x0A686A bne.b $a68be */
        r->d[1] = set_word(r->d[1], 0x001Eu);           /* 0x0A686C move.w #$1e, d1 */
        r->a[0] = rd32(m, a2 - 0x60u);                  /* 0x0A6870 movea.l -$60(a2), a0 */
        r->d[2] = set_word(r->d[2], rd16(m, a2 - 0x2Au)); /* 0x0A6874 move.w -$2a(a2), d2 */
        r->d[0] = set_word(r->d[0], 0x4904u);           /* 0x0A6878 move.w #$4904, d0 */
        push_long(m, r, 0x000A6882u);                   /* 0x0A687C jsr $2d74.l */
        if (Gl_002D74(m, r) < 0)
            return -1;

        for (unsigned i = 0; i < 3u; ++i) {
            uint16_t d2w = rd16(m, a2 - bias_offs[i]);  /* 0x0A6882/0x0A6896/0x0A68AA */
            r->d[2] = set_word(r->d[2], d2w);
            if (d2w >= 0x00DCu)                         /* 0x0A6886/0x0A689A/0x0A68AE cmpi.w #$dc, d2 ; bcc */
                break;
            r->d[0] = set_word(r->d[0], pal_bases[i]);
            push_long(m, r, ret_pcs[i]);
            if (Gl_002D74(m, r) < 0)
                return -1;
        }
    }

    r->a[7] += 4u;                                      /* 0x0A68BE rts */
    return 0;
}
