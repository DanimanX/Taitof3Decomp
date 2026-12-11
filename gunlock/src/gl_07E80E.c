/* ROM 0x07E80E: Initialize the stage boss object and run its initial entry phase. */
#include "gl_auto.h"

/* 0x0B562A (no capture reaches it yet, not counted). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

static int tail_080778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v60 = rd16(m, a4 + 0x60u);

    if ((int16_t)v60 >= 0) {
        wr16(m, a4 + 0x60u, (uint16_t)(v60 + 1u));
    }
    return Gl_08076E(m, r);
}

int Gl_07E80E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, a0, a1;
    uint16_t d1w;
    int32_t diff;

    static const struct {
        uint32_t pc_table;
        uint16_t d0w;
        uint32_t d1;
        uint32_t ret_pc;
    } init_cmds[14] = {
        { 0x07E6C4u, 0x4604u, 9u,  0x07E836u },
        { 0x07E6E2u, 0x45C4u, 9u,  0x07E846u },
        { 0x07E700u, 0x4584u, 9u,  0x07E856u },
        { 0x07E75Au, 0x4884u, 9u,  0x07E866u },
        { 0x07E778u, 0x4844u, 9u,  0x07E876u },
        { 0x07E796u, 0x4804u, 9u,  0x07E886u },
        { 0x07E7F0u, 0x4A04u, 14u, 0x07E896u },
        { 0x07E7D2u, 0x4984u, 14u, 0x07E8A6u },
        { 0x07E7B4u, 0x4904u, 14u, 0x07E8B6u },
        { 0x07E58Eu, 0x4684u, 14u, 0x07E8CCu },
        { 0x07E5CAu, 0x46C4u, 14u, 0x07E8DCu },
        { 0x07E5E8u, 0x4704u, 9u,  0x07E8ECu },
        { 0x07E71Eu, 0x4784u, 14u, 0x07E8FCu },
        { 0x07E73Cu, 0x47C4u, 14u, 0x07E90Cu }
    };

    wr32(m, a4 + 0xC0u, 0x000828E2u);              /* 0x07E80E */
    wr32(m, a4 + 0xC4u, 0x000828E2u);              /* 0x07E816 */
    wr32(m, a4 + 0xC8u, 0x0007E5E8u);              /* 0x07E81E */

    for (int i = 0; i < 14; i++) {                 /* 0x07E826..0x07E906 */
        if (i == 9) {
            wr16(m, a4 + 0x46u, 0x001Au);          /* 0x07E8B6 move.w #$1a, $46(a4) */
        }
        r->a[0] = init_cmds[i].pc_table;
        r->d[0] = set_word(r->d[0], init_cmds[i].d0w);
        r->d[1] = init_cmds[i].d1;
        push_long(m, r, init_cmds[i].ret_pc);
        if (Gl_002C50(m, r) < 0) return -1;
    }

    wr16(m, a4 + 0x36u, 0x45FFu);                  /* 0x07E90C */
    wr16(m, a4 + 0x106u, 0x45FFu);                 /* 0x07E912 */
    wr16(m, a4 + 0x62u, 0x095Fu);                  /* 0x07E918 */
    wr16(m, a4 + 0x64u, 0x095Fu);                  /* 0x07E91E */
    wr16(m, a4 + 0x66u, 0x117Fu);                  /* 0x07E924 */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                  /* 0x07E92A */
    wr16(m, a4 + 0x68u, 0xFFFFu);                  /* 0x07E930 */
    wr16(m, a4 + 0x6Au, 0xFFFFu);                  /* 0x07E936 */
    wr16(m, a4 + 0x74u, 0xFFFFu);                  /* 0x07E93C */
    wr32(m, a4 + 0x3Cu, 0u);                       /* 0x07E942 */
    wr32(m, a4 + 0x70u, 0u);                       /* 0x07E946 */
    wr16(m, a4 + 0x7Cu, 0u);                       /* 0x07E94A */
    wr16(m, a4 + 0x96u, 0u);                       /* 0x07E94E */
    wr16(m, a4 + 0x110u, 0u);                      /* 0x07E952 */
    wr32(m, a4 + 0xB0u, 0u);                       /* 0x07E956 */
    wr32(m, a4 + 0xB4u, 0u);                       /* 0x07E95A */
    wr16(m, a4 + 0x7Eu, 0u);                       /* 0x07E95E */
    wr16(m, a4 + 0xB8u, 0u);                       /* 0x07E962 */
    wr32(m, a4 + 0x108u, 0x00082DC8u);             /* 0x07E966 */
    wr32(m, a4 + 0x04u, 0x0007EA0Au);              /* 0x07E96E */
    wr32(m, a4 + 0x08u, 0u);                       /* 0x07E976 */
    wr32(m, a4 + 0x14u, 0x0002B000u);              /* 0x07E97A */
    wr32(m, a4 + 0x10u, 0x00002000u);              /* 0x07E982 */
    wr16(m, a4 + 0x60u, 0x1FA4u);                  /* 0x07E98A */
    wr16(m, a4 + 0x100u, 0u);                      /* 0x07E990 */
    wr16(m, a4 + 0x6Cu, 0u);                       /* 0x07E994 */
    wr16(m, a4 + 0x6Eu, 0u);                       /* 0x07E998 */
    wr16(m, a4 + 0x76u, 0u);                       /* 0x07E99C */
    wr16(m, a4 + 0x78u, 0u);                       /* 0x07E9A0 */
    wr16(m, a4 + 0x7Au, 0u);                       /* 0x07E9A4 */
    wr16(m, a4 + 0x86u, 0u);                       /* 0x07E9A8 */
    wr16(m, a4 + 0x88u, 0u);                       /* 0x07E9AC */
    wr16(m, a4 + 0x8Au, 0u);                       /* 0x07E9B0 */
    wr16(m, a4 + 0x8Cu, 0u);                       /* 0x07E9B4 */
    wr16(m, a4 + 0x8Eu, 0u);                       /* 0x07E9B8 */
    wr16(m, a4 + 0x90u, 0u);                       /* 0x07E9BC */
    wr16(m, a4 + 0x92u, 0u);                       /* 0x07E9C0 */
    wr16(m, a4 + 0x94u, 0u);                       /* 0x07E9C4 */
    wr32(m, a4 + 0x260u, 0u);                      /* 0x07E9C8 */
    wr32(m, a4 + 0x264u, 0u);                      /* 0x07E9CC */
    wr16(m, a4 + 0x10Cu, 0u);                      /* 0x07E9D0 */
    wr16(m, a4 + 0xA4u, 0u);                       /* 0x07E9D4 */
    wr16(m, a4 + 0xA6u, 0u);                       /* 0x07E9D8 */
    wr16(m, a4 + 0x112u, 0u);                      /* 0x07E9DC */
    wr16(m, a4 + 0x114u, 0u);                      /* 0x07E9E0 */
    wr32(m, a4 + 0x118u, 0x00005000u);             /* 0x07E9E4 */

    d0 = 0x00002000u;                              /* 0x07E9EC */
    a0 = a4 + 0x160u;                              /* 0x07E9F2 */
    a1 = a4 + 0x178u;                              /* 0x07E9F6 */
    d1w = 5u;                                      /* 0x07E9FA */
    do {
        d0 += 0x00001000u;                         /* 0x07E9FC */
        wr32(m, a0, d0);                           /* 0x07EA02 */
        a0 += 4u;
        wr16(m, a1, 0u);                           /* 0x07EA04 */
        a1 += 2u;
    } while (--d1w != 0xFFFFu);                    /* 0x07EA06 dbra */
    r->d[0] = d0;
    r->d[1] = 0x0000FFFFu;
    r->a[0] = a0;
    r->a[1] = a1;

    diff = (int32_t)(rd32(m, a5 - 0x2964u) - 0x00016000u); /* 0x07EA0A cmpi.l #$16000, -$2964(a5) */
    if (diff < 0) {                                /* 0x07EA12 bpl.b $7ea18 */
        return tail_080778(m, r);                  /* 0x07EA14 jmp $80778(pc) */
    }

    /* 0x07EA18 (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0008281Cu);
    push_word(m, r, 1u);
    push_long(m, r, 0x0007EA28u);
    if (Gl_0016AA(m, r) < 0) return -1;
    r->a[7] += 6u;

    push_long(m, r, 0x00084712u);
    push_word(m, r, 1u);
    push_long(m, r, 0x0007EA3Au);
    if (Gl_001638(m, r) < 0) return -1;
    r->a[7] += 6u;

    wr32(m, a4 + 0x04u, 0x0007EA44u);

    if ((int32_t)(rd32(m, a5 - 0x2964u) - 0x00023000u) < 0) {
        return tail_080778(m, r);
    }

    wr32(m, a4 + 0x04u, 0x0007EA76u);
    push_word(m, r, 0x4Du);
    push_long(m, r, 0x0007EA62u);
    if (sub_0B562A(m, r) < 0) return -1;
    r->a[7] += 2u;
    wr16(m, a4 + 0x100u, 0x00A0u);
    wr16(m, a4 + 0x92u, 0u);
    wr16(m, a4 + 0x94u, 0u);
    wr16(m, a4 + 0x96u, 0u);

    {
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x100u) - 1u);
        wr16(m, a4 + 0x100u, w);
        if ((int16_t)w >= 0) {
            push_long(m, r, 0x0007EA80u);
            if (Gl_08064E(m, r) < 0) return -1;
            if ((int16_t)(rd16(m, a4 + 0x100u) - 0x80u) < 0) {
                if ((int16_t)(rd16(m, a4 + 0x78u) - 0x100u) < 0) {
                    wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) + 2u));
                }
                r->d[2] = 2u;
                r->a[0] = 0x0007E5ACu;
                r->d[0] = set_word(r->d[0], 0x46C4u);
                r->d[1] = 0xEu;
                push_long(m, r, 0x0007EAA8u);
                if (Gl_002CCA(m, r) < 0) return -1;
            }
            return Gl_08076E(m, r);
        }
    }

    wr16(m, a4 + 0xBEu, 2u);
    wr8(m, a4 + 0xB8u, 0xFFu);
    wr8(m, a4 + 0x110u, 0xFFu);
    wr16(m, a4 + 0x96u, 0u);
    wr32(m, a4 + 0x04u, 0x0007EB22u);
    wr16(m, a4 + 0x8Eu, 1u);
    {
        int16_t d1s = (int16_t)(rd16(m, a5 - 0x5CF0u) + 8) >> 1;
        int16_t d0s = (int16_t)(0x80 + d1s);
        wr16(m, a4 + 0x100u, (uint16_t)(d0s + 0x68));
        wr16(m, a4 + 0xBCu, (uint16_t)(d0s + 0x38));
        wr32(m, a4 + 0xB0u, 0u);
        wr32(m, a4 + 0xB4u, 0u);
        d0s = (int16_t)(0x80 + d1s);
        wr16(m, a4 + 0x8Au, (uint16_t)d0s);
        wr16(m, a4 + 0x8Cu, (uint16_t)d0s);
        r->d[1] = set_word(r->d[1], (uint16_t)d1s);
    }
    wr16(m, a4 + 0x86u, 0u);
    wr16(m, a4 + 0x88u, 0u);
    r->d[0] = 0u;
    if (rd16(m, a4 + 0xBEu) == 0u) {
        wr16(m, a4 + 0x92u, 0u);
        wr16(m, a4 + 0x94u, 0u);
    }
    return Gl_08076E(m, r);
}
