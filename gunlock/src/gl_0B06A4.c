/* ROM 0x0B06A4: Ending credits step dispatcher; advances threshold table at +0x64(A4) and jumps to +0x6C(A4). */
#include "gl_auto.h"

/* ROM 0x002922: Clear a D0xD1 word rectangle in VRAM starting at A0 (row stride 0x80). */
static void clear_vram_rect(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[7]);                    /* 0x002922 move.w d7, -(a7) */
    r->d[7] = set_word(r->d[7], 0u);                        /* 0x002924 clr.w d7 */
    uint16_t d1w = (uint16_t)((uint16_t)r->d[1] - 1u);      /* 0x002926 subq.w #$1, d1 */
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] - 1u);      /* 0x002928 subq.w #$1, d0 */
    r->a[0] += 2u;                                          /* 0x00292A addq.l #$2, a0 */
    do {
        push_long(m, r, r->a[0]);                           /* 0x00292C move.l a0, -(a7) */
        push_word(m, r, d1w);                               /* 0x00292E move.w d1, -(a7) */
        uint16_t inner = d1w;
        do {
            r->a[0] -= 2u;                                  /* 0x002930 move.w d7, -(a0) */
            wr16(m, r->a[0], (uint16_t)r->d[7]);
        } while ((uint16_t)(--inner) != 0xFFFFu);           /* 0x002932 dbra d1, $2930 */
        d1w = rd16(m, r->a[7]);                             /* 0x002936 move.w (a7)+, d1 */
        r->a[7] += 2u;
        r->a[0] = rd32(m, r->a[7]);                         /* 0x002938 movea.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] += 0x80u;                                   /* 0x00293A lea.l $80(a0), a0 */
    } while ((uint16_t)(--d0w) != 0xFFFFu);                 /* 0x00293E dbra d0, $292c */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));          /* 0x002942 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                          /* 0x002944 rts */
}

