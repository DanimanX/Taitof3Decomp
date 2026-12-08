/* ROM 0x049B32: continue a capsule/pod object: integrate its velocity, run the
 * 0xC00 hit box through the clipper (0x25930), step the sprite-number sequence
 * table at 0x49C08 and queue the body/sprite parts through 0x2D844/0x2D184.
 *
 *   049b32  if -$5ce4(a5) != 0 -> clr.w (a4) ; rts   (object disabled)
 *   049b3a  A4+8/+0xc += ([A4+0x18], [A4+0x1c]) ; build the +-0xc00 box in D2..D5
 *   049b6c  jsr $25930.l            (window clip test, may set a flag)
 *   049b72  D0 = $60(a4) ; if --$62(a4) went negative, reload the pair
 *           (duration, sprite) from 0x49C08 after clamping D0 to the count
 *   049b9c  queue part 0xC062C with sprite = $64(a4)*16 + $38(a4), size 0xc
 *   049bba  if $3a(a4) < 7: queue the next part 0xC0598 with sprite
 *           0x49C22[$3a(a4)] and step $3a(a4); else bail out when the object
 *           leaves the +-$b0/+$90 box. */
#include "gl_auto.h"

int Gl_049B32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t w;

    /* 0x049B32 tst.b -$5ce4(a5) ; bne.w $49c04 */
    if (rd8(m, a5 - 0x5CE4u) != 0u) {
        wr16(m, a4, 0u);                                /* 0x049C04 clr.w (a4) */
        r->a[7] += 4u;                                  /* 0x049C06 rts */
        return 0;
    }

    /* 0x049B3A movem.l $18(a4),d0-d1 ; add.l d0/d1 to $8/$c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);

    /* 0x049B48 build the hit box x-0xc00 / x+0xc00 / y-0xc00 / y+0xc00 */
    r->d[2] = rd32(m, a4 + 0x08u);
    r->d[3] = r->d[2];
    r->d[4] = rd32(m, a4 + 0x0Cu);
    r->d[5] = r->d[4];
    r->d[2] -= 0xC00u;                                  /* 0x049B54 subi.l #$c00,d2 */
    r->d[3] += 0xC00u;                                  /* 0x049B5A addi.l #$c00,d3 */
    r->d[4] -= 0xC00u;                                  /* 0x049B60 subi.l #$c00,d4 */
    r->d[5] += 0xC00u;                                  /* 0x049B66 addi.l #$c00,d5 */

    push_long(m, r, 0x00049B72u);                       /* 0x049B6C jsr $25930.l */
    Gl_025930(m, r);

    a0 = 0x00049C08u;                                   /* 0x049B72 lea $49c08(pc),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x60u));   /* 0x049B76 move.w $60(a4),d0 */

    /* 0x049B7A subq.w #$1,$62(a4) ; 0x049B7E bpl.b $49b9c */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);
    wr16(m, a4 + 0x62u, w);
    if ((w & 0x8000u) != 0u) {
        /* 0x049B80 cmp.w (a0)+,d0 ; blt.b $49b8a */
        uint16_t cnt = rd16(m, a0);
        a0 += 2u;
        if ((int16_t)(uint16_t)r->d[0] >= (int16_t)cnt) {
            r->d[0] = set_word(r->d[0], 0u);            /* 0x049B84 clr.w d0 */
            wr16(m, a4 + 0x60u, 0u);                    /* 0x049B86 move.w d0,$60(a4) */
        }
        r->d[0] = set_word(r->d[0],
                           (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x049B8A add.w d0,d0 */
        a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u; /* 0x049B8C lea (a0,d0.w*2),a0 */
        wr16(m, a4 + 0x62u, rd16(m, a0));               /* 0x049B90 move.w (a0)+,$62(a4) */
        a0 += 2u;
        wr16(m, a4 + 0x64u, rd16(m, a0));               /* 0x049B94 move.w (a0),$64(a4) */
        wr16(m, a4 + 0x60u,
             (uint16_t)(rd16(m, a4 + 0x60u) + 1u));     /* 0x049B98 addq.w #$1,$60(a4) */
    }

    /* 0x049B9C lea.l $c062c.l,a0 ; main body sprite */
    a0 = 0x000C062Cu;
    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x049BA2 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x64u));   /* 0x049BA8 move.w $64(a4),d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] << 4)); /* 0x049BAC lsl.w #$4,d5 */
    r->d[5] = set_word(r->d[5],
                       (uint16_t)((uint16_t)r->d[5] + rd16(m, a4 + 0x38u))); /* 0x049BAE add.w $38(a4),d5 */
    r->d[3] = 0x0000000Cu;                              /* 0x049BB2 moveq #$c,d3 */
    r->a[0] = a0;
    push_long(m, r, 0x00049BBAu);                       /* 0x049BB4 jsr $2d844.l */
    Gl_02D844(m, r);
    a0 = r->a[0];

    /* 0x049BBA cmpi.w #$7,$3a(a4) ; bcc.b $49bee */
    if (rd16(m, a4 + 0x3Au) >= 7u) {
        /* 0x049BEE addi.w #$b0,d1 ; cmpi.w #$160,d1 ; bhi.b $49c04 */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0xB0u));
        if ((uint16_t)r->d[1] > 0x160u) {
            wr16(m, a4, 0u);                            /* 0x049C04 clr.w (a4) */
            r->a[7] += 4u;
            return 0;
        }
        /* 0x049BF8 addi.w #$90,d0 ; cmpi.w #$120,d0 ; bhi.b $49c04 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x90u));
        if ((uint16_t)r->d[0] > 0x120u) {
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }
        r->a[0] = a0;
        r->a[7] += 4u;                                  /* 0x049C02 rts */
        return 0;
    }

    /* 0x049BC2 movea.l $68(a4),a0 ; movem.l $70(a4),d0-d1 */
    a0 = rd32(m, a4 + 0x68u);
    r->d[0] = rd32(m, a4 + 0x70u);
    r->d[1] = rd32(m, a4 + 0x74u);
    r->d[0] += rd32(m, a0);                             /* 0x049BCC add.l (a0)+,d0 */
    a0 += 4u;
    r->d[1] += rd32(m, a0);                             /* 0x049BCE add.l (a0),d1 */
    r->d[3] = 0x0000000Cu;                              /* 0x049BD0 moveq #$c,d3 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x3Au));   /* 0x049BD2 move.w $3a(a4),d5 */
    r->d[5] = set_word(r->d[5],
                       rd16(m, 0x00049C22u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5] * 2u)); /* 0x049BD6 move.w $4a(pc,d5.w*2),d5 */
    a0 = 0x000C0598u;                                   /* 0x049BDC lea.l $c0598.l,a0 */
    r->a[0] = a0;
    push_long(m, r, 0x00049BE8u);                       /* 0x049BE2 jsr $2d184.l */
    Gl_02D184(m, r);
    a0 = r->a[0];
    wr16(m, a4 + 0x3Au,
         (uint16_t)(rd16(m, a4 + 0x3Au) + 1u));         /* 0x049BE8 addq.w #$1,$3a(a4) */
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x049C02 rts */
    return 0;
}
