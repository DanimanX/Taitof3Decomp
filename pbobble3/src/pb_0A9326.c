/* ROM 0x0A9326: map ASCII char D0.b and font style D1.b to sprite/tile data pointer A1 */
#include "pb_auto.h"

int Pb_0A9326(const f3mem_t *m, f3regs_t *r)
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

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)style; /* 0x0A932E ext.w d1 */
    tbl = rd32(m, 0x0A9414u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 4u); /* 0x0A9330 */
    r->a[1] = tbl;

    if (style == 3u) {                              /* 0x0A9338..0x0A933C */
        ch = (uint8_t)(ch - 0x30u);                 /* 0x0A933E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch >= 0x0Au) {                          /* 0x0A9342..0x0A934A */
            r->a[1] = 0x00017E24u;                  /* 0x0A940C */
            r->a[7] += 4u;
            return 0;
        }
    } else if (ch >= 0x30u && ch < 0x3Au) {         /* 0x0A9352..0x0A935C */
        ch = (uint8_t)(ch - 0x30u);                 /* 0x0A935E */
    } else if (ch >= 0x41u && ch < 0x5Bu) {         /* 0x0A9366..0x0A9370 */
        ch = (uint8_t)((uint8_t)(ch - 0x41u) + 0x0Au); /* 0x0A9372..0x0A9376 */
    } else if (ch == 0x2Eu) {                       /* 0x0A937E */
        ch = 0x25u;                                 /* 0x0A9384 */
    } else if (ch == 0x2Cu) {                       /* 0x0A938A */
        ch = 0x24u;                                 /* 0x0A9390 */
    } else if (ch == 0x26u) {                       /* 0x0A9396 */
        ch = 0x26u;                                 /* 0x0A939C */
    } else if (ch == 0x3Cu) {                       /* 0x0A93A8 */
        if (style != 0u) {                          /* 0x0A93AE..0x0A93B0 */
            ch = 0x27u;                             /* 0x0A93A2 */
        }
    } else if (ch == 0x27u) {                       /* 0x0A93B4 */
        if (style == 0u) {                          /* 0x0A93BA..0x0A93BC */
            ch = 0x27u;                             /* 0x0A93BE */
        } else {
            r->a[1] = 0x00017E24u;                  /* 0x0A940C */
            r->a[7] += 4u;
            return 0;
        }
    } else if (ch == 0x22u) {                       /* 0x0A93C4 */
        ch = 0x27u;                                 /* 0x0A93CA */
    } else if (ch == 0x2Du) {                       /* 0x0A93D0 */
        ch = 0x2Au;                                 /* 0x0A93D6 */
    } else if (ch == 0x28u) {                       /* 0x0A93DC */
        ch = 0x28u;                                 /* 0x0A93E2 */
    } else if (ch == 0x29u) {                       /* 0x0A93E8 */
        ch = 0x29u;                                 /* 0x0A93EE */
    } else {
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;
        return 0;
    }

    idx = (int16_t)(int8_t)ch;                      /* 0x0A9404 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)idx;
    r->a[1] = rd32(m, tbl + (uint32_t)(int32_t)idx * 4u); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}
