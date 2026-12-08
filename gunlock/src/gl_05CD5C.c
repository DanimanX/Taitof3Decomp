/* ROM 0x05CD5C: claim the first free 16-byte effect record at A4+0x80 (8 slots,
 * first byte 0 = free): fill FF, type D3, FFFF, D0, D1 and the (sin,cos)-scaled
 * pair from 0x04B638. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = ext.l(word at 0x9EF6 + (D0 & 0xFF)*2), A0 = 0x9EF6. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009EF6u;                                    /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu); /* 0x009E52 andi.w #$ff, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009EF6u
                + (uint32_t)((uint16_t)r->d[0] * 2u));      /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                          /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: D0 = ext.l(word at 0x9F76 + (D0 & 0xFF)*2), A0 = 0x9F76. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u;                                    /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu); /* 0x009E62 andi.w #$ff, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009F76u
                + (uint32_t)((uint16_t)r->d[0] * 2u));      /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                          /* 0x009E6C rts */
    return 0;
}

/* ROM 0x04B638: D1 = (sin(D0.b) * D1.w) << 2 scaled, D0 = (cos(D0.b) * D1.w) << 2
 * scaled; D2 = D0.b and D3 = D1.w are kept as scratch. */
static int sGl_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2;
    uint16_t d3;

    d2 = (uint8_t)r->d[0];                                  /* 0x04B638 move.b d0, d2 */
    d3 = (uint16_t)r->d[1];                                 /* 0x04B63A move.w d1, d3 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    push_long(m, r, 0x0004B642u);                           /* 0x04B63C jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]); /* 0x04B642 muls.w d0,d1 */
    r->d[1] = r->d[1] << 2;                                 /* 0x04B644 asl.l #$2, d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);            /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B648 ext.l d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d2;                 /* 0x04B64A move.b d2, d0 */
    push_long(m, r, 0x0004B652u);                           /* 0x04B64C jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d3); /* 0x04B652 muls.w d3,d0 */
    r->d[0] = r->d[0] << 2;                                 /* 0x04B654 asl.l #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);            /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x04B658 ext.l d0 */
    r->a[7] += 4u;                                          /* 0x04B65A rts */
    return 0;
}

int Gl_05CD5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4] + 0x80u;                          /* 0x05CD5C lea.l $80(a4), a1 */
    uint16_t d5 = 0x0007u;                                  /* 0x05CD60 moveq #$7, d5 */
    int found = 0;

    do {                                                    /* 0x05CD62..0x05CD6A */
        if (rd8(m, a1) == 0u) { found = 1; break; }         /* 0x05CD62 tst.b (a1) / beq */
        a1 += 0x10u;                                        /* 0x05CD66 lea.l $10(a1), a1 */
    } while (--d5 != 0xFFFFu);                              /* 0x05CD6A dbra d5, $5cd62 */

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    if (!found) {                                           /* 0x05CD6E rts */
        r->a[1] = a1;
        r->a[7] += 4u;
        return 0;
    }

    wr8(m, a1, 0xFFu);                                      /* 0x05CD70 move.b #$ff, (a1)+ */
    a1 += 1u;
    wr8(m, a1, (uint8_t)r->d[3]);                           /* 0x05CD74 move.b d3, (a1)+ */
    a1 += 1u;
    wr16(m, a1, 0xFFFFu);                                   /* 0x05CD76 move.w #$ffff, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->d[0]);                                   /* 0x05CD7A move.l d0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, r->d[1]);                                   /* 0x05CD7C move.l d1, (a1)+ */
    a1 += 4u;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x80u); /* 0x05CD7E addi.b #$80, d3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[3];   /* 0x05CD82 move.b d3, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[4];  /* 0x05CD84 move.w d4, d1 */
    push_long(m, r, 0x0005CD8Cu);                           /* 0x05CD86 jsr $4b638.l */
    sGl_04B638(m, r);

    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x05CD8C movem.w d0-d1, (a1) */
    wr16(m, a1 + 2u, (uint16_t)r->d[1]);

    r->a[1] = a1;
    r->a[7] += 4u;                                          /* 0x05CD90 rts */
    return 0;
}