int Gl_0B06A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 0x6Au);                     /* 0x0B06A4 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w < rd16(m, a4 + 0x68u)) {                        /* 0x0B06A8..0x0B06AC */
        uint32_t tbl = rd32(m, a4 + 0x64u);                 /* 0x0B06AE */
        wr16(m, a4 + 0x6Au, rd16(m, tbl)); tbl += 2u;       /* 0x0B06B2 */
        wr32(m, a4 + 0x6Cu, rd32(m, tbl)); tbl += 4u;       /* 0x0B06B6 */
        wr32(m, a4 + 0x64u, tbl);                           /* 0x0B06BA */
    }

    r->a[0] = rd32(m, a4 + 0x6Cu);                          /* 0x0B06BE */
    switch (r->a[0]) {                                      /* 0x0B06C2 jmp (a0) */
    case 0x000B06C4u:
        break;
    case 0x000B06CEu: {
        uint16_t flag;
        do {                                                /* 0x0B06CE..0x0B06F0 */
            uint32_t a0 = rd32(m, a4 + 0x60u);              /* 0x0B06CE */
            uint32_t a1 = rd32(m, a0); a0 += 4u;            /* 0x0B06D2 */
            uint16_t attr = rd16(m, a0); a0 += 2u;          /* 0x0B06D4 */
            uint16_t d7w = rd16(m, a0); a0 += 2u;           /* 0x0B06D6 */
            do {
                attr = (attr & 0xFF00u) | rd8(m, a0++);     /* 0x0B06D8 */
                wr16(m, a1, attr);                          /* 0x0B06DA */
                a1 += 0x80u;                                /* 0x0B06DC */
            } while ((uint16_t)(--d7w) != 0xFFFFu);         /* 0x0B06E2 */
            r->a[1] = a1;
            r->d[7] = set_word(r->d[7], d7w);
            flag = rd16(m, a0); a0 += 2u;                   /* 0x0B06E6 */
            r->d[0] = set_word(r->d[0], flag);
            r->a[0] = a0;
            wr32(m, a4 + 0x60u, a0);                        /* 0x0B06E8 */
            wr16(m, a4 + 0x70u, flag);                      /* 0x0B06EC */
        } while (flag == 0u);                               /* 0x0B06F0 beq.b $b06ce */
        break;
    }
    case 0x000B06F6u:
        r->d[0] = set_word(r->d[0], 0x0404u);               /* 0x0B06F6 */
        r->d[1] = 0x0Eu;                                    /* 0x0B06FA */
        r->d[2] = 8u;                                       /* 0x0B06FC */
        r->a[0] = 0x000B1E62u;                              /* 0x0B06FE */
        push_long(m, r, 0x000B070Au);                       /* 0x0B0704 */
        if (Gl_002CCA(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], 0x0484u);               /* 0x0B070A */
        r->d[1] = 0x0Eu;                                    /* 0x0B070E */
        r->d[2] = 8u;                                       /* 0x0B0710 */
        r->a[0] = 0x000B1E9Eu;                              /* 0x0B0712 */
        push_long(m, r, 0x000B071Eu);                       /* 0x0B0718 */
        if (Gl_002CCA(m, r) < 0)
            return -1;
        break;
    case 0x000B0722u:
        r->d[0] = set_word(r->d[0], 0x0444u);               /* 0x0B0722 */
        r->d[1] = 0x0Eu;                                    /* 0x0B0726 */
        r->d[2] = 8u;                                       /* 0x0B0728 */
        r->a[0] = 0x000B1E80u;                              /* 0x0B072A */
        push_long(m, r, 0x000B0736u);                       /* 0x0B0730 */
        if (Gl_002CCA(m, r) < 0)
            return -1;
        break;
    case 0x000B073Au: {
        static const struct {
            uint16_t dst;
            uint32_t ret;
        } rows[3] = {
            { 0x0404u, 0x000B074Eu }, /* 0x0B073A */
            { 0x0444u, 0x000B0762u }, /* 0x0B074E */
            { 0x0484u, 0x000B0776u }, /* 0x0B0762 */
        };
        for (unsigned i = 0; i < 3u; ++i) {
            r->d[0] = set_word(r->d[0], rows[i].dst);
            r->d[1] = 0x0Eu;
            r->d[2] = 4u;
            r->a[0] = 0x000B1D6Au;
            push_long(m, r, rows[i].ret);
            if (Gl_002CCA(m, r) < 0)
                return -1;
        }
        break;
    }
    case 0x000B077Au:
        r->a[0] = 0x0061C038u;                              /* 0x0B077A */
        r->d[0] = 0x1Cu;                                    /* 0x0B0780 */
        r->d[1] = 0x13u;                                    /* 0x0B0782 */
        push_long(m, r, 0x000B078Au);                       /* 0x0B0784 jsr $2922.l */
        clear_vram_rect(m, r);
        break;
    case 0x000B078Eu:
        if ((int8_t)rd8(m, a4 + 0x70u) < 0) {               /* 0x0B078E..0x0B0792 */
            wr16(m, a4, 0u);                                /* 0x0B06CA clr.w (a4) */
            r->a[7] += 4u;                                  /* 0x0B06CC rts */
            return 0;
        }
        wr16(m, a4 + 0x68u, 0u);                            /* 0x0B0796 */
        r->a[0] = 0x000B07B0u;                              /* 0x0B079A */
        wr16(m, a4 + 0x6Au, rd16(m, r->a[0])); r->a[0] += 2u; /* 0x0B07A0 */
        wr32(m, a4 + 0x6Cu, rd32(m, r->a[0])); r->a[0] += 4u; /* 0x0B07A4 */
        wr32(m, a4 + 0x64u, r->a[0]);                       /* 0x0B07A8 */
        break;
    default:
        return -1;
    }

    wr16(m, a4 + 0x68u, (uint16_t)(rd16(m, a4 + 0x68u) + 1u)); /* 0x0B06C4 addq.w #$1, $68(a4) */
    r->a[7] += 4u;                                          /* 0x0B06C8 rts */
    return 0;
}
