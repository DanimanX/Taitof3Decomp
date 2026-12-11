/* ROM 0x06A544: advance the 4 weapon/pod slots at A4+0x140 toward their Y targets
 * (calling Gl_06A8EE), or once all slots are idle/deployed (0 or 5) set A4+0x6A = 1
 * and transition A4+0x60 to 0x06A67C. */
#include "gl_auto.h"

/* 0x0B562A (no capture reaches it yet, not counted): sound gate helper. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Gl_06A544(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d0w, d1w, d2w;

    /* 0x06A544 move.l #$6a54c,$60(a4) */
    wr32(m, a4 + 0x60u, 0x0006A54Cu);

    /* 0x06A54C..0x06A566 count slots != 0 and != 5 */
    a3 = a4 + 0x140u;
    d0w = 3u;
    d1w = 0u;
    for (int i = 0; i < 4; i++) {
        d2w = rd16(m, a3);
        if (d2w != 0u && d2w != 5u)
            d1w = (uint16_t)(d1w + 1u);
        a3 += 0x30u;
        d0w = (uint16_t)(d0w - 1u);
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[3] = a3;

    /* 0x06A56A tst.w d1 ; beq.w $6a66e */
    if (d1w == 0u) {
        /* 0x06A66E move.w #$1,$6a(a4) ; 0x06A674 move.l #$6a67c,$60(a4) */
        wr16(m, a4 + 0x6Au, 1u);
        wr32(m, a4 + 0x60u, 0x0006A67Cu);
        a3 = a4 + 0x140u;                           /* 0x06A67C */
        r->d[7] = 0u;                               /* 0x06A680 moveq #0,d7 */
        for (int i = 0; i < 4; i++) {
            r->d[0] = rd32(m, a5 - 0x294Cu);        /* 0x06A682 */
            wr32(m, a3 + 0xCu, rd32(m, a3 + 0xCu) + r->d[0]); /* 0x06A686 */
            a3 += 0x30u;                            /* 0x06A68A */
            r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u)); /* 0x06A68E */
        }
        r->a[3] = a3;
        /* 0x06A698 jsr $6a8ee(pc) */
        push_long(m, r, 0x0006A69Cu);
        Gl_06A8EE(m, r);
        r->a[7] = sp + 4u;                          /* 0x06A69C rts */
        return 0;
    }

    /* 0x06A570..0x06A66C (no capture reaches it yet, not counted) */
    a3 = a4 + 0x140u;
    r->d[7] = 0u;
    for (int i = 0; i < 4; i++) {
        uint32_t d0 = rd32(m, a5 - 0x294Cu);
        wr32(m, a3 + 0xCu, rd32(m, a3 + 0xCu) + d0);
        r->d[0] = d0;
        d2w = rd16(m, a3);
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w == 0u || d2w == 5u)
            goto next_slot;
        if (d2w == 4u)
            goto snap_done;
        if (d2w != 3u) {
            r->d[0] = (uint32_t)((int32_t)rd32(m, a3 + 0xCu) >> 8);
            if ((r->d[7] & 1u) != 0u) {
                push_long(m, r, 0x0006A5ACu);
                Gl_01B3E4(m, r);
                r->d[0] = ((uint32_t)(int32_t)(int16_t)r->d[0] << 8) + 0xFFFFD800u;
                if ((int32_t)r->d[0] > (int32_t)rd32(m, a3 + 0x10u))
                    wr32(m, a3 + 0x10u, r->d[0]);
            } else {
                push_long(m, r, 0x0006A5C8u);
                Gl_01B3AC(m, r);
                r->d[0] = ((uint32_t)(int32_t)(int16_t)r->d[0] << 8) - 0xFFFFD800u;
                if ((int32_t)r->d[0] < (int32_t)rd32(m, a3 + 0x10u))
                    wr32(m, a3 + 0x10u, r->d[0]);
            }
        }
        r->d[0] = rd32(m, a3 + 0x10u);
        if ((int32_t)r->d[0] >= 0) {
            if ((int32_t)r->d[0] <= (int32_t)rd32(m, a3 + 8u))
                goto snap_done;
        } else {
            if ((int32_t)r->d[0] >= (int32_t)rd32(m, a3 + 8u))
                goto snap_done;
        }
        r->d[0] = rd32(m, a3 + 0x10u) - rd32(m, a3 + 8u);
        r->d[1] = (int32_t)r->d[0] >= 0 ? r->d[0] : (uint32_t)(-(int32_t)r->d[0]);
        if ((int32_t)r->d[1] > 0x300) {
            r->d[0] = (r->d[7] & 1u) != 0u ? 0x00000300u : 0xFFFFFD00u;
            wr32(m, a3 + 8u, rd32(m, a3 + 8u) + r->d[0]);
            wr16(m, a3, 3u);
            wr16(m, a3 + 0x24u, 0u);
        } else {
            r->d[1] = (r->d[7] & 1u) != 0u ? 0x00000800u : 0xFFFFF800u;
            wr32(m, a3 + 8u, rd32(m, a3 + 8u) - r->d[1]);
            wr16(m, a3, 4u);
            r->a[3] = a3;
            push_long(m, r, 0x0006A640u);
            Gl_06BFE8(m, r);
            push_word(m, r, 0x0053u);
            push_long(m, r, 0x0006A64Au);
            if (request_sound(m, r) < 0)
                return -1;
            r->a[7] += 2u;
        }
        goto next_slot;
    snap_done:
        r->d[0] = rd32(m, a3 + 0x10u);
        wr32(m, a3 + 8u, r->d[0]);
        wr16(m, a3, 5u);
    next_slot:
        a3 += 0x30u;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));
    }
    r->a[3] = a3;
    push_long(m, r, 0x0006A66Cu);
    Gl_06A8EE(m, r);
    r->a[7] = sp + 4u;
    return 0;
}
