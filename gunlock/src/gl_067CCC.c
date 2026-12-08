/* ROM 0x067CCC: places the 0x70/0x74(A4) sub-object on the circle of radius
 * from the 0x9F76/0x9EF6 angle tables (x5) around the $68/$6c(A4) origin,
 * then draws it with D3 = 0x18 (0x2DA84) or 0x58 (0x029B76) depending on
 * whether its $17c depth sits beyond 0x100. */
#include "gl_auto.h"

/* ROM 0x009E3A: D0 = 4 * (int16)0x9F76[D0.b], A0 = 0x9F76 (rts pops). */
static void a3_ang3a(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                                   /* 0x009E3A lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E3E andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E42 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];  /* 0x009E46 ext.l d0 */
    r->d[0] = r->d[0] << 1;                                   /* 0x009E48 add.l d0, d0 */
    r->d[0] = r->d[0] << 1;                                   /* 0x009E4A add.l d0, d0 */
    r->a[7] += 4u;                                            /* 0x009E4C rts */
}

/* ROM 0x009E26: D0 = 4 * (int16)0x9EF6[D0.b], A0 = 0x9EF6 (rts pops). */
static void a3_ang26(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;                                   /* 0x009E26 lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E2A andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E2E move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];  /* 0x009E32 ext.l d0 */
    r->d[0] = r->d[0] << 1;                                   /* 0x009E34 add.l d0, d0 */
    r->d[0] = r->d[0] << 1;                                   /* 0x009E36 add.l d0, d0 */
    r->a[7] += 4u;                                            /* 0x009E38 rts */
}

int Gl_067CCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x42u); /* 0x067CCC move.b $42(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];            /* 0x067CD0 move.b d0, d1 */
    push_long(m, r, 0x00067CD8u);                                    /* 0x067CD2 jsr $9e3a.l */
    a3_ang3a(m, r);
    r->d[2] = r->d[0];                                               /* 0x067CD8 move.l d0, d2 */
    r->d[2] = r->d[2] << 2;                                          /* 0x067CDA lsl.l #$2, d2 */
    r->d[0] += r->d[2];                                              /* 0x067CDC add.l d2, d0 */
    r->d[0] += rd32(m, a4 + 0x68u);                                  /* 0x067CDE add.l $68(a4), d0 */
    wr32(m, a4 + 0x70u, r->d[0]);                                    /* 0x067CE2 move.l d0, $70(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];            /* 0x067CE6 move.b d1, d0 */
    push_long(m, r, 0x00067CEEu);                                    /* 0x067CE8 jsr $9e26.l */
    a3_ang26(m, r);
    r->d[2] = r->d[0];                                               /* 0x067CEE move.l d0, d2 */
    r->d[2] = r->d[2] << 2;                                          /* 0x067CF0 lsl.l #$2, d2 */
    r->d[0] += r->d[2];                                              /* 0x067CF2 add.l d2, d0 */
    r->d[0] += rd32(m, a4 + 0x6Cu);                                  /* 0x067CF4 add.l $6c(a4), d0 */
    wr32(m, a4 + 0x74u, r->d[0]);                                    /* 0x067CF8 move.l d0, $74(a4) */
    r->a[0] = 0x000C35CEu;                                           /* 0x067CFC lea.l $c35ce.l, a0 */
    r->d[4] = 0x00000000u;                                           /* 0x067D02 moveq #$0, d4 */
    r->d[5] = 0x00000000u;                                           /* 0x067D04 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x42u); /* 0x067D06 move.b $42(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(((uint16_t)r->d[5] & 0x00FFu) + 8u)); /* 0x067D0A addq.b #8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[5] & 0x00FFu) >> 4);          /* 0x067D0C lsr.b #$4, d5 */
    r->d[0] = rd32(m, a4 + 0x70u);                                   /* 0x067D0E movem.l $70(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x74u);
    r->d[2] = rd32(m, a4 + 0x17Cu);                                  /* 0x067D14 move.l $17c(a4), d2 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                     /* 0x067D18 asr.l #$8, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);                     /* 0x067D1A asr.l #$8, d1 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);                     /* 0x067D1C asr.l #$8, d2 */
    if (!((int32_t)r->d[2] > 0x100)) {                               /* 0x067D1E cmpi.l #$100,d2 ; 0x067D24 bgt.b */
        r->d[3] = set_word(r->d[3], 0x0018u);                        /* 0x067D26 move.w #$18, d3 */
        push_long(m, r, 0x00067D30u);                                /* 0x067D2A jsr $2da84.l */
        if (Gl_02DA84(m, r) < 0) return -1;
        r->a[7] += 4u;                                               /* 0x067D30 rts */
        return 0;
    }
    r->d[3] = set_word(r->d[3], 0x0058u);                            /* 0x067D32 move.w #$58, d3 */
    push_long(m, r, 0x00067D3Cu);                                    /* 0x067D36 jsr $29b76.l */
    if (Gl_029B76(m, r) < 0) return -1;
    r->a[7] += 4u;                                                   /* 0x067D3C rts */
    return 0;
}
