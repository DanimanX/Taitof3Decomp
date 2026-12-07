/* ROM 0x01311A: Execute scroll layer tilemap stream commands from (A4+0x1C) into tilemap RAM */
#include "gl_auto.h"

/* ROM 0x0024A4: Clear (D0+1)x(D1+1) tilemap longs at A0 with stride 0x100 */
static int sub_0024A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    uint16_t d0w = (uint16_t)r->d[0];

    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0024A4 move.w d2, -(a7) */
    for (;;) {
        uint16_t cnt;

        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0024A8 swap d1 */
        d1 = (d1 & 0xFFFF0000u) | d0w;              /* 0x0024AA move.w d0, d1 */
        a1 = a0;                                    /* 0x0024AC lea (a0), a1 */
        cnt = (uint16_t)d1;
        for (;;) {
            wr32(m, a1, 0u);                        /* 0x0024AE move.l d2, (a1)+ */
            a1 += 4u;
            cnt = (uint16_t)(cnt - 1u);             /* 0x0024B0 dbra d1, $24ae */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;
        a0 += 0x100u;                               /* 0x0024B4 lea $100(a0), a0 */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0024B8 swap d1 */
        cnt = (uint16_t)((uint16_t)d1 - 1u);        /* 0x0024BA dbra d1, $24a8 */
        d1 = (d1 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0024BE move.w (a7)+, d2 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                              /* 0x0024C0 rts */
    return 0;
}

int Gl_01311A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w4 = rd16(m, a4 + 4u);                 /* 0x01311A */
    uint32_t a3 = rd32(m, 0x0131D8u + (uint32_t)((int32_t)(int16_t)w4 * 4)) + 0x1000u; /* 0x01311E..0x013124 */
    uint16_t w1a = (uint16_t)(rd16(m, a4 + 0x1Au) + 0x40u); /* 0x013128..0x01312C */
    uint32_t a2;
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | w1a;

    wr16(m, a4 + 0x1Au, w1a);                       /* 0x013130 */
    w1a = (uint16_t)((w1a + 0x140u) & 0x03F0u);     /* 0x013134..0x013138 */
    w1a >>= 2;                                      /* 0x01313C */
    d0 = (d0 & 0xFFFF0000u) | w1a;
    a3 = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)w1a); /* 0x01313E adda.w d0, a3 */
    a2 = rd32(m, a4 + 0x1Cu);                       /* 0x013140 */

    for (;;) {
        uint16_t cmd = rd16(m, a2);                 /* 0x013144 move.w (a2)+, d0 */
        a2 += 2u;
        d0 = (d0 & 0xFFFF0000u) | cmd;
        if ((cmd & 0x8000u) == 0u) {                /* 0x013146 bmi $13186 */
            uint32_t a0 = a3;
            int16_t dy = (int16_t)(int8_t)rd8(m, a2++); /* 0x013150..0x013152 */
            int32_t dy_l = (int32_t)dy << 8;        /* 0x013154 asl.l #8, d1 */
            int16_t dx;
            uint32_t l, d2, rot_l;
            uint16_t idx;

            d0 = (d0 & 0xFFFF0000u) | (cmd & 0x01FFu); /* 0x013148 */
            d0 = (d0 >> 16) | (d0 << 16);           /* 0x01314C swap d0 */
            a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(uint16_t)dy_l); /* 0x013156 */
            dx = (int16_t)((int8_t)rd8(m, a2++) * 4); /* 0x013158..0x01315E */
            a0 = (uint32_t)((int32_t)a0 + dx);      /* 0x013160 */

            l = rd32(m, a2);                        /* 0x013162 move.l (a2)+, d1 */
            a2 += 4u;
            d2 = l & 0x0FFFFFFFu;                   /* 0x013164..0x013166 */
            rot_l = (l << 3) | (l >> 29);           /* 0x01316E rol.l #3, d1 */
            idx = (uint16_t)(rot_l & 7u);           /* 0x013170 andi.w #7, d1 */

            r->d[0] = d0;
            r->d[1] = (rot_l & 0xFFFF0000u) | idx;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[1] = d2;
            r->a[2] = a2;
            r->a[3] = a3;

            switch (idx) {                          /* 0x013174 jsr ([$230d4, pc, d1.w*4]) */
            case 0u:
                push_long(m, r, 0x01317Au);
                Gl_001F7C(m, r);
                break;
            default:
                /* 0x013174 (no capture reaches other jump-table indices yet, not counted) */
                return -1;
            }
            d0 = r->d[0];
            if ((rd8(m, a2) & 0x40u) != 0u) {       /* 0x01317A btst #6, (a2) */
                break;
            }
        } else {
            uint8_t op = (uint8_t)(cmd & 0x00FFu);  /* 0x013186 andi.w #$ff, d0 */
            d0 = (d0 & 0xFFFF0000u) | op;
            if (op == 0u) {                         /* 0x01318A beq $131a8 */
                uint32_t a0 = a3;
                int16_t dy = (int16_t)(int8_t)rd8(m, a2++); /* 0x0131AA..0x0131AC */
                int32_t dy_l = (int32_t)dy << 8;    /* 0x0131AE */
                int16_t dx;

                a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(uint16_t)dy_l); /* 0x0131B0 */
                dx = (int16_t)((int8_t)rd8(m, a2++) * 4); /* 0x0131B2..0x0131B8 */
                a0 = (uint32_t)((int32_t)a0 + dx);  /* 0x0131BA */
                r->d[1] = rd8(m, a2++);             /* 0x0131BC..0x0131BE */
                r->d[0] = rd8(m, a2++);             /* 0x0131C0..0x0131C2 */
                r->a[0] = a0;
                r->a[2] = a2;
                r->a[3] = a3;
                push_long(m, r, 0x0131CAu);         /* 0x0131C4 jsr $24a4.l */
                sub_0024A4(m, r);
                d0 = r->d[0];
                if ((rd8(m, a2) & 0x40u) != 0u) {   /* 0x0131CA btst #6, (a2) */
                    break;
                }
            } else {
                /* 0x01318C..0x0131A6 (no capture reaches it yet, not counted) */
                return -1;
            }
        }
    }

    wr32(m, a4 + 0x1Cu, a2);                        /* 0x013180 / 0x0131D2 */
    r->d[0] = d0;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                              /* 0x013184 / 0x0131D6 rts */
    return 0;
}
