/* ROM 0x0960AC: draw "TIME" label at (D1.w, D2.w) via Pb_08A8A8 and 1- or 2-digit seconds (D0.w / 60) via Pb_002A70. */
#include "pb_auto.h"

int Pb_0960AC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w, d2w, tens;
    uint32_t d0, q;
    int rc;

    r->a[7] -= 12u;                             /* 0x0960AC movem.l d0-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);

    r->a[0] = 0x000961ADu;                      /* 0x0960B0 lea.l $961ad.l, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x0960B6 move.w d1, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]); /* 0x0960B8 move.w d2, d1 */
    r->d[2] = set_word(r->d[2], 0x01B8u);       /* 0x0960BA move.w #$1b8, d2 */
    push_long(m, r, 0x000960C4u);               /* 0x0960BE jsr $8a8a8.l */
    rc = Pb_08A8A8(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0960C4 movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d1w = (uint16_t)((uint16_t)r->d[1] + 0x10u); /* 0x0960C8 addi.w #$10, d1 */
    d2w = (uint16_t)((uint16_t)r->d[2] + 0x10u); /* 0x0960CC addi.w #$10, d2 */
    r->a[0] = 0x0009612Cu;                      /* 0x0960D0 lea.l $9612c.l, a0 */
    d1w = (uint16_t)(d1w - 4u);                 /* 0x0960D6 subq.w #$4, d1 */

    d0 = (uint32_t)(int32_t)(int16_t)r->d[0];   /* 0x0960D8 ext.l d0 */
    q = d0 / 0x3Cu;                             /* 0x0960DA divu.w #$3c, d0 */
    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0x3Cu) << 16) | q;
    }
    d0 = (uint32_t)(int32_t)(int16_t)d0;        /* 0x0960DE ext.l d0 */
    q = d0 / 0xAu;                              /* 0x0960E0 divu.w #$a, d0 */
    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0xAu) << 16) | q;
    }
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    tens = (uint16_t)d0;
    if (tens != 0u) {                           /* 0x0960E4..0x0960E6 tst.w d0 ; beq.b $9610a */
        d1w = (uint16_t)(d1w - 4u);             /* 0x0960E8 subq.w #$4, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        push_word(m, r, 0u);                    /* 0x0960EA move.w #$0, -(a7) */
        push_word(m, r, 0x01B8u);               /* 0x0960EE move.w #$1b8, -(a7) */
        push_word(m, r, d2w);                   /* 0x0960F2 move.w d2, -(a7) */
        push_word(m, r, d1w);                   /* 0x0960F4 move.w d1, -(a7) */
        push_word(m, r, 0u);                    /* 0x0960F6 move.w #$0, -(a7) */
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)tens * 4))); /* 0x0960FA move.l (a0, d0.w * 4), -(a7) */
        push_long(m, r, 0x00096104u);           /* 0x0960FE jsr $2a70.l */
        rc = Pb_002A70(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 14u;                         /* 0x096104 lea.l $e(a7), a7 */
        d1w = (uint16_t)(d1w + 8u);             /* 0x096108 addq.w #$8, d1 */
        r->d[1] = set_word(r->d[1], d1w);
    }

    d0 = (d0 >> 16) | (d0 << 16);               /* 0x09610A swap d0 */
    r->d[0] = d0;
    push_word(m, r, 0u);                        /* 0x09610C move.w #$0, -(a7) */
    push_word(m, r, 0x01B8u);                   /* 0x096110 move.w #$1b8, -(a7) */
    push_word(m, r, d2w);                       /* 0x096114 move.w d2, -(a7) */
    push_word(m, r, d1w);                       /* 0x096116 move.w d1, -(a7) */
    push_word(m, r, 0u);                        /* 0x096118 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4))); /* 0x09611C move.l (a0, d0.w * 4), -(a7) */
    push_long(m, r, 0x00096126u);               /* 0x096120 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x096126 lea.l $e(a7), a7 */

    r->a[7] += 4u;                              /* 0x09612A rts */
    return 0;
}
