/* ROM 0x04C1F2: write horizontal clip/window bounds (arg3, arg4) across rows [arg1..arg2] for plane arg0 via Pb_04B8CC, handling screen flip A5-0x628. */
#include "pb_auto.h"

int Pb_04C1F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x04C1F2 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 36u;
    uint32_t d0, d1, d2, d3, d4;
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w, d6w;
    uint32_t a0, a1;
    uint32_t shift;
    int rc;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x04C1F6 movem.l d0-d6/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->a[0]);
    wr32(m, save_sp + 32u, r->a[1]);

    d0 = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x04C1FA move.w $8(a6), d0 */
    d1 = set_word(r->d[1], rd16(m, a6_frame + 0x0Au)); /* 0x04C1FE move.w $a(a6), d1 */
    d2 = set_word(r->d[2], rd16(m, a6_frame + 0x0Cu)); /* 0x04C202 move.w $c(a6), d2 */
    d3 = set_word(r->d[3], rd16(m, a6_frame + 0x0Eu)); /* 0x04C206 move.w $e(a6), d3 */
    d4 = set_word(r->d[4], rd16(m, a6_frame + 0x10u)); /* 0x04C20A move.w $10(a6), d4 */

    if (rd16(m, a5 - 0x0628u) == 0u) {             /* 0x04C20E tst.w -$628(a5) */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x002Fu)); /* 0x04C214 addi.w #$2f, d3 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + 0x0030u)); /* 0x04C218 addi.w #$30, d4 */
    } else {
        uint32_t tmp;
        d1 = set_word(d1, (uint16_t)(-(int16_t)(uint16_t)d1 + 0x00E7)); /* 0x04C21E..0x04C222 */
        d2 = set_word(d2, (uint16_t)(-(int16_t)(uint16_t)d2 + 0x00E7)); /* 0x04C220..0x04C226 */
        tmp = d1; d1 = d2; d2 = tmp;                /* 0x04C22A exg.l d1, d2 */
        tmp = d3; d3 = d4; d4 = tmp;                /* 0x04C22C exg.l d3, d4 */
        d3 = set_word(d3, (uint16_t)(-(int16_t)(uint16_t)d3 + 0x016F)); /* 0x04C22E..0x04C232 */
        d4 = set_word(d4, (uint16_t)(-(int16_t)(uint16_t)d4 + 0x0170)); /* 0x04C230..0x04C236 */
    }

    d1w = (uint16_t)d1;
    d2w = (uint16_t)(d2 - d1w);                     /* 0x04C23A sub.w d1, d2 */
    d3w = (uint16_t)d3;
    d4w = (uint16_t)d4;
    d5w = (uint16_t)(d3w & 0x0100u);                /* 0x04C23C..0x04C240 */
    d6w = (uint16_t)((d4w & 0x0100u) << 1);         /* 0x04C23E..0x04C248 */
    d5w = (uint16_t)((d5w | d6w) >> 8);             /* 0x04C24A..0x04C24C */
    d4w = (uint16_t)((d4w << 8) | (d3w & 0x00FFu)); /* 0x04C24E..0x04C250 lsl.w #$8, d4 ; move.b d3, d4 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(d2, d2w);
    r->d[3] = d3;
    r->d[4] = set_word(d4, d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    push_long(m, r, 0x0004C256u);                   /* 0x04C252 bsr.w $4b8cc */
    rc = Pb_04B8CC(m, r);
    if (rc < 0) {
        return rc;
    }
    a0 = r->a[0];
    a1 = r->a[1];

    d0w = (uint16_t)(((r->d[0] & 1u) ^ 1u) << 1) + 0x0010u; /* 0x04C256..0x04C260 */
    shift = 30u - (d0w & 31u);

    for (;;) {
        wr16(m, a0, d4w);                           /* 0x04C264 move.w d4, (a0)+ */
        a0 += 2u;
        d1 = set_word(r->d[1], rd16(m, a1));        /* 0x04C266 move.w (a1), d1 */
        d1 = (d1 & ~(3u << shift)) | ((uint32_t)(d5w & 3u) << shift); /* 0x04C268 bfins d5, d1{d0:2} */
        r->d[1] = d1;
        wr16(m, a1, (uint16_t)d1);                  /* 0x04C26C move.w d1, (a1)+ */
        a1 += 2u;
        d2w = (uint16_t)(d2w - 1u);                 /* 0x04C26E dbra d2, $4c264 */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C272 movem.l (a7)+, d0-d6/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[1] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04C276 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04C278 rts */
    return 0;
}
