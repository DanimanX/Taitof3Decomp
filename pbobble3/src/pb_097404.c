/* ROM 0x097404: initialize stage select map coordinates, scroll bias, and draw visible stage panels. */
#include "pb_auto.h"

static int draw_stage_panel(const f3mem_t *m, f3regs_t *r, uint32_t a1,
                            uint32_t ret_5188, uint32_t ret_51aa)
{
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, rd16(m, a1 + 0x0Eu));
    push_word(m, r, 0u);
    push_word(m, r, rd16(m, a1 + 0x0Cu));
    push_long(m, r, 0x00612000u);
    push_long(m, r, ret_5188);
    if ((rc = Pb_005188(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;

    push_word(m, r, rd16(m, a1 + 0x0Au));
    push_word(m, r, rd16(m, a1 + 0x08u));
    push_word(m, r, rd16(m, a1 + 0x06u));
    push_word(m, r, rd16(m, a1 + 0x04u));
    push_long(m, r, rd32(m, a1));
    push_long(m, r, ret_51aa);
    if ((rc = Pb_0051AA(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 24u;
    return 0;
}

/* ROM 0x09751E: render stage-select tilemap panels around A5+0x3064 / 0x40 using table 0x097648. */
static int sub_09751E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t val = (int16_t)rd16(m, a5 + 0x3064u);   /* 0x09751E..0x097522 move.w $3064(a5), d0 ; ext.l d0 */
    int16_t quot = (int16_t)(val / 0x40);           /* 0x097524 divs.w #$40, d0 */
    int16_t rem = (int16_t)(val % 0x40);
    uint32_t d0 = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
    uint16_t d1w = (uint16_t)quot;                  /* 0x097528 move.w d0, d1 */
    uint32_t a0 = 0x00097648u;                      /* 0x09752A lea.l $97648(pc), a0 */
    uint16_t d7w = 3u;                              /* 0x09752E moveq #$3, d7 */
    uint32_t d2 = r->d[2];
    uint32_t a1 = r->a[1];
    int rc;

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[7] = 3u;
    r->a[0] = a0;

    for (;;) {                                      /* 0x097530..0x09757C */
        d2 = (uint32_t)((int32_t)(int16_t)d1w * 16); /* 0x097530..0x097532 move.w d1, d2 ; muls.w #$10, d2 */
        a1 = (uint32_t)((int32_t)a0 + (int16_t)(uint16_t)d2); /* 0x097536..0x097538 */
        r->d[2] = d2;
        r->a[1] = a1;

        if ((rc = draw_stage_panel(m, r, a1, 0x00097558u, 0x00097572u)) < 0) {
            return rc;
        }
        d1w = (uint16_t)(d1w + 1u);                 /* 0x097576 addq.w #$1, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d1w >= 7) {                    /* 0x097578..0x09757C cmpi.w #$7, d1 ; dbge d7, $97530 (no capture reaches it yet, not counted) */
            break;                                  /* (no capture reaches it yet, not counted) */
        }
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    d7w = 3u;                                       /* 0x097580 moveq #$3, d7 */
    r->d[7] = 3u;
    {
        uint16_t d0w = (uint16_t)d0;
        for (;;) {                                  /* 0x097582..0x0975D2 */
            d0w = (uint16_t)(d0w - 1u);             /* 0x097582 subq.w #$1, d0 */
            r->d[0] = (d0 & 0xFFFF0000u) | d0w;
            if ((int16_t)d0w < -7) {                /* 0x097584..0x097588 cmpi.w #$fff9, d0 ; blt.w $975d6 (no capture reaches it yet, not counted) */
                break;                              /* (no capture reaches it yet, not counted) */
            }
            d2 = (uint32_t)((int32_t)(int16_t)d0w * 16); /* 0x09758C..0x09758E */
            a1 = (uint32_t)((int32_t)a0 + (int16_t)(uint16_t)d2); /* 0x097592..0x097594 */
            r->d[2] = d2;
            r->a[1] = a1;

            if ((rc = draw_stage_panel(m, r, a1, 0x000975B4u, 0x000975CEu)) < 0) {
                return rc;
            }
            d7w = (uint16_t)(d7w - 1u);             /* 0x0975D2 dbra d7, $97582 */
            r->d[7] = set_word(r->d[7], d7w);
            if (d7w == 0xFFFFu) {
                break;
            }
        }
    }

    r->a[7] += 4u;                                  /* 0x0975D6 rts */
    return 0;
}

int Pb_097404(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00097408u);                   /* 0x097404 bsr.w $97412 */
    if ((rc = Pb_097412(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009740Cu);                   /* 0x097408 bsr.w $974c0 */
    if ((rc = Pb_0974C0(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00097410u);                   /* 0x09740C bsr.w $9751e */
    if ((rc = sub_09751E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x097410 rts */
    return 0;
}
