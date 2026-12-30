/* ROM 0x0801DC: set priority bit 0xA000 in 0x626000 line RAM and fill 0x61C000 text/tilemap rows with palette/tile attribute word. */
#include "pb_auto.h"

int Pb_0801DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x0801DC link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 12u;
    uint16_t d0w, d1w, arg0, arg1, attr;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                              /* 0x0801E0 movem.l d0-d1/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    arg0 = rd16(m, a6_frame + 8u);                  /* 0x0801E4 move.w $8(a6),d0 */
    arg1 = rd16(m, a6_frame + 0x0Au);               /* 0x0801E8 move.w $a(a6),d1 */
    push_word(m, r, arg1);                          /* 0x0801EC movem.w d0-d1,-(a7) */
    push_word(m, r, arg0);
    r->a[7] += 4u;                                  /* 0x08020C movem.w (a7)+,d0-d1 */

    d0w = (uint16_t)((arg0 + rd16(m, r->a[5] - 0x04A4u)) & 0x00FFu); /* 0x0801F0..0x0801F4 */
    a0 = 0x00626000u + (uint32_t)((int32_t)(int16_t)d0w * 2); /* 0x0801F8 lea $626000(d0.w*2),a0 */
    d1w = (uint16_t)(arg1 - 1u);                    /* 0x080204 subq.w #$1,d1 */
    for (;;) {                                      /* 0x080206..0x080208 */
        wr16(m, a0, (uint16_t)(rd16(m, a0) | 0xA000u)); /* 0x080206 or.w d0,(a0)+ */
        a0 += 2u;
        if (d1w-- == 0u) {
            break;
        }
    }

    d0w = (uint16_t)((arg0 & 0x00F8u) << 4);        /* 0x080210..0x080214 */
    a0 = 0x0061C000u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x080216 */
    d1w = (uint16_t)(((arg1 & 0x00F8u) << 3) - 1u); /* 0x08021E..0x080224 */
    d0w = (uint16_t)(rd16(m, a6_frame + 0x0Cu) & 0x003Fu); /* 0x080226..0x08022A */
    attr = (uint16_t)((((d0w >> 7) | (d0w << 9)) & 0xFFFFu) | 0x0100u); /* 0x08022E..0x080230 */
    for (;;) {                                      /* 0x080234..0x080236 */
        wr16(m, a0, attr);                          /* 0x080234 move.w d0,(a0)+ */
        a0 += 2u;
        if (d1w-- == 0u) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08023A movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08023E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x080240 rts */
    return 0;
}
