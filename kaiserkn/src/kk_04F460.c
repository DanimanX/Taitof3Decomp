/* ROM 0x04F460: shutter/wipe transition on tilemaps 0x62B200/B400/B600/626000, yielding each step via 0x000A86. */
#include "kk_auto.h"

int Kk_04F460(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w, d6w, d7w;
    uint32_t a1, a2, a3, a4;

    switch (r->pc) {
    case 0x04F460u:
        goto L_04F460;
    case 0x04F4A6u:
        goto L_04F4A6;
    case 0x04F4F6u:
        goto L_04F4F6;
    default:
        return -1;
    }

L_04F460:
    d6w = 0x3FFFu;                                                 /* 0x04F460 move.w #$3fff,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    a1 = 0x0062B200u;                                              /* 0x04F464 lea.l $62b200.l,a1 */
    a2 = 0x0062B400u;                                              /* 0x04F46A lea.l $62b400.l,a2 */
    a3 = 0x0062B600u;                                              /* 0x04F470 lea.l $62b600.l,a3 */
    a4 = 0x00626000u;                                              /* 0x04F476 lea.l $626000.l,a4 */
    d0w = rd16(m, a5 - 0x7EF8u);                                   /* 0x04F47C move.w -$7ef8(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    {
        uint32_t off = (uint32_t)(int32_t)(int16_t)d0w;
        a1 += off;                                                 /* 0x04F480 adda.w d0,a1 */
        a2 += off;                                                 /* 0x04F482 adda.w d0,a2 */
        a3 += off;                                                 /* 0x04F484 adda.w d0,a3 */
        a4 += off;                                                 /* 0x04F486 adda.w d0,a4 */
    }
    r->a[1] = a1; r->a[2] = a2; r->a[3] = a3; r->a[4] = a4;
    d1w = rd16(m, a1) & d6w;                                       /* 0x04F488, 0x04F490 */
    d2w = rd16(m, a2) & d6w;                                       /* 0x04F48A, 0x04F492 */
    d3w = rd16(m, a3) & d6w;                                       /* 0x04F48C, 0x04F494 */
    d4w = rd16(m, a4) | 0x00F3u;                                   /* 0x04F48E, 0x04F496 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = 0u;                                                  /* 0x04F49A moveq #$0,d5 */
    r->d[0] = 0x6Fu;                                               /* 0x04F49C moveq #$6f,d0 */
