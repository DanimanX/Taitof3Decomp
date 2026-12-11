/* ROM 0x002B58: Execute raw palette copy command then drain remaining queue at 0x40159C */
#include "gl_auto.h"

/* 0x002B58..0x002B68: copy (d7+1) palette longs from (a0) to C-RAM 0x440000 + offset */
static void pal_raw_copy(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d7 = rd16(m, a0);                          /* 0x002B58 move.w (a0)+, d7 */
    uint32_t a1;

    a0 += 2u;
    a1 = 0x440000u + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x002B5A..0x002B60 */
    a0 += 4u;                                           /* 0x002B62 addq.l #2, a0 */
    do {                                                /* 0x002B64..0x002B66 */
        wr32(m, a1, rd32(m, a0));
        a0 += 4u;
        a1 += 4u;
    } while (d7-- != 0u);

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
}

int Gl_002B58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    pal_raw_copy(m, r);                                 /* 0x002B58..0x002B6A bra.b $2b3e */

    while (r->a[0] < rd32(m, a5 - 0x5DA4u)) {           /* 0x002B3E..0x002B42 cmpa.l -$5da4(a5),a0; bcc $2b28 */
        uint16_t cmd = rd16(m, r->a[0]);                /* 0x002B44 move.w (a0)+, d0 */

        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if (cmd == 0u) {                                /* 0x002B46..0x002B58 cmd 0: raw copy */
            pal_raw_copy(m, r);
        } else if (cmd == 1u) {                         /* 0x002BB4 (no capture reaches it yet, not counted) */
            return Gl_002BB4(m, r);
        } else if (cmd == 2u) {                         /* 0x002B6C (no capture reaches it yet, not counted) */
            return Gl_002B6C(m, r);
        } else {
            return -1;
        }
    }

    wr32(m, a5 - 0x5DA4u, 0x0040159Cu);                 /* 0x002B28 move.l #$40159c, -$5da4(a5) */
    r->a[7] += 4u;                                      /* 0x002B30 rts */
    return 0;
}
