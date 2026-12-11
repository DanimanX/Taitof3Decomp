/* ROM 0x01DDA6: initialise layer 0, run its first scroll update and advance the script selector at a terminator. */
#include "gl_auto.h"

/* ROM 0x0024A4: clear a rectangle of tile RAM with a row stride of 0x100 bytes. */
static void clear_tile_rectangle(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                   /* 0x0024A4 move.w */
    r->d[2] = 0u;                                        /* 0x0024A6 moveq */
    uint16_t rows = (uint16_t)r->d[1];                   /* 0x0024A8 swap */
    do {
        uint16_t columns = (uint16_t)r->d[0];           /* 0x0024AA move.w */
        r->a[1] = r->a[0];                               /* 0x0024AC lea */
        do {
            wr32(m, r->a[1], 0u);                        /* 0x0024AE move.l */
            r->a[1] += 4u;
        } while (columns-- != 0u);                       /* 0x0024B0 dbra */
        r->a[0] += 0x100u;                               /* 0x0024B4 lea */
    } while (rows-- != 0u);                              /* 0x0024B8, 0x0024BA */
    r->d[1] = 0xFFFFFFFFu;
    r->d[2] = rd16(m, r->a[7]);                          /* 0x0024BE move.w */
    r->a[7] += 6u;                                       /* 0x0024BE, 0x0024C0 */
}

/* ROM 0x01310A: execute the next tile script group after each 0x40 units of scroll. */
static int update_tiles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t offset = rd16(m, a4 + 0x1Au);
    int16_t delta = (int16_t)(rd16(m, a4 + 0x18u) - offset); /* 0x01310A, 0x01310E */
    r->d[0] = set_word(r->d[0], (uint16_t)delta);
    if (delta < 0x40) {                                  /* 0x013112, 0x013116 */
        r->a[7] += 4u;                                   /* 0x013118 rts */
        return 0;
    }

    int16_t layer = (int16_t)rd16(m, a4 + 4u);           /* 0x01311A move.w */
    r->a[3] = rd32(m, 0x0131D8u + (uint32_t)(layer * 4)) + 0x1000u; /* 0x01311E, 0x013124 */
    offset += 0x40u;                                     /* 0x013128, 0x01312C */
    wr16(m, a4 + 0x1Au, offset);                         /* 0x013130 move.w */
    r->a[3] += ((offset + 0x140u) & 0x3F0u) >> 2;        /* 0x013134..0x01313E */
    r->a[2] = rd32(m, a4 + 0x1Cu);                        /* 0x013140 movea.l */

    do {
        uint16_t cmd = rd16(m, r->a[2]);                 /* 0x013144 move.w */
        r->a[2] += 2u;
        if ((int16_t)cmd < 0) {                          /* 0x013146 bmi */
            uint16_t op = cmd & 0xFFu;                  /* 0x013186 andi.w */
            r->d[0] = set_word(r->d[0], op);
            if (op == 0u) {                             /* 0x01318A beq */
                r->a[0] = r->a[3];                      /* 0x0131A8 lea */
                int32_t row = (int8_t)rd8(m, r->a[2]++); /* 0x0131AA..0x0131B0 */
                int32_t col = (int8_t)rd8(m, r->a[2]++); /* 0x0131B2..0x0131BA */
                r->a[0] += (uint32_t)(row * 0x100 + col * 4);
                r->d[1] = rd8(m, r->a[2]++);            /* 0x0131BC, 0x0131BE */
                r->d[0] = rd8(m, r->a[2]++);            /* 0x0131C0, 0x0131C2 */
                push_long(m, r, 0x0131CAu);             /* 0x0131C4 jsr */
                clear_tile_rectangle(m, r);
            } else if (op == 1u) {                      /* 0x01318C, 0x013190 */
                r->a[2] = rd32(m, r->a[2]);             /* 0x01319A (no capture reaches it yet, not counted) */
            } else {
                r->a[2] -= 2u;                          /* 0x013192 (no capture reaches it yet, not counted) */
                break;
            }
        } else {
            r->d[0] = ((uint32_t)(cmd & 0x1FFu) << 16) | (r->d[0] >> 16); /* 0x013148, 0x01314C */
            r->a[0] = r->a[3];                          /* 0x01314E lea */
            r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)rd8(m, r->a[2]++)); /* 0x013150, 0x013152 */
            r->d[1] <<= 8;                              /* 0x013154 asl.l */
            r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[1]; /* 0x013156 adda.w */
            r->d[1] = set_word(r->d[1], (uint16_t)((int8_t)rd8(m, r->a[2]++) * 4)); /* 0x013158..0x01315E */
            r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[1]; /* 0x013160 adda.w */
            uint32_t arg = rd32(m, r->a[2]);            /* 0x013162 move.l */
            r->a[2] += 4u;
            r->d[2] = arg & 0x0FFFFFFFu;                /* 0x013164, 0x013166 */
            r->a[1] = r->d[2];                           /* 0x01316C movea.l */
            uint32_t index = arg >> 29;
            r->d[1] = set_word((arg << 3) | index, index); /* 0x01316E, 0x013170 */
            push_long(m, r, 0x01317Au);                 /* 0x013174 jsr via 0x0130D4 */
            int status;
            switch (index) {
            case 0: status = Gl_001F7C(m, r); break;
            case 1: status = Gl_0021A8(m, r); break;
            case 2: status = Gl_00208C(m, r); break;
            case 3: status = Gl_002320(m, r); break;
            case 4: status = Gl_002000(m, r); break;
            case 5: status = Gl_002260(m, r); break;
            case 6: status = Gl_002116(m, r); break;
            case 7: status = Gl_0023DE(m, r); break;
            default: return -1;
            }
            if (status < 0)
                return -1;
        }
    } while ((rd8(m, r->a[2]) & 0x40u) == 0u);           /* 0x01317A, 0x01317E, 0x01319C, 0x0131A0, 0x0131CA, 0x0131CE */

    wr32(m, a4 + 0x1Cu, r->a[2]);                         /* 0x013180, 0x013194, 0x0131A2, 0x0131D2 */
    r->a[7] += 4u;                                       /* 0x013184, 0x013198, 0x0131A6, 0x0131D6 */
    return 0;
}