L_04F49E:
    push_word(m, r, 1u);                                           /* 0x04F49E move.w #$1,-(a7) */
    push_long(m, r, 0x0004F4A6u);                                  /* 0x04F4A2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04F4A6:
    r->a[7] += 2u;                                                 /* 0x04F4A6 addq.l #$2,a7 */
    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)r->d[1];
    d2w = (uint16_t)r->d[2];
    d3w = (uint16_t)r->d[3];
    d4w = (uint16_t)r->d[4];
    d5w = (uint16_t)((uint16_t)r->d[5] + 2u);                      /* 0x04F4A8 addq.w #$2,d5 */
    d6w = (uint16_t)r->d[6];
    d7w = d5w;                                                     /* 0x04F4AA move.w d5,d7 */
    a1 = r->a[1]; a2 = r->a[2]; a3 = r->a[3]; a4 = r->a[4];
    for (;;) {
        int32_t idx1 = (int32_t)(int16_t)d0w * 2;
        wr16(m, a1 + (uint32_t)idx1, d1w);                         /* 0x04F4AC move.w d1,(a1,d0.w*2) */
        wr16(m, a2 + (uint32_t)idx1, d2w);                         /* 0x04F4B0 move.w d2,(a2,d0.w*2) */
        d3w = rd16(m, a3 + (uint32_t)idx1) & d6w;                  /* 0x04F4B4..0x04F4B8 */
        wr16(m, a3 + (uint32_t)idx1, d3w);                         /* 0x04F4BA move.w d3,(a3,d0.w*2) */
        wr16(m, a4 + (uint32_t)idx1, d4w);                         /* 0x04F4BE move.w d4,(a4,d0.w*2) */
        d0w = (uint16_t)(~d0w);                                    /* 0x04F4C2 not.w d0 */
        {
            int32_t idx2 = 0x1C0 + (int32_t)(int16_t)d0w * 2;
            wr16(m, a1 + (uint32_t)idx2, d1w);                     /* 0x04F4C4 move.w d1,$1c0(a1,d0.w*2) */
            wr16(m, a2 + (uint32_t)idx2, d2w);                     /* 0x04F4CA move.w d2,$1c0(a2,d0.w*2) */
            d3w = rd16(m, a3 + (uint32_t)idx2) & d6w;              /* 0x04F4D0..0x04F4D6 */
            wr16(m, a3 + (uint32_t)idx2, d3w);                     /* 0x04F4D8 move.w d3,$1c0(a3,d0.w*2) */
            wr16(m, a4 + (uint32_t)idx2, d4w);                     /* 0x04F4DE move.w d4,$1c0(a4,d0.w*2) */
        }
        d0w = (uint16_t)(~d0w);                                    /* 0x04F4E4 not.w d0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x04F4E6 subq.w #$1,d0 */
        if ((int16_t)d0w < 0) {                                    /* 0x04F4E8 dbmi d7,$4f4ac */
            break;
        }
        if ((int16_t)(--d7w) != -1) {
            continue;
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[5] = set_word(r->d[5], d5w);
        r->d[7] = set_word(r->d[7], d7w);
        goto L_04F49E;                                             /* 0x04F4EC bpl.b $4f49e */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[7] = set_word(r->d[7], d7w);
    push_word(m, r, 6u);                                           /* 0x04F4EE move.w #$6,-(a7) */
    push_long(m, r, 0x0004F4F6u);                                  /* 0x04F4F2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04F4F6:
    r->a[7] += 2u;                                                 /* 0x04F4F6 addq.l #$2,a7 */
    d1w = (uint16_t)r->d[1] | 0x4000u;                             /* 0x04F4F8 ori.w #$4000,d1 */
    d2w = (uint16_t)r->d[2] | 0x4000u;                             /* 0x04F4FC ori.w #$4000,d2 */
    d3w = (uint16_t)r->d[3] | 0x4000u;                             /* 0x04F500 ori.w #$4000,d3 */
    d4w = (uint16_t)r->d[4] & 0xFF5Du;                             /* 0x04F504 andi.w #$ff5d,d4 */
    a1 = r->a[1]; a2 = r->a[2]; a3 = r->a[3]; a4 = r->a[4];
    d0w = 0x00DFu;                                                 /* 0x04F508 move.w #$df,d0 */
    do {
        wr16(m, a1, d1w); a1 += 2u;                                /* 0x04F50C move.w d1,(a1)+ */
        wr16(m, a2, d2w); a2 += 2u;                                /* 0x04F50E move.w d2,(a2)+ */
        d3w = rd16(m, a3) | 0x4000u;                               /* 0x04F510..0x04F512 */
        wr16(m, a3, d3w); a3 += 2u;                                /* 0x04F516 move.w d3,(a3)+ */
        wr16(m, a4, d4w); a4 += 2u;                                /* 0x04F518 move.w d4,(a4)+ */
    } while (d0w-- != 0u);                                         /* 0x04F51A dbra d0,$4f50c */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    r->a[1] = a1; r->a[2] = a2; r->a[3] = a3; r->a[4] = a4;

    push_word(m, r, 0x01ECu);                                      /* 0x04F51E move.w #$1ec,-(a7) */
    push_long(m, r, 0x0004F528u);                                  /* 0x04F522 jsr $96d0a.l */
    /* ROM 0x096D0A: early return if !(1398<0 || (3156&0x40)), else tail-call Kk_096D1A */
    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 && (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;                                             /* 0x096D18 rts */
    } else if (Kk_096D1A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x04F528 addq.l #$2,a7 */

    r->a[0] = 0x0004F436u;                                         /* 0x04F52A lea.l $4f436(pc),a0 */
    r->d[2] = 0u;                                                  /* 0x04F52E moveq #$0,d2 */
    r->d[3] = set_word(r->d[3], 0x0100u);                          /* 0x04F530 move.w #$100,d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 0x00A0u));    /* 0x04F534 addi.w #$a0,d2 */
    d0w = (uint16_t)(rd16(m, r->a[0]) - 1u);                       /* 0x04F538..0x04F53A */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x7EE4u, (uint16_t)r->d[2]);                      /* 0x04F53C move.w d2,-$7ee4(a5) */
    wr16(m, a5 - 0x7EECu, (uint16_t)r->d[3]);                      /* 0x04F540 move.w d3,-$7eec(a5) */
    push_word(m, r, 1u);                                           /* 0x04F544 move.w #$1,-(a7) */
    push_long(m, r, 0x0004F54Cu);                                  /* 0x04F548 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
