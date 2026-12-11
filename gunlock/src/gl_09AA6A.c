/* ROM 0x09AA6A: spawn the helper effect at 0x09AA8C via 0x03BBAA, arm
 * timer/state 0x18 / 0x09ABC0, and continue into the 0x09ABC0 draw step. */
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
    if ((tog & 0x80u) == 0u) {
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
    uint32_t d4 = rd32(m, a4 + 0x46u);

    d4 = set_word(d4, (uint16_t)r->d[0]);
    r->d[4] = d4;
    r->d[3] = 0x0Bu;
    push_long(m, r, 0x0003BBB8u);
    if (sGl_03A3B8(m, r) < 0) {
        return -1;
    }
    if (r->a[1] != 0u) {
        wr32(m, r->a[1] + 0x64u, r->a[0]);
        r->a[0] = a4 + 0x08u;
        wr32(m, r->a[1] + 0x60u, r->a[0]);
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_09AA6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t cb;

    r->d[0] = 0x0100u;                                         /* 0x09AA6A moveq #$0,d0 ; 0x09AA70 addi.w #$100,d0 */
    r->a[0] = 0x0009AA8Cu;                                     /* 0x09AA6C lea.l $9aa8c(pc),a0 */
    push_long(m, r, 0x0009AA7Au);                              /* 0x09AA74 jsr $3bbaa.l */
    if (sGl_03BBAA(m, r) < 0) {
        return -1;
    }
    wr8(m, a4 + 0x70u, 0x18u);                                 /* 0x09AA7A move.b #$18,$70(a4) */
    wr32(m, a4 + 0x04u, 0x0009ABC0u);                          /* 0x09AA80 move.l #$9abc0,$4(a4) */

    /* 0x09AA88 bra.w $9abc0 -> 0x09ABC0 */
    wr8(m, a4 + 0x70u, (uint8_t)(rd8(m, a4 + 0x70u) - 1u));    /* 0x09ABC0 subq.b #$1,$70(a4) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));          /* 0x09ABC8 move.w $46(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);     /* 0x09ABCC..09ABD0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                              /* 0x09ABD4 move.l d0,$c(a4) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09ABD8 movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = rd32(m, a4 + 0x60u);                             /* 0x09ABDE movea.l $60(a4),a0 */
    cb = rd32(m, a4 + 0x64u);                                  /* 0x09ABE2 jsr ([$64,a4]) */
    if (cb == 0x0002A454u) {
        push_long(m, r, 0x0009ABE8u);
        if (Gl_02A454(m, r) < 0) {
            return -1;
        }
    } else {
        return -1;
    }
    r->a[7] += 4u;                                             /* 0x09ABE8 rts */
    return 0;
}