int Gl_01DDA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x01DDACu);                          /* 0x01DDA6 jsr */
    if (Gl_013000(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x40u, 0u);                              /* 0x01DDAC clr.l */
    wr32(m, a4 + 0x44u, 0x20000u);                        /* 0x01DDB0 move.l */
    wr16(m, a4 + 0x16u, 0x0103u);                         /* 0x01DDB8 move.w */
    r->d[0] = 0x20000u;                                  /* 0x01DDBE move.l */
    r->d[1] = set_word(r->d[1], 0xAAABu);                /* 0x01DDC4 move.w */
    r->a[0] = 0x01F27Eu;                                 /* 0x01DDC8 lea */
    push_long(m, r, 0x01DDD2u);                          /* 0x01DDCC jsr */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x30u, 0xFFu);                           /* 0x01DDD2 st.b */
    wr32(m, a4 + 0x48u, 0x01DE3Cu);                       /* 0x01DDD6 move.l */
    r->a[0] = rd32(m, a4 + 0x48u);                        /* 0x01DDDE movea.l */
    wr32(m, a4 + 0x1Cu, rd32(m, r->a[0] + 2u));          /* 0x01DDE2 move.l */
    wr16(m, a4 + 0x4Cu, 0u);                              /* 0x01DDE8 clr.w */
    wr32(m, a4, 0x01DDF2u);                               /* 0x01DDEC move.l */
    push_long(m, r, 0x01DDF6u);                          /* 0x01DDF2 jsr */
    if (Gl_01D9F0(m, r) < 0)
        return -1;
    push_long(m, r, 0x01DDFCu);                          /* 0x01DDF6 jsr */
    if (update_tiles(m, r) < 0)
        return -1;

    if (rd32(m, rd32(m, a4 + 0x1Cu) + 4u) == 0x0D59AEu) { /* 0x01DDFC, 0x01DE08 */
        /* 0x01DE0C..0x01DE3A (no capture reaches it yet, not counted) */
        uint16_t count = rd16(m, a4 + 0x4Cu) + 1u;
        wr16(m, a4 + 0x4Cu, count);
        r->a[0] = rd32(m, a4 + 0x48u);
        uint16_t limit = rd16(m, r->a[0]);
        r->d[0] = set_word(r->d[0], limit);
        if (limit <= count) {
            wr16(m, a4 + 0x4Cu, 0u);
            if ((int16_t)rd16(m, r->a[0] + 6u) >= 0) {
                r->a[0] += 6u;
                wr32(m, a4 + 0x48u, r->a[0]);
            }
        }
        wr32(m, a4 + 0x1Cu, rd32(m, r->a[0] + 2u));
    }

    r->a[7] += 4u;                                       /* 0x01DE0A rts */
    return 0;
}
