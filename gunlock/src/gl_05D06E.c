/* ROM 0x05D06E: append an effect record to the second-level table at A1:
 * bump D2 by 0x100, save D0-D2 at A1+8, then scan 18 sixteen-byte slots
 * starting at A1+0x60 for a free one (first byte == 0) and fill it with
 * FF,FF, D2>>8, D0, D1 and the (sin,cos)-scaled pair from 0x04B638. */
#include "gl_auto.h"

/* 0x009E4E: lea.l $9EF6(pc),A0 ; D0 = ext.l(table1[D0 & 0xFF]) ; rts */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009EF6u + idx * 2u);

    r->a[0] = 0x009EF6u;                    /* 0x009E4E lea.l $9EF6(pc),A0 */
    r->d[0] = (uint32_t)(int32_t)v;         /* 0x009E52..0x009E5A */
    r->a[7] += 4u;                          /* 0x009E5C rts */
}

/* 0x009E5E: lea.l $9F76(pc),A0 ; D0 = ext.l(table2[D0 & 0xFF]) ; rts */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009F76u + idx * 2u);

    r->a[0] = 0x009F76u;                    /* 0x009E5E lea.l $9F76(pc),A0 */
    r->d[0] = (uint32_t)(int32_t)v;         /* 0x009E62..0x009E6A */
    r->a[7] += 4u;                          /* 0x009E6C rts */
}

/* 0x04B638: D2 = low byte of D0, D3 = word of D1; D1 = sin8(D2)*D3 >> 14,
 * D0 = cos8(D2)*D3 >> 14 (asl #2 / swap / ext.l == >>14 with 16-bit wrap). */
static void sub_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);    /* 0x04B638 move.b d0,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);  /* 0x04B63A move.w d1,d3 */

    push_long(m, r, 0x04B642u);                                /* 0x04B63C jsr $9E4E */
    sub_009E4E(m, r);

    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[1] * (int32_t)(int16_t)r->d[0]); /* 0x04B642 muls.w */
    r->d[1] = r->d[1] << 2;                                    /* 0x04B644 asl.l #$2,d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);               /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];             /* 0x04B648 ext.l d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu);     /* 0x04B64A move.b d2,d0 */

    push_long(m, r, 0x04B652u);                                /* 0x04B64C jsr $9E5E */
    sub_009E5E(m, r);

    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[3]); /* 0x04B652 muls.w */
    r->d[0] = r->d[0] << 2;                                    /* 0x04B654 asl.l #$2,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);               /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];             /* 0x04B658 ext.l d0 */

    r->a[7] = sp + 4u;                                         /* 0x04B65A rts */
}

int Gl_05D06E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t d0, d1;

    r->d[2] += 0x100u;                             /* 0x05D06E addi.l #$100,d2 */

    a1 += 8u;                                      /* 0x05D074 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0u, r->d[0]);
    wr32(m, a1 + 4u, r->d[1]);
    wr32(m, a1 + 8u, r->d[2]);

    a1 = r->a[1] + 0x60u;                          /* 0x05D07A lea.l $60(a1),a1 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0011u;   /* 0x05D07E moveq #$11,d5 */

    for (;;) {                                     /* 0x05D080 tst.b (a1) ; beq $5D08E */
        if (rd8(m, a1) == 0u)
            break;
        a1 += 0x10u;                               /* 0x05D084 lea.l $10(a1),a1 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] - 1u) & 0xFFFFu); /* 0x05D088 dbra d5 */
        if ((r->d[5] & 0xFFFFu) == 0xFFFFu) {
            r->a[1] = a1;
            r->a[7] += 4u;                         /* 0x05D08C rts */
            return 0;
        }
    }

    wr8(m, a1, 0xFFu);                             /* 0x05D08E move.b #$ff,(a1)+ */
    a1 += 1u;
    wr8(m, a1, 0xFFu);                             /* 0x05D092 move.b #$ff,(a1)+ */
    a1 += 1u;

    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);   /* 0x05D096 asr.l #$8,d2 */
    wr16(m, a1, (uint16_t)r->d[2]);                /* 0x05D098 move.w d2,(a1)+ */
    a1 += 2u;
    d0 = r->d[0];
    wr32(m, a1, d0);                               /* 0x05D09A move.l d0,(a1)+ */
    a1 += 4u;
    d1 = r->d[1];
    wr32(m, a1, d1);                               /* 0x05D09C move.l d1,(a1)+ */
    a1 += 4u;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[3] & 0xFFu);     /* 0x05D09E move.b d3,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[4] & 0xFFFFu);   /* 0x05D0A0 move.w d4,d1 */

    push_long(m, r, 0x05D0A8u);                    /* 0x05D0A2 jsr $4B638 */
    sub_04B638(m, r);

    wr16(m, a1 + 0u, (uint16_t)r->d[0]);           /* 0x05D0A8 movem.w d0-d1,(a1) */
    wr16(m, a1 + 2u, (uint16_t)r->d[1]);

    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x05D0AC rts */
    return 0;
}
