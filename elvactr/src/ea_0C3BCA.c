/* ROM 0x0C3BCA: spawn one enemy from the template at A4+0x9C. 0x0C3A90
 * claims a free 0x20-byte slot in the A4+0x414 array (cursor A4+0x212, count
 * A4+0x14E, slot table A4+0x190); on success the slot's position longs are
 * built from the template's signed X/Y byte pair (index 6, mirrored through
 * the low byte of A4+0x6A) plus the A4+0xA0/A4+0xA4 origin, the slot's id
 * byte and its callback 0x0C446C, then the A4+0xB2/A4+0xB4 "triple shot"
 * counter is aged. D0 = -1 either way. */
#include "ea_auto.h"

/* 0x0C3A90: claim the next free slot of the A4+0x414 array, whose first byte
 * is 0xFF once taken; the slot pointer also lands in the table at
 * A4+0x190+4*count. D0 = 0xFF on success, 0 when the count A4+0x14E is
 * already 0xF (D0/D1/A1 are saved and restored either way; the caller reads
 * the Z flag and A0). */
static int alloc_slot(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t base = a4 + 0x414u;
    uint16_t d0, d1;
    uint32_t a0;

    if ((int16_t)rd16(m, a4 + 0x14Eu) >= 0xF)       /* 0x0C3A94 cmpi.w #$f,$14e(a4) / bge */
        return 0;                                   /* 0x0C3AD4 moveq #$0,d0 */
    d0 = rd16(m, a4 + 0x212u);                      /* 0x0C3A9C move.w $212(a4),d0 */
    for (;;) {
        d0 = (uint16_t)((d0 + 1u) & 0x000Fu);       /* 0x0C3AA4 addq.w #1 / 0x0C3AA6 andi.w #$f */
        d1 = (uint16_t)(d0 << 5);                   /* 0x0C3AAA/0x0C3AAC lsl.w #$5,d1 */
        if (!(rd8(m, base + (uint32_t)d1) & 0x80u))  /* 0x0C3AAE tst.b / 0x0C3AB2 bmi */
            break;
    }
    wr16(m, a4 + 0x212u, d0);                       /* 0x0C3AB4 */
    a0 = base + (uint32_t)d1;                       /* 0x0C3AB8 adda.w d1,a0 */
    wr8(m, a0, 0xFFu);                              /* 0x0C3ABA st.b (a0) */
    wr16(m, a4 + 0x14Eu, (uint16_t)(rd16(m, a4 + 0x14Eu) + 1u)); /* 0x0C3ABC */
    wr32(m, a4 + 0x190u + 4u * (uint32_t)rd16(m, a4 + 0x14Eu), a0); /* 0x0C3AC4/8 */
    r->a[0] = a0;
    return 1;                                       /* 0x0C3ACC moveq #$ff,d0 (Z clear) */
}

/* 0x0BFA46: from the template at the long argument, read the word of the
 * (index, mirror) entry at +0xA and split it into two signed bytes: the high
 * byte is the X offset (bits 16..23 of the word, bfexts), the low byte the Y
 * offset (ext.w). A negative index or an index above 3 leaves 0/0. With the
 * mirror flag the X offset is negated and shifted inside the width ((word at
 * +2 of the descriptor the template points at)+1 tiles, 16 pixels each).
 * The two results replace the long argument on the stack (words at 0x14 and
 * 0x16 of the frame). */
