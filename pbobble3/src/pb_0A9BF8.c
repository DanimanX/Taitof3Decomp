/* ROM 0x0A9BF8: draw ASCII string at A1 starting at (D1.w, D2.w) using Pb_002A70 */
#include "pb_auto.h"

/* ROM 0x0A9326: map ASCII char D0.b and font style D1.b to sprite pointer A1 */
static int sub_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t style = (uint8_t)r->d[1];
    uint8_t ch = (uint8_t)r->d[0];
    uint32_t tbl;
    int16_t idx;

    if (style >= 5u) {                              /* 0x0A9326..0x0A932A */
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)style; /* 0x0A932E */
    tbl = rd32(m, 0x0A9414u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 4u); /* 0x0A9330 */
    r->a[1] = tbl;

    if (style == 3u) {                              /* 0x0A9338 */
        ch = (uint8_t)(ch - 0x30u);                 /* 0x0A933E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch >= 0x0Au) {
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
    } else if (ch >= 0x30u && ch < 0x3Au) {         /* 0x0A9352 */
        ch = (uint8_t)(ch - 0x30u);
    } else if (ch >= 0x41u && ch < 0x5Bu) {         /* 0x0A9366 */
        ch = (uint8_t)((uint8_t)(ch - 0x41u) + 0x0Au);
    } else if (ch == 0x2Eu) {                       /* 0x0A937E */
        ch = 0x25u;
    } else if (ch == 0x2Cu) {                       /* 0x0A938A */
        ch = 0x24u;
    } else if (ch == 0x26u) {                       /* 0x0A9396 */
        ch = 0x26u;
    } else if (ch == 0x3Cu) {                       /* 0x0A93A8 */
        if (style != 0u) {
            ch = 0x27u;
        }
    } else if (ch == 0x27u) {                       /* 0x0A93B4 */
        if (style == 0u) {
            ch = 0x27u;
        } else {
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
    } else if (ch == 0x22u) {                       /* 0x0A93C4 */
        ch = 0x27u;
    } else if (ch == 0x2Du) {                       /* 0x0A93D0 */
        ch = 0x2Au;
    } else if (ch == 0x28u) {                       /* 0x0A93DC */
        ch = 0x28u;
    } else if (ch == 0x29u) {                       /* 0x0A93E8 */
        ch = 0x29u;
    } else {
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }

    idx = (int16_t)(int8_t)ch;                      /* 0x0A9404 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)idx;
    r->a[1] = rd32(m, tbl + (uint32_t)(int32_t)idx * 4u); /* 0x0A9406 */
    r->a[7] += 4u;
    return 0;
}

int Pb_0A9BF8(const f3mem_t *m, f3regs_t *r)
{
    uint8_t ch;

    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9BF8 clr.w d0 */

    for (;;) {
        push_long(m, r, r->a[1]);                   /* 0x0A9BFA movem.l a1,-(a7) */
        push_long(m, r, r->d[2]);                   /* 0x0A9BFE movem.l d0-d2,-(a7) */
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);

        ch = rd8(m, r->a[1] + (int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x0A9C02 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9C06 */
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C5E */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);             /* 0x0A9C62 */
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0A9C66 rts */
            return 0;
        }

        if (ch == 0x20u) {                          /* 0x0A9C08..0x0A9C0C */
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C0E */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] &= 0xFFFFFF00u;                 /* 0x0A9C14 move.b #0,d1 */
            push_long(m, r, r->d[0]);               /* 0x0A9C18 */
            push_long(m, r, 0x000A9C20u);           /* 0x0A9C1C bsr.w 0xA9326 */
            sub_0A9326(m, r);
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C20 */
            r->a[7] += 4u;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x0A9C24 */
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C26 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if ((uint8_t)r->d[3] == 0x29u) {        /* 0x0A9C2A */
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 4u)); /* 0x0A9C30 */
            }
            push_word(m, r, 0u);                    /* 0x0A9C34 */
            push_word(m, r, 0x0126u);               /* 0x0A9C38 */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0A9C3C */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0A9C3E */
            push_word(m, r, 0u);                    /* 0x0A9C40 */
            push_long(m, r, r->a[1]);               /* 0x0A9C44 */
            push_long(m, r, 0x000A9C4Cu);           /* 0x0A9C46 jsr 0x2A70 */
            Pb_002A70(m, r);
            r->a[7] += 14u;                         /* 0x0A9C4C */
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u)); /* 0x0A9C50 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0A9C54 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9C58 */
        r->a[7] += 4u;
    }
}
