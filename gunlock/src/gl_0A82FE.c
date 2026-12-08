/* ROM 0x0A82FE: queue the three scrolling text/logo bands (0xC6472, 0xC64B2,
 * 0xC64C6) for projection, then, while the counter at 0x40F050 is below 7, add
 * the two 0x126-band panels (0xC65CE/0xC65FE) and bump that counter. Any clipped
 * (negative-depth) band aborts through 0x0A9772. */
#include "gl_auto.h"

int Gl_0A82FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d2w;

    /* 0x0A82FE  movem.l d0-d5,-(a7)  (6 longs, D0 at the lowest address) */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);

    /* 0x0A8302 move.w $40f052.l,d0 ; 0x0A8308 move.w #$120,d2 ;
     * 0x0A830C move.w $40f05a.l,d1 ; 0x0A8312 lea.l $c6472.l,a0 ;
     * 0x0A8318 move.w #$120,d3 ; 0x0A831C move.w #$0,d5 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x0040F052u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0120u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, 0x0040F05Au);
    r->a[0] = 0x000C6472u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0120u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0000u;
    /* 0x0A8320 jsr $2ec78.l */
    push_long(m, r, 0x0A8326u);
    Gl_02EC78(m, r);
    /* 0x0A8326 move.w d2,d7 ; 0x0A8328 bmi.w $a83b2 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[2];
    if (((uint16_t)r->d[2] & 0x8000u) != 0u)
        goto fail;

    /* 0x0A832C addq.w #$1,d2 ; 0x0A832E move.w #$120,d3 ; 0x0A8332 lea.l $c64b2.l,a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] + 1u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0120u;
    r->a[0] = 0x000C64B2u;
    /* 0x0A8338 btst.b #$0,$40f04d.l ; 0x0A8340 beq ; 0x0A8344/0x0A834C */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (((rd8(m, 0x0040F04Du) & 1u) != 0u) ? 0x0001u : 0x0000u);
    /* 0x0A8350 jsr $2ec78.l */
    push_long(m, r, 0x0A8356u);
    Gl_02EC78(m, r);
    /* 0x0A8356 move.w d2,d7 ; 0x0A8358 bmi.w $a83b2 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[2];
    if (((uint16_t)r->d[2] & 0x8000u) != 0u)
        goto fail;

    /* 0x0A835C move.w #$120,d3 ; 0x0A8360 lea.l $c64c6.l,a0 ; 0x0A8366 jsr $2ec78.l */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0120u;
    r->a[0] = 0x000C64C6u;
    push_long(m, r, 0x0A836Cu);
    Gl_02EC78(m, r);

    /* 0x0A836C cmpi.w #$7,$40f050.l ; 0x0A8374 bcc.w $a83b2 */
    if (rd16(m, 0x0040F050u) >= 0x0007u)
        goto fail;
    /* 0x0A8378 move.w d2,d7 ; 0x0A837A bmi.w $a83b2 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[2];
    if (((uint16_t)r->d[2] & 0x8000u) != 0u)
        goto fail;

    /* 0x0A837E jsr $a9754.l ; 0x0A8384 subq.w #$2,d2 */
    push_long(m, r, 0x0A8384u);
    Gl_0A9754(m, r);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] - 2u);
    /* 0x0A8386 move.w #$126,d3 ; 0x0A838A move.w $40f050.l,d5 ; 0x0A8390 lea.l $c65ce.l,a0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0126u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x0040F050u);
    r->a[0] = 0x000C65CEu;
    /* 0x0A8396 jsr $2ed76.l */
    push_long(m, r, 0x0A839Cu);
    Gl_02ED76(m, r);
    /* 0x0A839C lea.l $c65fe.l,a0 ; 0x0A83A2 jsr $2ed76.l */
    r->a[0] = 0x000C65FEu;
    push_long(m, r, 0x0A83A8u);
    Gl_02ED76(m, r);
    /* 0x0A83A8 addq.w #$1,$40f050.l ; 0x0A83AE bra.w $a83b8 */
    wr16(m, 0x0040F050u, (uint16_t)(rd16(m, 0x0040F050u) + 1u));
    goto done;

fail:
    /* 0x0A83B2 jsr $a9772.l */
    push_long(m, r, 0x0A83B8u);
    Gl_0A9772(m, r);

done:
    /* 0x0A83B8 movem.l (a7)+,d0-d5 ; 0x0A83BC rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    (void)d2w;
    r->a[7] = sp + 4u;
    return 0;
}
