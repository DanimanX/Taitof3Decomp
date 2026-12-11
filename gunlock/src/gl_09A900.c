/* ROM 0x09A900: mark the spawn-table bit for state < 2, spawn the associated
 * effect object via 0x03BBAA, arm timer/state 0x1E / 0x09A95A, and tail-call
 * the object's sprite-queue callback at A4+0x64. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate an effect object slot (stride 0x180) from
 * 0x414208 forward or 0x418A08 backward; sets A1 to the slot or 0. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d3w, d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);                                  /* 0x03A3B8 move.l d7,-(a7) */
    tog = (uint8_t)(~rd8(m, r->a[5] + 0x6209u));               /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, tog);
    d7w = 0x2Fu;
    if ((tog & 0x80u) == 0u) {                                 /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00414208u;
        for (;;) {
            if (rd16(m, a1) == 0u) {
                break;
            }
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    } else {
        a1 = 0x00418A08u;
        for (;;) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                break;
            }
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    }

    d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = a1;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x03BBAA: spawn helper effect (type 0x0B) linked to A4+0x08 with script A0. */
static int sGl_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d4 = rd32(m, a4 + 0x46u);                         /* 0x03BBAA move.l $46(a4),d4 */

    d4 = set_word(d4, (uint16_t)r->d[0]);                      /* 0x03BBAE move.w d0,d4 */
    r->d[4] = d4;
    r->d[3] = 0x0Bu;                                           /* 0x03BBB0 moveq #$b,d3 */
    push_long(m, r, 0x0003BBB8u);                              /* 0x03BBB2 jsr $3a3b8.l */
    if (sGl_03A3B8(m, r) < 0) {
        return -1;
    }
    if (r->a[1] != 0u) {                                       /* 0x03BBB8 beq.b $3bbc6 */
        wr32(m, r->a[1] + 0x64u, r->a[0]);                     /* 0x03BBBA move.l a0,$64(a1) */
        r->a[0] = a4 + 0x08u;                                  /* 0x03BBBE lea.l $8(a4),a0 */
        wr32(m, r->a[1] + 0x60u, r->a[0]);                     /* 0x03BBC2 move.l a0,$60(a1) */
    }
    r->a[7] += 4u;                                             /* 0x03BBC6 rts */
    return 0;
}

int Gl_09A900(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t st = rd8(m, a4 + 0x43u);                           /* 0x09A900 move.b $43(a4),d0 */
    uint16_t d0w;
    uint32_t cb;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | st;
    if (st < 2u) {                                             /* 0x09A904 cmpi.b #$2,d0 ; bcc.b $9a922 */
        uint32_t a0 = a5 + 0x68E6u;                            /* 0x09A90A lea.l $68e6(a5),a0 */
        uint32_t idx;
        if (st != 0u) {                                        /* 0x09A90E tst.b d0 ; beq.b $9a916 */
            a0 += 0x10u;                                       /* 0x09A912 lea.l $10(a0),a0 */
        }
        idx = (uint32_t)rd8(m, a4 + 0x42u);                    /* 0x09A916..09A918 */
        r->d[0] = idx;
        r->a[0] = a0;
        a0 += idx * 4u;                                        /* 0x09A91C bset.b #$7,(a0,d0.w*4) */
        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x80u));
    }

    r->a[0] = 0x0009A96Cu;                                     /* 0x09A922 lea.l $9a96c(pc),a0 */
    d0w = (uint16_t)((rd16(m, a5 - 0x7F0Au) & 3u) + 0x0100u);  /* 0x09A926..09A92E */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0009A938u);                              /* 0x09A932 jsr $3bbaa.l */
    if (sGl_03BBAA(m, r) < 0) {
        return -1;
    }

    wr16(m, a4 + 0x70u, 0x001Eu);                              /* 0x09A938 move.w #$1e,$70(a4) */
    wr32(m, a4 + 0x04u, 0x0009A95Au);                          /* 0x09A93E move.l #$9a95a,$4(a4) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));          /* 0x09A946 move.w $46(a4),d3 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09A94A movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = rd32(m, a4 + 0x60u);                             /* 0x09A950 movea.l $60(a4),a0 */
    cb = rd32(m, a4 + 0x64u);                                  /* 0x09A954 jmp ([$64,a4]) */
    if (cb == 0x0002A454u) {
        return Gl_02A454(m, r);
    }
    return -1;
}
