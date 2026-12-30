/* ROM 0x095F7E: draw 8x8 tiled background pattern into text/gfx VRAM at 0x613000 via Pb_0053A0. */
#include "pb_auto.h"

static int call_53A0(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                     uint16_t d4w, uint16_t d5w, uint32_t src)
{
    uint32_t save_sp = r->a[7] - 8u;
    uint16_t off;
    uint32_t addr;
    int rc;

    r->a[7] = save_sp;                              /* movem.l d4-d5, -(a7) */
    wr32(m, save_sp + 0u, r->d[4]);
    wr32(m, save_sp + 4u, r->d[5]);

    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* move.w #$20, -(a7) */

    d4w = (uint16_t)((int16_t)d4w << 2);            /* asl.w #$2, d4 */
    d5w = (uint16_t)((int16_t)d5w << 7);            /* asl.w #$7, d5 */
    off = (uint16_t)(d4w + d5w);                    /* add.w d5, d4 */
    addr = (uint32_t)(int32_t)(int16_t)off + 0x00613000u; /* ext.l d4 ; addi.l #$613000, d4 */

    r->d[4] = addr;
    r->d[5] = set_word(r->d[5], d5w);

    push_long(m, r, addr);                          /* move.l d4, -(a7) */
    push_long(m, r, src);                           /* move.l #src, -(a7) */
    push_long(m, r, ret_pc);                        /* jsr $53a0.l */
    rc = Pb_0053A0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* lea.l $10(a7), a7 */

    r->d[4] = rd32(m, save_sp + 0u);                /* movem.l (a7)+, d4-d5 */
    r->d[5] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 8u;
    return 0;
}

int Pb_095F7E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = 7u;                              /* 0x095F7E move.w #$7, d7 */
    uint16_t d6w, d4w, d5w;
    int rc;

    for (;;) {
        r->d[7] = set_word(r->d[7], d7w);
        d4w = (uint16_t)(d7w << 2);                 /* 0x095F82..0x095F84 move.w d7, d4 ; lsl.w #$2, d4 */
        d6w = 7u;                                   /* 0x095F86 move.w #$7, d6 */
        for (;;) {
            r->d[6] = set_word(r->d[6], d6w);
            d5w = (uint16_t)(d6w << 2);             /* 0x095F8A..0x095F8C move.w d6, d5 ; lsl.w #$2, d5 */
            r->d[4] = set_word(r->d[4], d4w);
            r->d[5] = set_word(r->d[5], d5w);

            rc = call_53A0(m, r, 0x00095FB8u, d4w, d5w, 0x00027F16u); /* 0x095F8E..0x095FBC */
            if (rc < 0) return rc;

            d4w = (uint16_t)(d4w + 2u);             /* 0x095FC0 addq.w #$2, d4 */
            r->d[4] = set_word(r->d[4], d4w);
            rc = call_53A0(m, r, 0x00095FECu, d4w, d5w, 0x00027F0Eu); /* 0x095FC2..0x095FF0 */
            if (rc < 0) return rc;

            d5w = (uint16_t)(d5w + 2u);             /* 0x095FF4 addq.w #$2, d5 */
            r->d[5] = set_word(r->d[5], d5w);
            rc = call_53A0(m, r, 0x00096020u, d4w, d5w, 0x00027F1Eu); /* 0x095FF6..0x096024 */
            if (rc < 0) return rc;

            d4w = (uint16_t)(d4w - 2u);             /* 0x096028 addi.w #$fffe, d4 */
            r->d[4] = set_word(r->d[4], d4w);
            rc = call_53A0(m, r, 0x00096056u, d4w, d5w, 0x00027F0Eu); /* 0x09602C..0x09605A */
            if (rc < 0) return rc;

            d6w = (uint16_t)(d6w - 1u);             /* 0x09605E dbra d6, $95f8a */
            if (d6w == 0xFFFFu) {
                break;
            }
        }
        d7w = (uint16_t)(d7w - 1u);                 /* 0x096062 dbra d7, $95f82 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    r->a[7] += 4u;                                  /* 0x096066 rts */
    return 0;
}