static void pose_from_template(const f3mem_t *m, f3regs_t *r, uint32_t obj,
                               uint16_t index, uint16_t mirror,
                               uint32_t *out_x, uint32_t *out_y)
{
    uint32_t a0 = obj;
    uint32_t d0 = 0, d1 = 0, d2 = (uint32_t)index;
    uint32_t x = 0, y = 0;

    (void)r;
    if ((int16_t)d2 >= 0) {                         /* 0x0BFA56 bmi */
        if (d2 <= 3u && (int16_t)mirror != 0)       /* 0x0BFA58 bhi / 0x0BFA5E beq */
            d2 = (uint16_t)(d2 ^ 1u);               /* 0x0BFA64 eori.w #$1,d2 */
        d1 = rd16(m, a0 + 0x0Au + 2u * d2);         /* 0x0BFA68 move.w $a(a0,d2.w),d1 */
        d0 = (uint32_t)(int32_t)(int8_t)(uint8_t)(d1 >> 8); /* 0x0BFA6C bfexts d1{16:8} */
        d1 = (uint32_t)(int32_t)(int8_t)(uint8_t)d1;        /* 0x0BFA70 ext.w d1 */
    }
    if ((int16_t)mirror != 0) {                     /* 0x0BFA72 tst.w $1a(a7) */
        uint32_t d2b;
        d0 = (uint16_t)(0u - (uint16_t)d0);         /* 0x0BFA78 neg.w d0 */
        /* 0x0BFA7A move.w ([a0],$2),d2 -- memory indirect through the long at
         * the template, plus the 2-byte outer displacement. */
        d2b = rd16(m, rd32(m, a0) + 2u);
        d2b = (uint16_t)(d2b + 1u);                 /* 0x0BFA80 addq.w #1,d2 */
        d2b = (uint16_t)(d2b << 4);                 /* 0x0BFA82 lsl.w #4,d2 */
        d2b = (uint16_t)(d2b - 1u);                 /* 0x0BFA84 subq.w #1,d2 */
        d0 = (uint16_t)((uint16_t)d0 + (uint16_t)d2b); /* 0x0BFA86 add.w d2,d0 */
    }
    x = (uint16_t)d0;
    y = (uint16_t)d1;
    *out_x = x;
    *out_y = y;
}

int Ea_0C3BCA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];

    wr16(m, a4 + 0x82Eu, (uint16_t)r->d[1]);        /* 0x0C3BCA move.w d1,$82e(a4) */
    if (alloc_slot(m, r)) {                         /* 0x0C3BCE bsr / 0x0C3BD2 beq */
        uint32_t d0, d1;
        uint16_t d2 = rd16(m, a4 + 0x6Au);          /* 0x0C3BD4 move.w $6a(a4),d2 */
        uint32_t obj = rd32(m, a4 + 0x9Cu);         /* 0x0C3BDE move.l $9c(a4),-(a7) */

        a0 = r->a[0];
        /* 0x0C3BD8..0x0C3BE2: push d2, 6 and the template; the callee
         * overwrites the two words of the template argument. */
        pose_from_template(m, r, obj, 0x0006u, d2, &d0, &d1);

        d0 = (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0A0u)); /* 0x0C3BEE */
        d1 = (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0A4u)); /* 0x0C3BF2 */
        d0 = ((uint16_t)d0 << 16) | 0x8000u;        /* 0x0C3BF6 swap / 0x0C3BFA */
        d1 = ((uint16_t)d1 << 16) | 0x8000u;        /* 0x0C3BF8 swap / 0x0C3BFE */
        r->d[0] = d0;
        r->d[1] = d1;
        wr32(m, a0 + 8u, d0);                       /* 0x0C3C02 */
        wr32(m, a0 + 0x0Cu, d1);                    /* 0x0C3C06 */
        wr8(m, a0 + 1u, (uint8_t)d2);               /* 0x0C3C0A move.b d2,$1(a0) */
        wr32(m, a0 + 4u, 0x000C446Cu);              /* 0x0C3C0E */
        wr16(m, a0 + 2u, 0x003Cu);                  /* 0x0C3C16 */
        if (rd16(m, a4 + 0x0B2u) != 0)              /* 0x0C3C1C tst.w / beq */
            wr16(m, a0 + 2u, 0x0028u);              /* 0x0C3C22 */
    }

    if (rd16(m, a4 + 0x0B2u) != 0) {                /* 0x0C3C28 tst.w $b2(a4) */
        uint16_t v = (uint16_t)(rd16(m, a4 + 0x0B4u) - 1u); /* 0x0C3C2E subq.w #1 */
        wr16(m, a4 + 0x0B4u, v);
        if ((int16_t)v <= 0) {                      /* 0x0C3C32 bgt */
            wr16(m, a4 + 0x0B4u, 0u);               /* 0x0C3C34 clr.w */
            wr16(m, a4 + 0x0B2u, 0u);               /* 0x0C3C38 clr.w */
        }
    }
    r->d[0] = 0xFFFFFFFFu;                          /* 0x0C3C3C moveq #$ff,d0 */
    r->a[7] += 4u;                                  /* 0x0C3C3E rts */
    return 0;
}
