/* ROM 0x09D324: queue sprite-sorted HUD/text tiles via Pb_08A5E2 when A5+0x3104 and A5+0x30FE are clear (selecting 0x09D3A8 for region 1 or 0x09D418/0x09D488 otherwise). */
#include "pb_auto.h"

/* DATA 0x09D3A8-0x09D417: 28-long sprite pointer table read by 0x09D362 / 0x09D392 via 0x09D340 lea.l $9d3a8.l, a0 */
/* DATA 0x09D488-0x09D507: 32-long sprite pointer table read by 0x09D424 / 0x09D458 via 0x09D418 lea.l $9d488.l, a0 */

static int push_sprite_08A5E2(const f3mem_t *m, f3regs_t *r, uint16_t y_pos, uint16_t x_pos, uint32_t ptr, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0x0001u);
    push_word(m, r, 0x01A2u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0000u);
    push_word(m, r, y_pos);
    push_word(m, r, x_pos);
    push_long(m, r, ptr);
    push_long(m, r, ret_pc);
    rc = Pb_08A5E2(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;
    return 0;
}

/* ROM 0x09D418: queue two 16-entry rows of non-null sprite pointers from 0x09D488 via Pb_08A5E2. */
static int sub_09D418(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t y_pos;
        uint32_t ret_pc;
    } rows[2] = {
        { 0x0016u, 0x0009D446u },                   /* 0x09D41E..0x09D44E */
        { 0x002Au, 0x0009D47Au }                    /* 0x09D452..0x09D482 */
    };
    int row;
    int rc;

    r->a[0] = 0x0009D488u;                          /* 0x09D418 lea.l $9d488.l, a0 */
    for (row = 0; row < 2; row++) {
        uint16_t d0w = 0x0020u;                     /* 0x09D41E / 0x09D452 move.w #$20, d0 */
        uint32_t d7 = 0x0000000Fu;                  /* 0x09D422 / 0x09D456 moveq #$f, d7 */

        r->d[0] = set_word(r->d[0], d0w);
        r->d[7] = d7;
        for (;;) {
            uint32_t d1 = rd32(m, r->a[0]);         /* 0x09D424 / 0x09D458 move.l (a0)+, d1 */
            r->a[0] += 4u;
            r->d[1] = d1;
            if (d1 != 0u) {                         /* 0x09D426 / 0x09D45A beq.b */
                /* 0x09D428..0x09D446 / 0x09D45C..0x09D47A push args, jsr $8a5e2.l, lea.l $10(a7), a7 */
                rc = push_sprite_08A5E2(m, r, rows[row].y_pos, d0w, d1, rows[row].ret_pc);
                if (rc < 0) {
                    return rc;
                }
            }
            d0w = (uint16_t)(d0w + 0x0010u);        /* 0x09D44A / 0x09D47E addi.w #$10, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x09D44E / 0x09D482 dbra d7 */
            r->d[7] = d7;
            if ((uint16_t)d7 == 0xFFFFu) {
                break;
            }
        }
    }

    r->pc = rd32(m, r->a[7]);                       /* 0x09D486 rts */
    r->a[7] += 4u;
    return 0;
}

int Pb_09D324(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t start_x;
        uint16_t count;
        uint16_t y_pos;
        uint32_t ret_pc;
    } dead_rows[2] = {
        { 0x0020u, 0x000Eu, 0x0016u, 0x0009D36Au }, /* 0x09D346..0x09D372 */
        { 0x0040u, 0x000Cu, 0x002Au, 0x0009D39Au }  /* 0x09D376..0x09D3A2 */
    };
    uint32_t a5 = r->a[5];
    int row;
    int rc;

    /* Dead-code entry behind cmpi.w #$1, $1ffffe.l (ROM 0x1FFFFE is 0x0003). */
    switch (r->pc) {
    case 0x0009D340u: goto L_09D340;
    default: break;
    }

    if (rd8(m, a5 + 0x3104u) != 0u) {               /* 0x09D324..0x09D328 tst.b $3104(a5) ; bne.w $9d3a6 */
        goto L_09D3A6;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09D32C..0x09D330 tst.b $30fe(a5) ; bne.w $9d3a6 */
        goto L_09D3A6;
    }
    if (rd16(m, 0x001FFFFEu) != 1u) {               /* 0x09D334..0x09D33C cmpi.w #$1, $1ffffe.l ; bne.w $9d418 */
        return sub_09D418(m, r);
    }

L_09D340:
    r->a[0] = 0x0009D3A8u;                          /* 0x09D340 lea.l $9d3a8.l, a0 */
    for (row = 0; row < 2; row++) {
        uint16_t d0w = dead_rows[row].start_x;      /* 0x09D346 / 0x09D376 move.w #x, d0 */
        uint32_t d7 = dead_rows[row].count;         /* 0x09D34A / 0x09D37A moveq #cnt, d7 */

        r->d[0] = set_word(r->d[0], d0w);
        r->d[7] = d7;
        for (;;) {
            uint32_t ptr = rd32(m, r->a[0]);        /* 0x09D362 / 0x09D392 move.l (a0)+, -(a7) */
            r->a[0] += 4u;
            /* 0x09D34C..0x09D36A / 0x09D37C..0x09D39A push args, jsr $8a5e2.l, lea.l $10(a7), a7 */
            rc = push_sprite_08A5E2(m, r, dead_rows[row].y_pos, d0w, ptr, dead_rows[row].ret_pc);
            if (rc < 0) {
                return rc;
            }
            d0w = (uint16_t)(d0w + 0x0010u);        /* 0x09D36E / 0x09D39E addi.w #$10, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x09D372 / 0x09D3A2 dbra d7 */
            r->d[7] = d7;
            if ((uint16_t)d7 == 0xFFFFu) {
                break;
            }
        }
    }

L_09D3A6:
    r->pc = rd32(m, r->a[7]);                       /* 0x09D3A6 rts */
    r->a[7] += 4u;
    return 0;
}
