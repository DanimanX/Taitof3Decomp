/* ROM 0x080EC6: Trigger boss shoulder cannon spawn/deployment for left and right sides. */
#include "gl_auto.h"

static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x6209u);
    wr8(m, a5 + 0x6209u, nb);

    if ((nb & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        d7 = 0x002Fu;
        do {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
        } while (--d7 != 0xFFFFu);
    } else {
        a1 = 0x00414208u;
        d7 = 0x002Fu;
        do {
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            a1 += 0x180u;
        } while (--d7 != 0xFFFFu);
    }

    if (found) {
        wr16(m, a1, d3);
        wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);
        wr32(m, a1 + 0x3Cu, 0u);
        wr16(m, a1 + 0x34u, 0u);
        wr16(m, a1 + 0x3Au, 0u);
        wr16(m, a1 + 0x24u, 0x07FFu);
        wr16(m, a1 + 0x26u, 0x07FFu);
    } else {
        a1 = 0u;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    r->a[1] = a1;
}

/* ROM 0x03BBAA: Allocate a linked child object with parent pointer and script in A0. */
static void sub_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[4] = rd32(m, a4 + 0x46u);          /* 0x03BBAA move.l $46(a4), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x03BBAE move.w d0, d4 */
    r->d[3] = 0xBu;                         /* 0x03BBB0 moveq #$b, d3 */
    push_long(m, r, 0x03BBB8u);             /* 0x03BBB2 jsr $3a3b8.l */
    sub_03A3B8(m, r);
    if (r->a[1] != 0u) {                    /* 0x03BBB8 beq.b $3bbc6 */
        wr32(m, r->a[1] + 0x64u, r->a[0]);  /* 0x03BBBA move.l a0, $64(a1) */
        r->a[0] = a4 + 8u;                  /* 0x03BBBE lea.l $8(a4), a0 */
        wr32(m, r->a[1] + 0x60u, r->a[0]);  /* 0x03BBC2 move.l a0, $60(a1) */
    }
    r->a[7] += 4u;                          /* 0x03BBC6 rts */
}

static void sub_082F00_common(const f3mem_t *m, f3regs_t *r, int32_t dx, uint32_t ret_pc)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = rd32(m, a4 + 8u) + (uint32_t)dx;
    r->d[1] = rd32(m, a4 + 0xCu) + 0x1800u;
    r->d[2] = 0u;
    r->d[3] = 0xFu;
    r->d[4] = set_word(r->d[4], 0x1Cu);
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x7F08u) & 3u);
    push_long(m, r, ret_pc);
    sub_03A3B8(m, r);
    if (r->a[1] != 0u) {
        wr32(m, r->a[1] + 0x28u, 0x082F90u);
        wr32(m, r->a[1] + 0x18u, 0u);
        wr32(m, r->a[1] + 0x1Cu, 0u);
        wr32(m, r->a[1] + 0x20u, 0x40u);
    }
    r->a[7] += 4u;
}

int Gl_080EC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t state;

    state = rd16(m, a4 + 0x6Cu);
    if (((uint16_t)(state - 6u) & 0x8000u) != 0u) { /* 0x080EC6 cmpi.w #$6, $6c(a4); bpl.b $80f00 */
        /* 0x080ECE (no capture reaches it yet, not counted) */
        if (state == 5u) {
            wr16(m, a4 + 0x6Cu, 6u);
            r->d[0] = 0u;
            r->a[0] = 0x0825E2u;
            push_long(m, r, 0x080EE8u);
            sub_03BBAA(m, r);
        } else {
            wr16(m, a4 + 0x6Cu, 6u);
            r->d[0] = 0u;
            r->a[0] = 0x0824BEu;
            push_long(m, r, 0x080EFCu);
            sub_03BBAA(m, r);
            push_long(m, r, 0x080F00u);
            sub_082F00_common(m, r, -0x6000, 0x082F2Cu);
        }
    }

    state = rd16(m, a4 + 0x6Eu);
    if (((uint16_t)(state - 6u) & 0x8000u) != 0u) { /* 0x080F00 cmpi.w #$6, $6e(a4); bpl.b $80f3a */
        if (state == 5u) {                          /* 0x080F08 cmpi.w #$5, $6e(a4); bne.b $80f24 */
            /* 0x080F10 (no capture reaches it yet, not counted) */
            wr16(m, a4 + 0x6Eu, 6u);
            r->d[0] = 1u;
            r->a[0] = 0x0825E2u;
            push_long(m, r, 0x080F22u);
            sub_03BBAA(m, r);
        } else {
            wr16(m, a4 + 0x6Eu, 6u);                /* 0x080F24 move.w #$6, $6e(a4) */
            r->d[0] = 1u;                           /* 0x080F2A moveq #$1, d0 */
            r->a[0] = 0x0824BEu;                    /* 0x080F2C lea.l $824be(pc), a0 */
            push_long(m, r, 0x080F36u);             /* 0x080F30 jsr $3bbaa.l */
            sub_03BBAA(m, r);
            push_long(m, r, 0x080F3Au);             /* 0x080F36 jsr $82f48(pc) */
            sub_082F00_common(m, r, 0x6000, 0x082F74u);
        }
    }

    r->a[7] += 4u;                                  /* 0x080F3A rts */
    return 0;
}
